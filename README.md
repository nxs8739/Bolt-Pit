# Bolt Pit

**v0.3.3 · GameCube and Dolphin · Solo, split screen and online deathmatch**

Bolt Pit is a free, Doom-based arena shooter for Nintendo GameCube. Play against bots, challenge a friend on the same screen or join an eight-fighter match online. The five arenas, two weapons, music and effects are built into each DOL. Offline play needs no external WAD, account or server.

**[Find a server](https://boltpit-sb.duckdns.org/) · [Host a match](Server/README.md) · [Build from source](BUILD.md) · [Credits and licenses](CREDITS.md)**

BEANZ developed Bolt Pit with AI assistance using work from id Software, the Doom source-port community, DoomGeneric, Freedoom / FreeDM and GameCube homebrew developers. The [credits](CREDITS.md) identify the upstream authors, the content used and the changes made for this project.

## Choose one DOL

| Platform | Game file | Source and setup |
| --- | --- | --- |
| Nintendo GameCube | [BoltPit-v0.3.3-Compat.dol](BoltPit-v0.3.3-Compat.dol) | [GameCube Compat](Client/GameCube-Compat/) |
| Dolphin | [BoltPit-v0.3.3-Dolphin-Responsive.dol](BoltPit-v0.3.3-Dolphin-Responsive.dol) | [Dolphin Responsive](Client/Dolphin-Responsive/) |

On **GameCube**, copy Compat to your SD card and launch it through Swiss. For online play, use a compatible network adapter and a network with DHCP. BEANZ tested with ETH2GC.

In **Dolphin**, stop emulation, turn **Dual Core off** and configure GameCube SP1 as **Broadband Adapter (HLE)** for online play. Open the Responsive DOL. The two builds use the same BP4 game servers. The Dolphin build changes adapter detection and services network traffic during display waits.

## Join an online match

1. Open the [server directory](https://boltpit-sb.duckdns.org/) on your phone or computer. Choose a server with an open player slot.
2. In Bolt Pit, choose **Join Server**. Both DOLs prefill `163.245.222.210`. **Enter the IPv4 address from the listing**, even if the prefilled address looks valid.
3. Select a number with D-pad left/right. Use up/down to change it, or hold X for steps of ten. Press A to join or B to go back. The port is fixed at UDP 46464.
4. Give the game time to catch up if a round is already underway. **SYNC** shows progress through that round.

The website lists servers. Your game connects directly to the host, so a known game IP also works during a directory outage. No player login is required. Use a host you trust. BP4 gameplay traffic is unencrypted.

A match starts with the first human. Bots fill unused slots. Online rounds end at 50 frags or 10 minutes, then rotate after a six-second intermission while players remain. The directory counts humans only. Its display can lag behind the game by a heartbeat and a page refresh.

## Play locally

Choose **Solo vs Bots** or **Split Screen**. Pick an arena, 2–8 fighters, 1–10 minutes and a frag limit from 5 to 50 in steps of five. Choose two fighters in split screen for a duel without bots. A advances through setup. START launches immediately.

Each new local setup starts on Natural Station with four fighters, 10 minutes and 20 frags. Match settings reset between setups.

## Controller

| Action | Input |
| --- | --- |
| Move and strafe | Main stick |
| Turn / slow the turn rate | C-stick / hold L |
| Fire | R or A |
| Switch between automatic and shotgun | X |
| Use doors and switches | B |
| Show scores | Hold Y or Z |
| Pause locally or open online options | START |
| Adjust C-stick deadzone in options | D-pad left/right |
| Resume / leave from options | A or START / B |

**Online options leave the match running.** Your fighter can still take damage. Deadzone changes last until you exit the game. Compat starts at 29 and Dolphin at 17.

## Troubleshooting

- **Stuttering or jumps online** — Try wired Ethernet first. BEANZ saw intermittent pauses over laptop Wi-Fi that cleared on Ethernet.
- **Dolphin freezes** — Check both the global setting and the per-game override for Dual Core. Disabling it resolved the freeze on the tested setup.
- **No connection** — Recheck the game IP and adapter, then verify DHCP. A host can appear in the directory while inbound UDP is blocked.
- **Server full** — Pick another listing or wait for a slot. A disconnected player can remain counted until the host times out the connection.

## Source and distribution

[Build environment and libraries](BUILD.md#libraries-linked-into-both-dols) · [Full linker inventory](Client/LINK-INPUTS.txt) · [SDK package checksums](Client/TOOLCHAIN-SHA256SUMS.txt)

Both DOLs were compiled with devkitPPC GCC 16.2.0 and the [included libogc2 source](Client/Dependencies/README.md). Follow the [build guide](BUILD.md) to compile both clients with `bash build-clients.sh` and compare the results byte for byte with the files above.

The [server folder](Server/) contains the Python launcher, automatic heartbeat module, Linux x86-64 referee and its source. The public directory service runs separately. Only hosts need the server package.

BEANZ’s original contributions in this release and the combined game are distributed under the [GNU GPL version 3](LICENSE). Third-party code, maps, textures, fonts, sounds and music retain their respective terms. See [licensing details](LICENSING.md), [changes](CHANGELOG.md) and [verification](BUILD.md#verification).
