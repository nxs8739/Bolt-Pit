# Build Bolt Pit v0.3.3

The two release DOLs at the repository root were compiled from the source in `Client/` with the toolchain below. Run commands in Bash from the repository root. The build writes to `build/` so you can compare both outputs with the release files.

## Quick start

With the listed devkitPPC packages installed under `/opt/devkitpro`, run the following on an unmodified checkout. Use [the setup instructions](#linux-setup) for a different location or an isolated installation.

```bash
sha256sum -c --quiet SHA256SUMS.txt &&
bash build-clients.sh &&
sha256sum -c Client/REBUILD-SHA256SUMS.txt &&
cmp build/GameCube-Compat-rebuilt.dol BoltPit-v0.3.3-Compat.dol &&
cmp build/Dolphin-Responsive-rebuilt.dol BoltPit-v0.3.3-Dolphin-Responsive.dol
```

Both checksum lines should say `OK`. Each `cmp` exits silently on an exact match. After changing source files, run `bash build-clients.sh` on its own. The published checksums apply to v0.3.3 as shipped.

## Linux setup

The verified host used Debian 13 x86-64, Bash 5.2.37, GNU Make 4.4.1, Python 3.12.16, GNU coreutils 9.7 and GNU sed 4.9. The isolated installation used GNU tar 1.35 and Zstandard 1.5.7. On Debian or Kubuntu, install the host tools if needed.

```bash
sudo apt-get install build-essential python3 coreutils sed tar zstd
```

Use [devkitPro](https://devkitpro.org/wiki/Getting_Started) for the PowerPC tools. These are the five packages used for both DOLs. The [package manifest](Client/TOOLCHAIN-SHA256SUMS.txt) lists their full archive names and SHA-256 digests.

| Package | Verified version |
| --- | --- |
| devkitppc-gcc | 16.2.0-1 |
| devkitppc-binutils | 2.47-2 |
| devkitppc-newlib | 4.6.0.20260123-4 |
| devkitppc-crtls | 2.1.0-1 |
| devkitppc-rules | 1.2.1-1 |

Both targets use [libogc2 revision 8b8113b4fc173cfe751d8f9c13ab91081abf2ae8](Client/Dependencies/README.md). Its required sources are included. The script builds `libogc.a` and `libbba.a` locally. The [library table](#libraries-linked-into-both-dols) covers all six target archives. No additional libogc installation, network access or Git checkout is needed for the build.

For an installed SDK in another location, export `DEVKITPRO` as the installation prefix and `DEVKITPPC` as `$DEVKITPRO/devkitPPC`. Use a path without spaces and run the quick start above.

### Isolated build from the five package archives

If you have the five packages in a local cache, set `PKGS` to their directory. This alternative verifies their checksums, extracts an isolated SDK, builds both targets and removes only the temporary SDK when finished. The DOLs remain in `build/`.

```bash
PKGS="$HOME/Downloads/devkitppc"
(
  set -eu
  manifest="$PWD/Client/TOOLCHAIN-SHA256SUMS.txt"
  sdk=$(mktemp -d /tmp/boltpit-sdk.XXXXXXXX)
  trap 'rm -rf -- "$sdk"' EXIT
  (
    cd "$PKGS"
    sha256sum -c "$manifest"
    while read -r digest package; do
      tar --warning=no-unknown-keyword -xf "$package" -C "$sdk" opt/devkitpro
    done < "$manifest"
  )
  export DEVKITPRO="$sdk/opt/devkitpro"
  export DEVKITPPC="$DEVKITPRO/devkitPPC"
  bash build-clients.sh
  sha256sum -c Client/REBUILD-SHA256SUMS.txt
)
```

## Libraries linked into both DOLs

Both release DOLs use the same six static libraries. The table records the number of object files selected from each archive in each link. The [full linker inventory](Client/LINK-INPUTS.txt) lists every selected member, all 86 client objects, startup files, SDK input hashes and both release hashes. The compiler can discard unused sections of selected objects.

| Archive | Source or package | Role | Compat | Responsive |
| --- | --- | --- | ---: | ---: |
| `libbba.a` | [libogc2 8b8113b4fc17](Client/Dependencies/README.md) | Broadband adapter interfaces, lwIP, DHCP and UDP | 22 | 22 |
| `libogc.a` | [libogc2 8b8113b4fc17](Client/Dependencies/README.md) | Console startup, video, controllers, audio, timing, threads and memory | 54 | 54 |
| `libc.a` | devkitppc-newlib 4.6.0.20260123-4 | C runtime | 109 | 109 |
| `libm.a` | devkitppc-newlib 4.6.0.20260123-4 | Math routines | 12 | 12 |
| `libsysbase.a` | devkitppc-newlib 4.6.0.20260123-4 | System calls, clocks and I/O support | 24 | 24 |
| `libgcc.a` | devkitppc-gcc 16.2.0-1 | Compiler runtime helpers | 9 | 9 |

The two Makefiles request `-lbba -logc -lm -lc`. The compiler driver also selects `libgcc.a` and `libsysbase.a`. The SDK’s `sysbase.specs` supplies the system interface. The two libogc2 libraries are built from the bundled source. lwIP and the adapter drivers are part of the network library. No separate networking package is needed.

The SDK supplies `ecrti.o`, `crtbegin.o`, `crtend.o` and `ecrtn.o` through devkitppc-gcc, and `crtmain.o` through devkitppc-newlib. The console entry code `ogc_crt0.o` comes from `libogc.a`. The two SDK linker scripts come from devkitppc-crtls 2.1.0-1. The project generates `gc/options.ld` for each link.

### Compiler and linker settings

Both targets use `powerpc-eabi-gcc` with GNU C17, `-mcpu=750 -meabi -mhard-float`, `-O2`, `-fwrapv`, `-fno-strict-aliasing` and per-function and per-data sections. The menu object uses `-Os` and `-msdata=none`. The linker uses `-mogc`, the generated script and `--gc-sections`. Only [Dolphin Responsive](Client/Dolphin-Responsive/Makefile) adds `--wrap=EXI_GetIDEx` for SP1. [GameCube Compat](Client/GameCube-Compat/Makefile) uses the regular adapter path.

The inventory comes from GNU ld maps generated during clean builds with `-Wl,-Map=...` and `-Wl,-t`. Both files matched the release bytes with and without tracing. See [runtime notices](LICENSING.md#runtime-libraries) and [credits](CREDITS.md).

### Host tools and libraries

GNU Make and Bash drive the build. The devkitPPC programs include GCC, the assembler, the archiver, GNU ld 2.47.20260726, objcopy and nm. Python uses standard modules including `glob`, `os`, `pathlib`, `struct`, `subprocess`, `sys` and `wave`. The two client builds need no pip packages or Dolphin installation. Asset conversion tools are optional because the game data is included.

On the verified Debian host, the cross-compiler tools use glibc 2.41 and its math library. The following shared libraries support the Linux tools only. The operating system supplies them with those tools.

| Host tool | Linux shared libraries observed |
| --- | --- |
| Compiler, assembler, archiver, linker, nm, objcopy, Make and shell utilities | `libc.so.6`, `libm.so.6`, `libtinfo.so.6` |
| Python interpreter | `libc.so.6`, `libm.so.6`, `libpthread.so.0`, `libdl.so.2`, `libutil.so.1` |
| GNU sed, tar, cp and mkdir | `libc.so.6`, `libacl.so.1`, `libattr.so.1`, `libselinux.so.1`, `libpcre2-8.so.0` |
| SHA-256 checks and SDK decompression | `libc.so.6`, `libcrypto.so.3`, `libz.so.1`, `libzstd.so.1`, `liblzma.so.5`, `liblz4.so.1`, `libxxhash.so.0` |

## Client outputs

| Source | Build output | Release file | Bytes | Menu address |
| --- | --- | --- | ---: | --- |
| [GameCube Compat](Client/GameCube-Compat/) | `build/GameCube-Compat-rebuilt.dol` | [Compat](BoltPit-v0.3.3-Compat.dol) | 10,642,720 | `0x80b45820` |
| [Dolphin Responsive](Client/Dolphin-Responsive/) | `build/Dolphin-Responsive-rebuilt.dol` | [Responsive](BoltPit-v0.3.3-Dolphin-Responsive.dol) | 10,644,416 | `0x80b45ee0` |

[build-clients.sh](build-clients.sh) uses temporary copies of both client trees. It builds the libraries, runs `make T=gc` with GNU C17 for each client, then converts each ELF to DOL with `dol.py`. Use `JOBS=2 bash build-clients.sh` to limit parallelism.

Both clients start at `0x80003100`. The menu layout generator reads `ogc.ld` and `libogc_common.ld` from devkitppc-crtls. It places a 640-byte menu after BSS and before the arena with a 2 KiB limit. The [build checks](Client/check-build.py) verify memory ranges, entry point, menu symbols, arena boundary, embedded maps and music, IPv4 preset and the Dolphin-only SP1 wrapper. The script copies the DOLs only after both pass.

## Linux referee

The [dedicated server](Server/README.md) includes the Python launcher and heartbeat module. Run those directly with Python 3.9 or newer. The native referee was built with Debian GCC 14.2.0, GNU binutils 2.44 and glibc 2.41. The Makefile uses `-static` and links libm. The following command compiles a separate copy and compares it with [the bundled referee](Server/bolt-referee).

```bash
(
  set -eu
  work=$(mktemp -d /tmp/boltpit-server.XXXXXXXX)
  trap 'rm -rf -- "$work"' EXIT
  cp -R Server "$work/Server"
  rm -rf "$work/Server/head"
  rm -f "$work/Server/bolt-referee"
  make -C "$work/Server" T=head referee
  mkdir -p build
  cp "$work/Server/bolt-referee" build/bolt-referee
  sha256sum build/bolt-referee
  cmp Server/bolt-referee build/bolt-referee
)
```

For the optional simulation and network tests, use a clean working copy with UDP 46464 available. The tests generate local files and rebuild the referee. The loopback launchers use `--private`.

```bash
(
  set -eu
  cd Server
  make T=head score-test audio-test
  python3 -B join_test.py
  python3 -B rotation_test.py
)
```

## Asset inputs

All three trees include the resources needed for a normal build. The assembler embeds `game.wad` and the two IMA tracks. The Makefile uses `soundbank.py` to build the six-sample sound bank from `sounds/*.wav`. Regeneration is optional and can overwrite the supplied assets.

- **Maps** — To recreate the packed WAD in a scratch copy, place the [FreeDM 0.13.0](https://github.com/freedoom/freedoom/releases/tag/v0.13.0) file at `../freedm-0.13.0/freedm.wad` relative to that source directory. Run `python3 pack.py` from the source directory. The script depends on that release’s lump order.
- **Music** — From the source directory, use Python 3.11 with NumPy, SciPy, FluidSynth and the separate TimGM6mb soundfont. Run `python3.11 music/render.py /path/to/TimGM6mb.sf2`. The renderer uses Python’s audioop module. Run `python3.11 music/test.py` with a C compiler to check both loops.
- **Sound effects** — Run `python3 soundbank.py` to regenerate `soundbank.inc`. The script expects the six supplied mono 32 kHz, 16-bit WAVs.

## Verification

- Clean builds from the five verified packages reproduced both release DOLs byte for byte. Both passed the ELF and DOL checks and reached their menus in Dolphin 2609b with OpenGL and Dual Core off.
- The emulator did not reliably accept automated controller input. Separate test executables with a temporary A and START input wrapper entered Solo vs Bots and rendered an active match. Linking without that wrapper reproduced the release hashes. Only the unmodified builds are distributed.
- Physical GameCube operation, normal controller input, full matches and online joins still need testing on these DOLs. For online play, check a join, the START menu, leaving, rejoining and a map change. Use Compat on hardware and Responsive in Dolphin.
- The Linux referee rebuilt byte for byte. Server tests covered all five maps, 50-frag finishes, positional audio, capacity, timeout, bot takeover and rejoining. Two headless clients agreed across 106,000 simulation ticks and a complete rotation.
- Isolated HTTPS tests covered the default directory hostname, certificate handling, listing updates, expiry and re-registration. Direct BP4 traffic continued during a directory outage.
