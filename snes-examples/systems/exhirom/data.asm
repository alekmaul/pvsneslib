.include "hdr.asm"

;------------------------------------------------------------------------------
; First 4 MB of the ROM (banks 0-63): .BASE $C0 from hdr.asm, seen at $C0-$FF
.BANK 2
.ORG 0
.SECTION ".lowdata" FREE
lowtext:
.db "TEXT IN THE FIRST 4 MB", 0
.ENDS

;------------------------------------------------------------------------------
; Second half of the ROM (banks 64-125), seen at $40-$7D: .BASE $00
; Bank 65 = CPU bank $41 (bank 64 holds the header and the boot code)
.BANK 65
.ORG 0
.BASE $00
.SECTION ".highdata" FREE
hightext:
.db "TEXT IN THE SECOND HALF", 0
.ENDS