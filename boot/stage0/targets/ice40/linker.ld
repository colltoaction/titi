OUTPUT_ARCH( "riscv" )
ENTRY( _start )

MEMORY
{
  ram (rwx) : ORIGIN = 0x00000000, LENGTH = 8K
}

SECTIONS
{
  .text : {
    *(.text)
  } >ram

  .data : {
    *(.data)
  } >ram

  .bss : {
    *(.bss)
  } >ram
}
