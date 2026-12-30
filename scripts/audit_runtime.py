#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Private build evidence: linked archives and toolchain license candidates."""
from pathlib import Path
import re
import shutil
import subprocess
import sys
import hashlib

link_map, root, output = map(Path, sys.argv[1:])
output.mkdir(parents=True, exist_ok=True)
text = link_map.read_text(errors="replace")
# GNU ld lists archive objects extracted to satisfy references before the
# discarded-section list; an extracted member may still be garbage-collected.
prefix = text.split("Discarded input sections", 1)[0]
members = sorted(set(re.findall(r"([^\s()]+\.a)\(([^()\n]+)\)", prefix)))
if not members:
    # Preserve the map even if the linker uses a different report format.
    members = sorted(set(re.findall(r"([^\s()]+\.a)\(([^()\n]+)\)", text)))
rows = ["# Linked archive members (GNU ld map; conservative including extracted members)"]
for library, member in members:
    rows.append(f"{Path(library).name}: {member}")
rows += ["","## Toolchain version", subprocess.check_output(["arm-none-eabi-gcc", "--version"], text=True).strip()]
rows += ["","## Installed newlib version headers"]
for p in (list(root.rglob("newlib.h")) + list(root.rglob("_newlib_version.h"))):
    if p.is_file():
        for line in p.read_text(errors="replace").splitlines():
            if "_NEWLIB_VERSION" in line or "__NEWLIB__" in line or "__NEWLIB_MINOR__" in line or "__NEWLIB_PATCHLEVEL__" in line:
                rows.append(f"{p.relative_to(root)}: {line}")
rows += ["","## Toolchain license file candidates (original filenames and SHA-256)"]
for p in sorted(root.rglob("*")):
    if not p.is_file() or p.is_symlink(): 
        continue
    n = p.name.lower()
    if not (n.startswith("copying") or n.startswith("license") or n.startswith("licence") or n in {"notice", "notice.txt", "copyright", "copyright.txt", "runtime-exception.txt", "readme.txt"}):
        continue
    if p.stat().st_size > 2_000_000:
        continue
    rel = p.relative_to(root)
    dst = output/"toolchain-notices"/rel
    dst.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(p,dst)
    rows.append(f"{hashlib.sha256(p.read_bytes()).hexdigest()}  {rel.as_posix()}")
# Collect the project's applicable notices alongside firmware artifacts.
dist = output / "distribution-notices"
project_paths = [Path("LICENSE"), Path("NOTICE"), Path("LICENSES"),
                 Path("firmware-v1/external/CMSIS_5/LICENSE.txt"),
                 Path("firmware-v1/external/printf/LICENSE"),
                 Path("firmware-v3/LICENSE"),
                 Path("firmware-v3/App/external/printf/LICENSE"),
                 Path("firmware-v3/Middlewares/CherryUSB/LICENSE")]
for p in project_paths:
    dest = dist / p
    if p.is_dir():
        shutil.copytree(p, dest, dirs_exist_ok=True)
    else:
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(p, dest)
if (root / "license.txt").is_file():
    shutil.copyfile(root / "license.txt", dist / "ARM-GNU-13.3.Rel1-license.txt")
else:
    raise SystemExit("Toolchain distribution license.txt is missing")
rows += ["","License documents and preserved map are private review material, not proof of legal clearance."]
(output/"runtime-inventory.txt").write_text("\n".join(rows)+"\n")
shutil.copyfile(link_map, output/"link.map")
print("\n".join(rows))
