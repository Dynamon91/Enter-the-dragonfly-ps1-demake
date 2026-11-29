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
.macro pad_hook name, button, displaced, resume, world, healthhi, healthlo
\name:
    /* First valid poll after initialization: preserve all caller registers. */
    lui $k0,%hi(pending106)
    lw $k0,%lo(pending106)($k0)
    nop
    beq $k0,$zero,5f
    nop
    lw $k0,\displaced($fp)
    nop
    lw $k0,0($k0)
    nop
    beq $k0,$zero,5f
    nop
    addiu $sp,$sp,-96
    sw $1,16($sp)
    sw $2,20($sp)
    sw $3,24($sp)
    sw $4,28($sp)
    sw $5,32($sp)
    sw $6,36($sp)
    sw $7,40($sp)
    sw $8,44($sp)
    sw $9,48($sp)
    sw $10,52($sp)
    sw $11,56($sp)
    sw $12,60($sp)
    sw $13,64($sp)
    sw $14,68($sp)
    sw $15,72($sp)
    sw $24,76($sp)
    sw $25,80($sp)
    sw $ra,84($sp)
    mfhi $k0
    mflo $k1
    sw $k0,88($sp)
    sw $k1,92($sp)
    jal resume106
    addiu $4,$zero,\world
    lw $k0,88($sp)
    lw $k1,92($sp)
    mthi $k0
    mtlo $k1
    lw $1,16($sp)
    lw $2,20($sp)
    lw $3,24($sp)
    lw $4,28($sp)
    lw $5,32($sp)
    lw $6,36($sp)
    lw $7,40($sp)
    lw $8,44($sp)
    lw $9,48($sp)
    lw $10,52($sp)
    lw $11,56($sp)
    lw $12,60($sp)
    lw $13,64($sp)
    lw $14,68($sp)
    lw $15,72($sp)
    lw $24,76($sp)
    lw $25,80($sp)
    lw $ra,84($sp)
    addiu $sp,$sp,96
5:  lw $k0,\button($fp)
    addiu $k1,$zero,9
    andi $k0,$k0,9
    bne $k0,$k1,7f
    nop
    lw $k0,\displaced($fp)
    nop
    lw $k0,0($k0)
    nop
    beq $k0,$zero,6f
    nop
    addiu $sp,$sp,-16
    jal checkpoint106
    addiu $4,$zero,\world
6:  j return72
    nop
7:  /* Normal gameplay: detect zero health only after successful init. */
    lw $k0,\displaced($fp)
    nop
    lw $k0,0($k0)
    nop
    beq $k0,$zero,4f
    nop
    lui $k0,%hi(pending106)
    lw $k0,%lo(pending106)($k0)
    nop
    bne $k0,$zero,4f
    nop
    lui $k0,\healthhi
    lw $k0,\healthlo($k0)
    nop
    bne $k0,$zero,4f
    nop
    addiu $sp,$sp,-16
    jal respawn108
    addiu $4,$zero,\world
    j return72
    nop
4:  lw $1,\displaced($fp)
    j \resume
    nop
.endm
pad_hook hub_pad105,0x1c4,0x104,0x80013f60,0,0x8019,-0x948
pad_hook dojo_pad105,0x1fc,0xfc,0x8001426c,1,0x8018,-0x4610
