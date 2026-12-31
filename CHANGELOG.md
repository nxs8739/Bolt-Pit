# Bolt Pit v0.3.3

## Build update · December 31, 2026

Both DOLs were built with devkitPPC GCC 16.2.0, Newlib 4.6.0.20260123 and the bundled libogc2 source at `8b8113b4fc17`. The client Makefiles use GNU C17. The linker places the online options menu after BSS. [Build instructions](BUILD.md) include the package versions, checksums and verification commands. Compat keeps the console input and network behavior. Only Dolphin Responsive uses the SP1 wrapper and extra network polling.

BEANZ’s original code in this release uses GPL v3. Upstream code and assets retain their licenses. See [credits](CREDITS.md) and [license details](LICENSING.md).

## Dedicated server · December 29–30, 2026

- The dedicated server uses the production HTTPS directory by default. The advertiser runs separately from the match. Hosts can opt out with `--private` or select another master with `--master`.
- Startup leaves referee permissions alone for read-only installations. Loopback test launchers disable advertising.

## Game and engine adaptations · December 2026

Bolt Pit adapts DoomGeneric and FreeDM for eight fighters, bot fill, two weapons, local split screen, embedded assets, GameCube controls, positional audio, direct online play and a Linux referee. Engine changes include eight slots in `doomdef.h` and sound triggers in `p_pspr.c`, `p_inter.c`, `p_mobj.c` and `p_telept.c`. The source trees contain modified versions of the upstream engine.

The client trees share the online menu and keep separate display implementations. The Responsive edition adds the SP1 read wrapper and extra network polling for Dolphin. Compat retains the console behavior. See [credits](CREDITS.md) and [licensing](LICENSING.md).
