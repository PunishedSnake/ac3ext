/* IOP modules embedded in the ELF (from the ps2sdk this is built with). */
#define STR(x) #x
#define XSTR(x) STR(x)
#define IRX(name) \
    .section .rodata; .align 4; .globl irx_##name, irx_##name##_size; \
irx_##name: .incbin XSTR(PS2SDK_IRX/name.irx); \
irx_##name##_end: .align 4; \
irx_##name##_size: .word irx_##name##_end - irx_##name

IRX(libsd)
IRX(sdrdrv)
IRX(iomanX)
IRX(fileXio)
IRX(bdm)
IRX(bdmfs_fatfs)
IRX(usbd)
IRX(usbmass_bd)

/* our own (runtime/iop) */
    .section .rodata; .align 4; .globl irx_ac3snd, irx_ac3snd_size
irx_ac3snd: .incbin XSTR(AC3_IRX/ac3snd.irx)
irx_ac3snd_end: .align 4
irx_ac3snd_size: .word irx_ac3snd_end - irx_ac3snd
