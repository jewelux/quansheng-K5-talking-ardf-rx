#!/usr/bin/env python3
"""Inventory tracked source and reject obvious excluded data, not a legal opinion."""
import pathlib
import re
import subprocess
import hashlib
from collections import Counter

paths = subprocess.check_output(["git", "ls-files", "-z"]).decode().split("\0")
paths = [p for p in paths if p]
categories = Counter()
unknown = []
matches = []
issues = []
manifest = []
classifications = []
review_categories = []
for name in paths:
    p = pathlib.Path(name)
    data = p.read_bytes()
    manifest.append(f"{hashlib.sha256(data).hexdigest()}  {name}")
    if b"\0" in data or p.suffix.lower() in {".bin", ".hex", ".elf", ".a", ".o", ".exe", ".dll", ".wav", ".mp3", ".fon", ".res", ".zip", ".pdf", ".png"}:
        issues.append("Excluded binary/data: " + name)
    if re.search(r"(^|/)(sam|speech|voice_prompts|chirp_module)(/|$)", name, re.I):
        issues.append("Excluded path: " + name)
    if name == "scripts/audit_source.py":
        continue
    if p.suffix.lower() not in {".c", ".h", ".cpp", ".s", ".ld", ".py", ".sh", ".def"}:
        continue
    text = data.decode("utf-8", errors="replace")
    head = text[:6500]
    declared = []
    for label, pattern in [
        ("Apache-2.0", r"Apache(?: License)?[ ,]*(?:Version )?2\.0|Apache-2\.0"),
        ("BSD-3-Clause", r"BSD[ -]3[ -]Clause|BSD 3-Clause"),
        ("BSD-like (review)", r"Redistribution and use in source and binary forms"),
        ("MIT", r"The MIT License|SPDX-License-Identifier:\s*MIT|Permission is hereby granted, free of charge"),
        ("GPL (review)", r"GNU General Public License|SPDX-License-Identifier:\s*GPL"),
    ]:
        if re.search(pattern, head, re.I):
            declared.append(label)
    if not declared and re.search(r"SPDX-License-Identifier:|licensed under|license agreement", head, re.I):
        declared = ["Other license (review)"]
    if not declared:
        unknown.append(name)
        declared = ["No explicit recognized header (review)"]
    categories.update(declared)
    classifications.append(name + "\t" + "; ".join(declared))
    if any(x in declared for x in ("BSD-like (review)", "GPL (review)", "Other license (review)")):
        review_categories.append(name + ": " + "; ".join(declared))
    for line_no, line in enumerate(text.splitlines(), 1):
        if re.search(r"\b(SAM_|AUDIO_Sam|AUDIO_PlayVoice|AUDIO_PlaySingleVoice|gVoiceID|gVoiceBuf|VOICE_ID_)", line):
            matches.append(f"{name}:{line_no}: {line.strip()[:160]}")
out = pathlib.Path("audit-output")
out.mkdir(exist_ok=True)
report = ["# Tracked-tree inventory", f"Files: {len(paths)}", "", "## Header markers (not legal classification)"]
report += [f"- {k}: {v}" for k, v in sorted(categories.items())]
report += ["", "## Other license markers for manual review"] + [f"- {p}" for p in review_categories]
report += ["", "## Files without recognized header (manual review required)"] + [f"- {p}" for p in unknown]
report += ["", "## Speech-related source tokens (manual review)"] + [f"- {m}" for m in matches]
report += ["", "## Excluded binary/path checks"] + ([f"- {i}" for i in issues] or ["- No excluded files detected."])
(out / "source-inventory.md").write_text("\n".join(report) + "\n", encoding="utf-8")
(out / "source-classification.tsv").write_text("path\tmarkers\n" + "\n".join(classifications) + "\n", encoding="utf-8")
(out / "SHA256SUMS.txt").write_text("\n".join(manifest) + "\n", encoding="utf-8")
print("\n".join(report))
if issues:
    raise SystemExit(1)
