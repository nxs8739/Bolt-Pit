# Dolphin Responsive · v0.3.3

Use [the Responsive DOL](../../BoltPit-v0.3.3-Dolphin-Responsive.dol) in Dolphin. For multiplayer, stop the game, set GameCube SP1 to **Broadband Adapter (HLE)** and turn **Dual Core off**. Check per-game overrides as well as global settings. Configure port 1 as a GameCube controller and open the DOL.

Select **Join Server**. Replace the prefilled IP with the IPv4 address of a game host from the [directory](https://boltpit-sb.duckdns.org/). Allow time for adapter initialization, DHCP and synchronization.

| Message | What to check |
| --- | --- |
| BBA INIT FAILED | Stop emulation and check the SP1 adapter selection. |
| NO LOCAL IP | Check that the adapter is connected and DHCP is available. |
| SOCKET OPEN FAILED | Stop emulation, check the emulated network configuration and retry. |
| SERVER FULL | Choose another host. |
| CONNECTION LOST | Check the game IP, network stability and host reachability on UDP 46464. |

The C-stick deadzone starts at 17. If it drifts, press START and increase it with D-pad right. Higher values filter isolated stick spikes. During an online match, START opens options without pausing the round.

This version uses a different SP1 ID read, reuses converted framebuffer rows and can process network packets between display updates. It runs the same BP4 simulation as Compat. Use [Compat](../GameCube-Compat/) on physical hardware.

[Controls](../../README.md#controller) · [Build](../../BUILD.md) · [Credits](../../CREDITS.md) · [License scope](../../LICENSING.md)
