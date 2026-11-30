.set noreorder
.set noat
.text
.globl gte_screen115
# Scalar o32 ABI: a0 packed signed x/y, a1 positive z, v0 packed SXY2.
# No output pointer, no stack writes. Explicit COP2 transfer delays.
gte_screen115:
    mtc2 $a0,$0
    mtc2 $a1,$1
    nop
    nop
    .word 0x4a180001
    nop
    nop
    mfc2 $v0,$14
    nop
    jr $ra
    nop
