.set noreorder
.set noat
.section .text.start,"ax",@progbits
.globl _start
_start:
    j boot72
    nop
    nop
    nop
.globl return72
return72:
    j menu_entry72
    nop
.globl hub_hook105
hub_hook105:
    j hub_pad105
    nop
.globl dojo_hook105
dojo_hook105:
    j dojo_pad105
    nop
boot72:
    lui $sp,0x801f
    ori $sp,$sp,0xff00
    lui $t0,%hi(__bss_start)
    addiu $t0,$t0,%lo(__bss_start)
    lui $t1,%hi(__bss_end)
    addiu $t1,$t1,%lo(__bss_end)
1:  beq $t0,$t1,2f
    nop
    sw $zero,0($t0)
    b 1b
    addiu $t0,$t0,4
2:  jal init72
    nop
menu_entry72:
    lui $sp,0x801f
    ori $sp,$sp,0xff00
    jal menu72
    nop
3:  b 3b
    nop
.globl launch72
launch72:
    addiu $t1,$zero,0x44
    addiu $t0,$zero,0xa0
    jalr $t0
    nop
    lui $t0,0x8001
    jr $t0
    nop
/* Exact M24/M29 binaries: pad result is stored in main's stack frame.
 * No call, no stack changes, no live general registers modified except $at
 * from the displaced lw. $k0/$k1 are reserved, unused by these overlays.
 * Both old code paths have synchronous CD reads and GPU fence before poll. */
.macro pad_hook name, button, displaced, resume
\name:
    lw $k0,\button($fp)
    addiu $k1,$zero,9
    andi $k0,$k0,9
    bne $k0,$k1,4f
    nop
    j return72
    nop
4:  lw $1,\displaced($fp)
    j \resume
    nop
.endm
pad_hook hub_pad105,0x1c4,0x104,0x80013f60
pad_hook dojo_pad105,0x1fc,0xfc,0x8001426c
