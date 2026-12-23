/* AC3ext: where the program goes.
 *
 * As ps2sdk's own script (text, data and the zeroed part behind it), but at
 * 3 MB, behind the game's RAM image,
 * but for the small data: every variable and constant of up to 8 bytes
 * (-G8, reached with one instruction through $gp) lives in the scratchpad,
 * one cycle away and never in the 8 KB data cache. There are about 900 of
 * them, one here and one there between large arrays: each used to be a cache
 * line of its own. Larger hot tables join them with AC3_HOT (ac3/scratchpad.h,
 * which has the map of the 16 KB).
 *
 * The file holds their start values, loaded behind .bss (the section's load
 * address); game/platform/ps2/start.S copies them up before anything else
 * runs. Makefile.native's last step makes the segment's address the load
 * address too, because loaders go by that one and write it by DMA. */

ENTRY(ac3_start)

PHDRS
{
    main PT_LOAD;
    hot  PT_LOAD;
}

SECTIONS
{
    /* The game's 2 MB of RAM first: two pages of 1 MB each for the TLB
     * (guest_map.c). Not in the file; main() clears it. */
    g_ram = 0x00100000;
    .text 0x00300000 : {
        _ftext = .;
        INCLUDE game/platform/ps2/text_order.ld
        *(.text .text.* .gnu.linkonce.t*)
        KEEP(*(.init))
        KEEP(*(.fini))
        QUAD(0)
    } :main
    PROVIDE(_etext = .);
    PROVIDE(etext = .);

    .ctors ALIGN(16) : {
        KEEP(*crtbegin*.o(.ctors))
        KEEP(*(EXCLUDE_FILE(*crtend*.o) .ctors))
        KEEP(*(SORT(.ctors.*)))
        KEEP(*(.ctors))
    } :main
    .dtors ALIGN(16) : {
        KEEP(*crtbegin*.o(.dtors))
        KEEP(*(EXCLUDE_FILE(*crtend*.o) .dtors))
        KEEP(*(SORT(.dtors.*)))
        KEEP(*(.dtors))
    } :main
    .reginfo : { *(.reginfo) } :main

    .data ALIGN(128) : {
        _fdata = .;
        *(.data .data.* .gnu.linkonce.d*)
        SORT(CONSTRUCTORS)
    } :main
    .rodata ALIGN(128) : { *(.rodata .rodata.* .gnu.linkonce.r* .rdata) } :main
    /* (PROFILE=gen: platform/ps2/profile.c) */
    .gcov_info ALIGN(16) : { __gcov_info_start = .; KEEP(*(.gcov_info)) __gcov_info_end = .; } :main
    .gcc_except_table ALIGN(128) : { *(.gcc_except_table) } :main

    . = ALIGN(128);
    _edata = .;
    PROVIDE(edata = .);

    .bss : {
        _fbss = .;
        *(.bss .bss.* .gnu.linkonce.b* COMMON)
    } :main
    _end_bss = .;

    /* The scratchpad from 2500h on (its first KiB is the PlayStation's own,
     * 0400h-24FFh the terrain walk's lists). Zeroed variables are stored in
     * the file as well: start.S has one copy to make. crt0 clears the image
     * afterwards; nothing needs it again. */
    . = ALIGN(128);
    _hot_image = .;
    .sdata 0x70002500 : AT(_hot_image) {
        _hot_start = .;
        *(.lit4) *(.lit8)
        *(.sdata .sdata.* .gnu.linkonce.s*)
        *(.sbss .sbss.* .gnu.linkonce.sb* .scommon)
        . = ALIGN(16);
        _hot_end = .;
    } :hot
    _gp = 0x70002000;
    ASSERT(_hot_end <= 0x70004000, "scratchpad: the small data and the AC3_HOT tables do not fit")
    . = _hot_image + SIZEOF(.sdata);
    . = ALIGN(128);
    _end = .;
    PROVIDE(end = .);

    /* crt0's */
    PROVIDE(_heap_size = -1);
    PROVIDE(_stack = -1);
    PROVIDE(_stack_size = 128 * 1024);
}
