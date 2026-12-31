.section .rodata
.balign 32
.globl wadstart,wadend
wadstart:
.incbin "game.wad"
wadend:
.balign 32
.globl metadata,metadata_end,paranoia,paranoia_end
metadata:
.incbin "music/Metadata.ima"
metadata_end:
paranoia:
.incbin "music/Paranoia.ima"
paranoia_end:
#ifndef GEKKO
.section .note.GNU-stack,"",@progbits
#endif
