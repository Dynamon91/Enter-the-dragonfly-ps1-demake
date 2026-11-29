ENTRY(_start)
SECTIONS {
 . = 0x801e0000;
 .text : { *(.text.start) *(.text*) }
 .rodata : { *(.rodata*) }
 .data : { *(.data*) *(.sdata*) *(.got*) }
 .bss (NOLOAD) : { . = ALIGN(4); __bss_start = .; *(.bss*) *(.sbss*) *(COMMON) . = ALIGN(4); __bss_end = .; }
 /DISCARD/ : { *(.MIPS.abiflags) *(.reginfo) *(.pdr) *(.comment) *(.note*) *(.gnu.attributes) }
 ASSERT(return72 == 0x801e0010,"return vector moved")
 ASSERT(resume_vector109 == 0x801e0018,"resume ABI")
 ASSERT(checkpoint_vector109 == 0x801e0020,"checkpoint ABI")
 ASSERT(respawn_vector109 == 0x801e0028,"respawn ABI")
 ASSERT(. < 0x801ea000,"resident loader overlaps session state")
}
