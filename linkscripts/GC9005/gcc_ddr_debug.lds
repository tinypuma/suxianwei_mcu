/*
 * linker script for GC9005 with GNU ld
 */

/* Program Entry, set to mark it as "used" and avoid gc */
MEMORY
{
ROM (rxai!w) : ORIGIN =0x20000000,LENGTH =3392k
RAM (wxa!ri) : ORIGIN =0x22000000,LENGTH =16*1024k
}
ENTRY(Reset_Handler)
_system_stack_size = 0xB000;

SECTIONS
{
    .init :
    {
        . = ALIGN(4);
        /* vector table locate at ROM */
        *(.vtable_ilm)
        FILL(0xF0A50F5A);
        . = 0x00000200;
        KEEP (*(SORT_NONE(.version)))
        KEEP (*(SORT_NONE(.compiledate)))
        KEEP (*(SORT_NONE(.compiletime)))
		
        . = ALIGN(16);
        KEEP (*(SORT_NONE(.init)))
    } >ROM

    .ilalign :
    {
        . = ALIGN(4);
        /* Create a section label as _ilm_lma which located at ROM */
        PROVIDE( _ilm_lma = . );
    } >ROM
	
    .ialign :
    {
        /* Create a section label as _ilm which located at ROM */
        PROVIDE( _ilm = . );
    } >ROM
	
	/* Code section located at flash */
    .text :
    {
	    *(.text.unlikely .text.unlikely.*)
	    *(.text.startup .text.startup.*)
	    *(.text .text.*)
	    *(.gnu.linkonce.t.*)
	    
	    . = ALIGN(4);
	    PROVIDE(__ctors_start__ = .);
	    KEEP (*(SORT(.init_array.*)))
	    KEEP (*(.init_array))
	    PROVIDE(__ctors_end__ = .);
	    
	    /* section information for usbh class */
	    . = ALIGN(4);
	    __usbh_class_info_start__ = .;
	    KEEP(*(.usbh_class_info))
	    __usbh_class_info_end__ = .;
    } > ROM

    /* .data section which is used for initialized data */

    /* .RISCV.exidx is sorted, so has to go in its own output section.  */
    __exidx_start = .;
    .RISCV.exidx :
    {
	    *(.RISCV.exidx* .gnu.linkonce.armexidx.*)

	    /* This is used by the startup in order to initialize the .data secion */
	    _sidata = .;
    } >ROM
    __exidx_end = .;

    .rodata : 
    {
        . = ALIGN(4);
        *(.rdata)
        *(.rodata .rodata.*)
        /* section information for initial. */
        . = ALIGN(4);
        __rt_init_start = .;
        KEEP(*(SORT(.rti_fn*)))
        __rt_init_end = .;
        /* section information for finsh shell */
        . = ALIGN(4);
        __fsymtab_start = .;
        KEEP(*(FSymTab))
        __fsymtab_end = .;
        . = ALIGN(4);
        __vsymtab_start = .;
        KEEP(*(VSymTab))
        __vsymtab_end = .;
        *(.gnu.linkonce.r.*)
        . = ALIGN(8);
        *(.srodata.cst16)
        *(.srodata.cst8)
        *(.srodata.cst4)
        *(.srodata.cst2)
        *(.srodata .srodata.*)
    } >ROM
	
    .fini :
    {
        KEEP (*(SORT_NONE(.fini)))
    } >ROM
	
    .preinit_array :
    {
        PROVIDE_HIDDEN (__preinit_array_start = .);
        KEEP (*(.preinit_array))
        PROVIDE_HIDDEN (__preinit_array_end = .);
    } >ROM

    .init_array :
    {
        PROVIDE_HIDDEN (__init_array_start = .);
        KEEP (*(SORT_BY_INIT_PRIORITY(.init_array.*) SORT_BY_INIT_PRIORITY(.ctors.*)))
        KEEP (*(.init_array EXCLUDE_FILE (*crtbegin.o *crtbegin?.o *crtend.o *crtend?.o ) .ctors))
        PROVIDE_HIDDEN (__init_array_end = .);
    } >ROM
	
    .fini_array :
    {
        PROVIDE_HIDDEN (__fini_array_start = .);
        KEEP (*(SORT_BY_INIT_PRIORITY(.fini_array.*) SORT_BY_INIT_PRIORITY(.dtors.*)))
        KEEP (*(.fini_array EXCLUDE_FILE (*crtbegin.o *crtbegin?.o *crtend.o *crtend?.o ) .dtors))
        PROVIDE_HIDDEN (__fini_array_end = .);
    } >ROM
	
    .ctors :
    {
        /* gcc uses crtbegin.o to find the start of
         * the constructors, so we make sure it is
         * first.  Because this is a wildcard, it
         * doesn't matter if the user does not
         * actually link against crtbegin.o; the
         * linker won't look for a file to match a
         * wildcard.  The wildcard also means that it
         * doesn't matter which directory crtbegin.o
         * is in.
         */
        KEEP (*crtbegin.o(.ctors))
        KEEP (*crtbegin?.o(.ctors))
        /* We don't want to include the .ctor section from
         * the crtend.o file until after the sorted ctors.
         * The .ctor section from the crtend file contains the
         * end of ctors marker and it must be last
         */
        KEEP (*(EXCLUDE_FILE (*crtend.o *crtend?.o ) .ctors))
        KEEP (*(SORT(.ctors.*)))
        KEEP (*(.ctors))
    } >ROM
	
    .dtors :
    {
        KEEP (*crtbegin.o(.dtors))
        KEEP (*crtbegin?.o(.dtors))
        KEEP (*(EXCLUDE_FILE (*crtend.o *crtend?.o ) .dtors))
        KEEP (*(SORT(.dtors.*)))
        KEEP (*(.dtors))
    } >ROM
	
    .lalign :
    {
        . = ALIGN(4);
        PROVIDE( _data_lma = . );
    } >ROM
	
    .dalign :
    {
        . = ALIGN(4);
        PROVIDE( _data = . );
    } >RAM AT>ROM
	
    .data :
    {
        *(.data .data.*)
        *(.gnu.linkonce.d.*)
        . = ALIGN(8);
        PROVIDE( __global_pointer$ = . + 0x800 );
        *(.sdata .sdata.* .sdata*)
        *(.gnu.linkonce.s.*)
    } >RAM AT>ROM
	
    . = ALIGN(4);
    PROVIDE( _edata = . );
    PROVIDE( edata = . );
	
    __bss_start = .;
    .bss :
    {
        *(.sbss*)
        *(.gnu.linkonce.sb.*)
        *(.bss .bss.*)
        *(.gnu.linkonce.b.*)
        *(COMMON)
        . = ALIGN(0x2000);
        *(.sbdata)
    } > RAM
    __bss_end = .;

    . = ALIGN(4);
    PROVIDE( _end = . );
    PROVIDE( end = . );

    .stack ORIGIN(RAM) + LENGTH(RAM) - _system_stack_size (NOLOAD):
    {
        PROVIDE( _heap_end = . );
        . = _system_stack_size;
        PROVIDE( _sp = . );
    } > RAM
	
    /* Stabs debugging sections.  */
    .stab          0 : { *(.stab) }
}
