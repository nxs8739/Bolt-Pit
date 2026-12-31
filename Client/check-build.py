"""Check a fresh v0.3.3 GameCube link before copying either DOL into build/."""
# SPDX-License-Identifier: GPL-3.0-only
import os
from pathlib import Path
import struct
import subprocess
import sys

def require(ok, description):
    if not ok:
        raise SystemExit(f"{variant} failed the {description} check")

variant, path = sys.argv[1:]
data = Path(path).read_bytes()
h = struct.unpack_from(">57I", data)
loads = [(i, h[i], h[18+i], h[36+i]) for i in range(18) if h[36+i]]
require([i for i, *_ in loads] == [0, 1, 7], "DOL segment count")
_, _, code, length = loads[0]
_, _, menu, size = loads[1]
bss, count, entry = h[54:]
require(entry == code == 0x80003100, "entry")
require(0 < size <= 2048 and bss + count == menu, "menu placement")
intervals = [(bss, bss + count)]
end = 256
for _, offset, addr, n in sorted(loads, key=lambda seg: seg[1]):
    require(offset == end and offset % 32 == addr % 32 == n % 32 == 0, "load alignment")
    end += n
    intervals.append((addr, addr+n))
require(end == len(data), "DOL length")
last = 0x80003100
for a, b in sorted(intervals):
    require(last <= a < b <= 0x817fff00, "MEM1 region and overlap")
    last = b
nm = Path(os.environ["DEVKITPPC"]) / "bin/powerpc-eabi-nm"
symbols = {}
for row in subprocess.check_output([nm, "gc/game"], text=True).splitlines():
    fields = row.split()
    if len(fields) == 3:
        symbols[fields[2]] = int(fields[0], 16)
require(symbols["__bss_end"] == menu and symbols["__Arena1Lo"] >= menu + size, "arena boundary")
for name in ("room_leave", "room_scan", "room_present"):
    require(menu <= symbols[name] < menu + size, name)
require(("__wrap_EXI_GetIDEx" in symbols) == (variant == "Dolphin-Responsive"), "SP1 variant")
for asset in ("game.wad", "music/Metadata.ima", "music/Paranoia.ima"):
    require(Path(asset).read_bytes() in data, asset)
require(struct.pack(">4I", 163, 245, 222, 210) in data, "original address")
print(f"{variant} checked. Menu {size} bytes at {menu:#x}, arena at {symbols['__Arena1Lo']:#x}.")
