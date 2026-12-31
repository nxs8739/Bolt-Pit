# Licensing and notices

**Copyright © 2026 BEANZ for original contributions.** BEANZ distributes the original Bolt Pit game and server contributions in this edition under the [GNU General Public License, version 3](LICENSE) (GPL-3.0-only). The combined game and referee are distributed under GPL v3. The program comes without warranty as detailed in the license.

Third-party authors retain their copyrights and license grants. The project uses version 3 where upstream terms allow that choice. An upstream grant of version 2 or later or version 3 or later still permits its stated choices for that upstream code. Earlier copies distributed with broader permissions keep those permissions. This notice does not claim ownership of upstream material or relicense independent assets.

## Where each license applies

| Material | License or notice |
| --- | --- |
| Bolt Pit’s original game, networking, server, and build code in this edition | [GPL v3](LICENSE). See [changes](CHANGELOG.md) for scope and date. |
| Doom-derived code and retained ports | Preserve each source header, including GPL v2 or later notices. [GPL v2 text](LICENSES/GPL-2.0.txt) |
| GnuPG-derived sha1.c in all three trees | GPL v3 or later. See [original notice](Client/GameCube-Compat/sha1.c) and [GPL v3 text](LICENSE). |
| FreeDM maps, art, sound, MIDI and embedded adaptations | [Freedoom redistribution conditions](Server/COPYING.txt), [authors](Server/CREDITS.txt) and [music credits](Server/CREDITS-MUSIC.txt). Keep the notices and disclaimer with binary distributions. |
| Bitmap font | [Bitstream Vera and DejaVu notices](Server/font-license.txt) |
| GameCube libraries | [libogc](Server/libogc_license.txt), [ENC28J60](Server/enc.txt), [lwIP](Server/lwip.txt), [libogc2](LICENSES/libogc2_license.txt), [RTEMS](LICENSES/rtems_license.txt), [lwIP distribution](LICENSES/lwIP-COPYING.txt), [DHCP](LICENSES/lwIP-DHCP.txt) |
| Linux static runtime | [GNU libc package copyright and component terms](LICENSES/glibc-Debian.txt), [LGPL 2.1](LICENSES/LGPL-2.1.txt) and [GCC notices and Runtime Library Exception](LICENSES/GCC-runtime-Debian.txt) |

The root LICENSE is the project license. The same text is present in each Bolt Pit client and server source directory with a separate copy of the prior GPL v2 text. Original notices in individual files apply to the code they cover. Generated banks, embedded copies and packed resources retain the terms of the content they contain.

## Runtime libraries

The [client build record](BUILD.md#libraries-linked-into-both-dols) identifies the six linked archives. The SDK packages supply the C and math libraries, libsysbase, libgcc and startup files. The [linker inventory](Client/LINK-INPUTS.txt) records the selected objects. The SDK packages and Linux host tools are external build dependencies.

Both release DOLs link the GameCube libraries built from [libogc2 8b8113b4fc17](Client/Dependencies/README.md). This source includes its upstream headers, notices and component-specific terms. The top-level libogc2, RTEMS and lwIP notices match their copies under LICENSES. The [component notices](LICENSES/GameCube-component-notices.txt) and [additional notices](LICENSES/GameCube-additional-notices.txt) also cover optional components in that tree.

The [Newlib notices](LICENSES/Newlib-notices-reference.txt) come from Newlib 4.6.0.20260123, the version linked by both client builds. The collection also covers additional architectures. See the [build guide](BUILD.md) for the toolchain packages and [GCC runtime notices](LICENSES/GCC-runtime-Debian.txt) for the runtime exception.

The Linux referee is statically linked. The verified rebuild used Debian GCC 14.2.0 and glibc 2.41. Keep the relinkable game source, assets, Makefile and runtime notices available alongside the binary. Check the corresponding sources for [glibc](https://sources.debian.org/src/glibc/) and [GCC](https://sources.debian.org/src/gcc-14/) for the versions used when redistributing a rebuild.

## Sharing a release

Keep the applicable copyright, permission, warranty and attribution notices with copies. Distribute the matching sources and build scripts with the executables, including required dependency sources where applicable. Record changes and dates for further modifications. Retain the [credits](CREDITS.md). Upstream authors and projects do not endorse Bolt Pit by virtue of being credited.
