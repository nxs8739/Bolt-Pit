# Bolt Pit credits

**BEANZ** directed the project, selected the levels and soundtrack, designed the play experience, hosted the game services and tested on GameCube and Dolphin. ChatGPT assisted with code, debugging, tests and documentation. Bolt Pit integrates existing open-source work with its own arena rules, eight-player support, bots, controls, split screen, audio integration, BP4 multiplayer, Linux referee and directory heartbeat.

## Engine and ports

- **id Software** created Doom. **Simon Howard** and the [Chocolate Doom community](https://github.com/chocolate-doom/chocolate-doom) contributed the portable engine code. **ozkl and contributors** developed [DoomGeneric](https://github.com/ozkl/doomgeneric), the port adapted here. Its repository history includes [Maxime Vince’s fbDOOM](https://github.com/maximevince/fbDOOM).
- Retained sources also credit **Raven Software**, **Andrey Budko** (PrBoom+ work), **Ben Ryves**, **David Flater**, **Florian**, **Techflash** and others. Some retained platform backends are unused in the distributed executables. Original file notices remain authoritative.
- The **Free Software Foundation** holds copyright in the GnuPG-derived [checksum implementation](Server/sha1.c). Its GPL version 3 or later notice remains intact.

## FreeDM arenas

The [Freedoom project](https://freedoom.github.io/) provided [FreeDM 0.13.0](https://github.com/freedoom/freedoom/releases/tag/v0.13.0). [The packer](Server/pack.py) selects and reorders the maps, filters map objects, disables level exits, preserves teleport destinations, substitutes unused patches and consolidates duplicate data.

| Bolt Pit slot | In-game name | FreeDM map | Level credit |
| --- | --- | --- | --- |
| 1 | Natural Station | MAP02 | See DM02 note below |
| 2 | Tech Test | MAP01 | Luiz Henrique “Xindage” Gasparin Jerônimo |
| 3 | Temple of Ammon | MAP06 | Catoptromancy and Xindage |
| 4 | Detached Grounds | MAP10 | Xindage |
| 5 | Refinery | MAP21 | Jim “Rellik” McDougald |

The embedded FreeDM text calls DM02 **Natural Station**. The [upstream level credits](https://github.com/freedoom/freedoom/blob/master/CREDITS-LEVELS) credit Jason “Hellbent” Root for DM02 under the title **Natural Selection**. The slot matches, but authorship of this exact revision remains unconfirmed.

## Art, sound and music

FreeDM contributors created the game’s source graphics, textures, sprites, palette and effects. See their [complete contributor list](Server/CREDITS.txt), [track credits](Server/CREDITS-MUSIC.txt) and [redistribution terms](Server/COPYING.txt). These original files accompany each source tree.

| Use | FreeDM source | Author |
| --- | --- | --- |
| Menu, match setup and address entry | Metadata · DM18 | Korp |
| Matches and results | Paranoia · DM10 | Tyler “Picklehammer” Pantella |

The [music renderer](Server/music/render.py) uses FluidSynth and Tim Brechbill’s TimGM6mb soundfont, with NumPy and SciPy for processing. The package includes the MIDI files and rendered 16 kHz mono IMA tracks. The soundfont and rendering tools are separate.

[Six sound inputs](Server/sounds/) supply the automatic (DSPISTOL), shotgun (DSSHOTGN), damage (DSPLPAIN), teleport (DSTELEPT), death (DSPLDETH) and respawn (DSITMBK). The project credits these collectively to FreeDM because the supplied roster does not assign each effect to an individual.

**DejaVu Sans Mono Bold** supplies the bitmap glyphs. Credit to Bitstream, Štěpán Roh and the DejaVu contributors. See the [font notice](Server/font-license.txt).

## Platforms and tools

- **devkitPro**, Dave Murphy and the GNU toolchain contributors provided devkitPPC, GCC and related build tools. Both DOLs use the Newlib C and math libraries, devkitPro system support (libsysbase) and the GCC runtime. The [build record](BUILD.md#libraries-linked-into-both-dols) lists versions and objects.
- **Michael Wiedenbauer (shagkur), Dave Murphy (WinterMute), Extrems’ Corner.org and contributors** maintain the libogc family. Bolt Pit targets [libogc2](https://github.com/extremscorner/libogc2). Platform notices also credit OAR for RTEMS and Division Incorporated. The [included source subset](Client/Dependencies/README.md) preserves the upstream headers and notices.
- **Adam Dunkels**, the Swedish Institute of Computer Science, Leon Woestenberg, Axon Digital Design and other lwIP contributors provided networking code. **Extrems** contributed the ENC28J60 driver.
- The Linux build uses GCC and the GNU C Library. Python runs the server and advertiser. Swiss and Dolphin are separate programs used to launch or test the game.

[License scope and notices](LICENSING.md) · [Build instructions](BUILD.md) · [Release changes](CHANGELOG.md)
