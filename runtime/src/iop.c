/* IOP setup (EE build).
 *
 * iop_init(): reset the IOP to a clean state (whatever loaded the ELF may have
 * left its own drivers there), then enable loading modules from EE memory.
 * iop_load_usb(): the USB mass-storage stack for real hardware, embedded in
 * the ELF from the ps2sdk this is built with:
 *     iomanX, fileXio, bdm, bdmfs_fatfs, usbd, usbmass_bd
 * After fileXioInit() the C library's file calls go through fileXio, which
 * reaches "mass:" (FAT32/exFAT USB drives).
 */
#include "ac3rt.h"

#ifdef _EE
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <iopcontrol.h>
#include <iopheap.h>
#include <sbv_patches.h>
#define NEWLIB_PORT_AWARE                     /* only fileXioInit(): file I/O stays POSIX */
#include <fileXio_rpc.h>

/* (defined in irx_blobs.S, in .rodata: the section keeps -G gp-relative
 * addressing away from these words) */
#define IRX(n) extern unsigned char irx_##n[]; extern unsigned int irx_##n##_size __attribute__((section(".rodata")));
IRX(iomanX) IRX(fileXio) IRX(bdm) IRX(bdmfs_fatfs) IRX(usbd) IRX(usbmass_bd)

void iop_delay_ms(unsigned ms);

void iop_init(void)
{
    SifInitRpc(0);
#ifndef AC3_NO_IOP_RESET
    for (unsigned retry = 0; !SifIopReset("", 0); retry++) {
        if (retry == 3000) rt_fatal("IOP: reset request timed out");
        iop_delay_ms(1);
    }
    for (unsigned retry = 0; !SifIopSync(); retry++) {
        if (retry == 3000) rt_fatal("IOP: reset acknowledgement timed out");
        iop_delay_ms(1);
    }
    SifInitRpc(0);
#endif
    SifInitIopHeap();
    SifLoadFileInit();
    sbv_patch_enable_lmb();                   /* the ROM's MODLOAD can't load modules from EE memory otherwise */
    sbv_patch_disable_prefix_check();
    /* rom0:FILEIO goes on from remove() into mkdir(): every file that is deleted would leave a folder of its name */
    if (sbv_patch_fileio()) rt_log("iop: FILEIO could not be patched\n");
}

static int load(const char *name, unsigned char *buf, unsigned int size)
{
    int ret = 0;
    int id = SifExecModuleBuffer(buf, size, 0, NULL, &ret);
    if (id < 0 || (ret & 3)) {                /* 1: it does not want to stay; 2, "removable": the ROM's loader takes that for 1 and frees its memory (ac3snd.c) */
        rt_log("iop: %s failed (id %d, ret %d)\n", name, id, ret);
        return -1;
    }
    return 0;
}

int iop_load_usb(void)
{
    /* Resume at the failed step. Already resident drivers must not be
     * loaded a second time on a retry. */
    static unsigned step;
    while (step < 7) {
        int result = -1;
        switch (step) {
        case 0: result = load("iomanX", irx_iomanX, irx_iomanX_size); break;
        case 1: result = load("fileXio", irx_fileXio, irx_fileXio_size); break;
        case 2: result = fileXioInit(); break;
        case 3: result = load("bdm", irx_bdm, irx_bdm_size); break;
        case 4: result = load("bdmfs_fatfs", irx_bdmfs_fatfs, irx_bdmfs_fatfs_size); break;
        case 5: result = load("usbd", irx_usbd, irx_usbd_size); break;
        case 6: result = load("usbmass_bd", irx_usbmass_bd, irx_usbmass_bd_size); break;
        }
        if (result < 0) { rt_log("iop: USB stage %u failed\n", step); return -1; }
        if (++step == 7) rt_log("iop: USB mass storage stack loaded\n");
    }
    return 0;
}

/* The same, while the game runs from a disc: fileXioInit() makes the C
 * library's fopen() go through fileXio from then on, and the disc is not to
 * change its way under way. So that is put back, and the drive is reached with
 * fileXio's own calls (storage.c). Fails where someone else has the USB port
 * already, as OPL does that runs the game from a USB drive. */
extern void *_libcglue_fdman_path_ops __attribute__((section(".data")));         /* (not near the small data) */
int iop_load_usb_beside(void)
{
    static int s_failed;
    if (s_failed) return -1;
    void *const ops = _libcglue_fdman_path_ops;
    const int r = iop_load_usb();
    _libcglue_fdman_path_ops = ops;
    s_failed = r < 0;
    return r;
}

/* busy wait (COP0 Count runs at 294.912 MHz) */
void iop_delay_ms(unsigned ms)
{
    uint32_t start, now;
    __asm__ volatile("mfc0 %0, $9" : "=r"(start));
    do { __asm__ volatile("mfc0 %0, $9" : "=r"(now)); } while (now - start < ms * 294912u);
}
#else
void iop_init(void) {}
int  iop_load_usb(void) { return -1; }
int  iop_load_usb_beside(void) { return -1; }
void iop_delay_ms(unsigned ms) { (void)ms; }
#endif
