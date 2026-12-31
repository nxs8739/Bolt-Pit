# Host Bolt Pit v0.3.3

You need Linux x86-64, Python 3.9 or newer, system CA certificates and a reachable IPv4 address for public play. The launcher uses only the Python standard library. The included `bolt-referee` runs the game simulation. Keep it next to [server.py](server.py) and [advertiser.py](advertiser.py).

## Start a public match

**The default launch advertises your game server’s IP publicly.** In the extracted Server directory, run these commands as a regular user.

```sh
chmod +x bolt-referee
python3 server.py
```

The first command is only necessary if the executable permission was lost while copying or extracting files. Set it during installation. The running service no longer tries to change permissions.

1. Allow inbound **UDP 46464** on the host and any hosting firewall. Behind a router, forward that same UDP port to the game machine. BP4 uses a fixed port. The directory lists one room per public IPv4 address.
2. Allow outbound DNS and HTTPS to `boltpit-sb.duckdns.org`. The startup message includes `BP4 UDP`. Look for `Directory heartbeat accepted.` and your public IP in the [directory](https://boltpit-sb.duckdns.org/).
3. Confirm that a player on another network can join with that IP. An accepted heartbeat checks the HTTPS path. A direct join checks inbound UDP.
4. Press Ctrl+C to stop the server. The listing expires after about 100 seconds without heartbeats, then disappears on page refresh.

No Caddy installation, local master, API key or client login is required. Direct gameplay is unencrypted. Use a host and network you trust.

## Private and custom sessions

| Command | Result |
| --- | --- |
| `python3 server.py --private` | Disable all directory communication. Keep direct joins on the available IPv4 interfaces. |
| `python3 server.py --private --bind 127.0.0.1` | Test only on this machine. |
| `python3 server.py --private --bind 192.168.1.50` | Example LAN bind. Replace the IP with your host’s own LAN IPv4 address. |
| `python3 server.py --maps 4,5,1` | Advertise a rotation of Detached Grounds, Refinery and Natural Station. |
| `python3 server.py --maps 4` | Repeat Detached Grounds. |
| `python3 server.py --master https://directory.example.org` | Use another compatible master. Replace the example hostname. |

**Private means unlisted.** Anyone who can reach UDP 46464 can still join. Use a firewall to restrict access. The `--private` and `--master` flags are mutually exclusive.

## What the server does

The first human starts a round. Eight fighter slots are available, with bots filling vacancies. A late join catches up from the round’s input history. The host frees a slot after eight seconds without valid player traffic. When everyone leaves, the room waits for another player.

Default order is **1** Natural Station, **2** Tech Test, **3** Temple of Ammon, **4** Detached Grounds, **5** Refinery, then back to **1**. The limits are 10 minutes or 50 frags. Allow six seconds between rounds. A public rotation should contain 1–128 entries using IDs 1–5.

A background worker posts to `https://boltpit-sb.duckdns.org/heartbeat` at startup and approximately every 30 seconds. The JSON contains protocol version, port, rotation, current map, human count, capacity, minutes and frag limit. The master derives the listed IPv4 address from the incoming connection. The worker uses the system trust store for HTTPS. The website refreshes separately every 30 seconds.

If the directory goes down, the server keeps accepting direct connections. On `Directory unavailable`, check DNS, the system clock, CA certificates and outbound HTTPS. The worker retries on the next interval. On `Advertising disabled`, check the module and URL before restarting. If an advertised room cannot be joined, verify IPv4 reachability, NAT and UDP forwarding.

[Rebuild and test](../BUILD.md#linux-referee) · [Credits](../CREDITS.md) · [License scope](../LICENSING.md)
