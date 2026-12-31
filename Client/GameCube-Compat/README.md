# GameCube Compat · v0.3.3

Use [the Compat DOL](../../BoltPit-v0.3.3-Compat.dol) on a physical GameCube. Copy it to your SD card, launch Swiss and open the DOL. Both offline modes work from that file alone. Plug a second controller into port 2 for split screen.

For multiplayer, connect your adapter before launching, use wired Ethernet and enable DHCP on the network. Choose **Join Server** and enter a game address from the [directory](https://boltpit-sb.duckdns.org/). Replace the prefilled address with the game host’s IPv4 address.

This build keeps the console timing and uses the standard adapter path. It does not include Dolphin's EXI wrapper or extra network polling. START opens online options. The game keeps simulating the match. The C-stick deadzone starts at 29 and can be adjusted from 17 to 49 in steps of four. At 17 the extra two-sample filter is off.

If the address screen closes without joining, check the adapter, cable and DHCP lease first. The Compat build gives less detailed startup errors than the Dolphin build.

[Controls](../../README.md#controller) · [Build](../../BUILD.md) · [Credits](../../CREDITS.md) · [License scope](../../LICENSING.md)
