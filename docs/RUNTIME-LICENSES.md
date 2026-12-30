# Linked runtime license notes

The project sources remain Apache-2.0 except separately licensed components. This document describes the additional code linked into firmware binaries by the externally installed Arm GNU Toolchain 13.3.Rel1, GCC build arm-13.24 (13.3.1 20240614).

The following archive members were identified in the preparatory V1 and V3 builds. The lists conservatively include objects extracted by GNU ld; some sections may have been discarded.

## V1
```
libc_nano.a: libc_a-memcmp.o
libc_nano.a: libc_a-memcpy-stub.o
libc_nano.a: libc_a-memset.o
libc_nano.a: libc_a-strcpy.o
libc_nano.a: libc_a-strlen.o
libgcc.a: _divsi3.o
libgcc.a: _dvmd_tls.o
libgcc.a: _thumb1_case_uhi.o
libgcc.a: _thumb1_case_uqi.o
libgcc.a: _udivsi3.o
```

## V3 / K1
```
libg_nano.a: libc_a-closer.o
libg_nano.a: libc_a-exit.o
libg_nano.a: libc_a-fflush.o
libg_nano.a: libc_a-findfp.o
libg_nano.a: libc_a-freer.o
libg_nano.a: libc_a-fwalk.o
libg_nano.a: libc_a-impure.o
libg_nano.a: libc_a-init.o
libg_nano.a: libc_a-lock.o
libg_nano.a: libc_a-lseekr.o
libg_nano.a: libc_a-mallocr.o
libg_nano.a: libc_a-memcmp.o
libg_nano.a: libc_a-memcpy-stub.o
libg_nano.a: libc_a-memmove.o
libg_nano.a: libc_a-memset.o
libg_nano.a: libc_a-mlock.o
libg_nano.a: libc_a-readr.o
libg_nano.a: libc_a-reent.o
libg_nano.a: libc_a-sbrkr.o
libg_nano.a: libc_a-stdio.o
libg_nano.a: libc_a-strcmp.o
libg_nano.a: libc_a-strcpy.o
libg_nano.a: libc_a-strlen.o
libg_nano.a: libc_a-strncpy.o
libg_nano.a: libc_a-writer.o
libgcc.a: _clzsi2.o
libgcc.a: _divsi3.o
libgcc.a: _dvmd_tls.o
libgcc.a: _thumb1_case_shi.o
libgcc.a: _thumb1_case_sqi.o
libgcc.a: _thumb1_case_uhi.o
libgcc.a: _thumb1_case_uqi.o
libgcc.a: _udivsi3.o
```

## Licensing and exact source references

| Runtime | Exact upstream source | Terms |
| --- | --- | --- |
| GCC `libgcc.a` | [GCC revision 7da2f895, ARM lib1funcs.S](https://github.com/gcc-mirror/gcc/blob/7da2f895bd3294cc3f6bd202c73bce78d71c73bf/libgcc/config/arm/lib1funcs.S) | GPLv3 or later with GCC Runtime Library Exception 3.1 explicitly granted in source header. All listed L_ division, CLZ, handler and Thumb switch helpers are contained in that file. |
| newlib-nano `libc_nano.a`, `libg_nano.a` | [newlib revision 1ed15161](https://github.com/mirror/newlib-cygwin/tree/1ed15161362b2eb5649b049b7ab0aaf8097bd43a) | Combined newlib license collection; generic source notices where applicable, plus ARM machine variants and nano allocator BSD terms, Berkeley stdio notices, and CodeSourcery init notice. The debug library `libg_nano.a` uses newlib-nano sources, not a new unrelated code bank. |

The source revisions come from [Arm's 13.3.Rel1 release note](https://support.arm.com/documentation/109845/13-3-Rel1). Full license files were retrieved from those exact source revisions. See [LICENSES/toolchain](../LICENSES/toolchain) for the full GCC GPL and exception texts, newlib COPYING.NEWLIB, and additional file-level notices. Retain and accompany any future firmware distribution with the official installed Arm toolchain license.txt. Copyright holders remain their respective owners; the source project is not re-licensed by these notices.

The GCC exception applies to eligible compilation of independent modules; its terms, not a blanket GPL assumption, govern the linked helpers. Newlib is not blanket GPL; its aggregate and per-file licenses must both be considered. This license package conservatively includes notices even for candidate variants not established as contributing live sections of the final binary. The software includes portions developed by the University of California, Berkeley; no endorsement is implied.

## Build and packaging verification

Both firmware variants compiled successfully with Arm GNU Toolchain 13.3.Rel1 (newlib 4.4.0), and the accompanying distribution-notice package was verified during preparation. This is not hardware validation. No prebuilt firmware files or build artifacts are provided here.

## Distribution rule

Before distributing firmware binaries, ship the actual binary with its matching distribution notices (root LICENSE/NOTICE, project/vendor licenses, exact runtime source notices and official Arm toolchain license.txt). Retain all original notices. Do not distribute any historical spoken-feedback firmware or data. No hardware testing has been performed; this repository is a source-only snapshot, not an approved flashing release.
