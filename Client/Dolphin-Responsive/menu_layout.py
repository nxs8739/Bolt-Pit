"""Reserve an isolated segment for the in-game options menu on both SDK layouts."""
# Bolt Pit, December 30, 2026. SPDX-License-Identifier: GPL-3.0-only
from pathlib import Path
import sys

source = Path(sys.argv[1])
ld = source.read_text()
include = "INCLUDE libogc_common.ld"
if ld.count(include) == 1:
    # Newer startup code reserves the stack within BSS. Place the menu
    # after it and let the SDK set the lower arena bound after the menu.
    ld = ld.replace(include, (source.parent / "libogc_common.ld").read_text())
    marker = "PROVIDE_HIDDEN( __Arena1Lo"
    if ld.count("bss  PT_LOAD;") != 1 or ld.count(marker) != 1:
        raise SystemExit("Unsupported libogc_common.ld layout")
    ld = ld.replace("bss  PT_LOAD;", "bss  PT_LOAD;\n  options PT_LOAD FLAGS(7);")
    ld = ld.replace(marker, """
    .options ALIGN(32) : {
        KEEP(*(.menu_code*))
        KEEP(*(.menu_const*))
        KEEP(*(.menu_state*))
        . = ALIGN(32);
    } :options
    ASSERT(SIZEOF(.options)>0 && SIZEOF(.options)<=2048, "menu section size")
    ASSERT(ADDR(.options) >= ADDR(.bss) + SIZEOF(.bss), "menu overlaps BSS")
    """ + marker)
else:
    # Historical devkitPPC r44.2 single-file linker script.
    assert 'bss  PT_LOAD;' in ld and '_end = .;' in ld
    ld=ld.replace('bss  PT_LOAD;', 'bss  PT_LOAD;\n  options PT_LOAD FLAGS(7);')
    ld=ld.replace('\n\t_end = .;', '''
        .options : {
            KEEP(*(.menu_code*))
            KEEP(*(.menu_const*))
            KEEP(*(.menu_state*))
            . = ALIGN(32);
        } :options
        ASSERT(SIZEOF(.options)>0 && SIZEOF(.options)<=2048, "menu section size")
        _end = .;''')
    ld=ld.replace('__stack_end = (__bss_start + SIZEOF(.bss));','__stack_end = ADDR(.options) + SIZEOF(.options);')
    assert 'ADDR(.options)' in ld and '.options :' in ld
Path(sys.argv[2]).write_text(ld)
