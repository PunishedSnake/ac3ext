/* IOP modules embedded in the ELF (from the ps2sdk this is built with). */
#define STR(x) #x
#define XSTR(x) STR(x)
    .section .rodata
    .align 4
    .globl irx_libsd, irx_libsd_size, irx_audsrv, irx_audsrv_size
irx_libsd:
    .incbin XSTR(PS2SDK_IRX/libsd.irx)
irx_libsd_end:
    .align 4
irx_audsrv:
    .incbin XSTR(PS2SDK_IRX/audsrv.irx)
irx_audsrv_end:
    .align 4
irx_libsd_size:  .word irx_libsd_end - irx_libsd
irx_audsrv_size: .word irx_audsrv_end - irx_audsrv
