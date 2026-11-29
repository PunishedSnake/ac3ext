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
}

static int load(const char *name, unsigned char *buf, unsigned int size)
{
    int ret = 0;
    int id = SifExecModuleBuffer(buf, size, 0, NULL, &ret);
    if (id < 0 || ret == 1) {                 /* ret 1 = NO_RESIDENT_END: the module refused to stay */
        rt_log("iop: %s failed (id %d, ret %d)\n", name, id, ret);
        return -1;
    }
    return 0;
}

int iop_load_usb(void)
{
    static int done;
    if (done) return done > 0 ? 0 : -1;
    done = -1;
    if (load("iomanX", irx_iomanX, irx_iomanX_size) || load("fileXio", irx_fileXio, irx_fileXio_size)) return -1;
    if (fileXioInit() < 0) { rt_log("iop: fileXioInit failed\n"); return -1; }
    if (load("bdm", irx_bdm, irx_bdm_size) || load("bdmfs_fatfs", irx_bdmfs_fatfs, irx_bdmfs_fatfs_size) ||
        load("usbd", irx_usbd, irx_usbd_size) || load("usbmass_bd", irx_usbmass_bd, irx_usbmass_bd_size)) return -1;
    rt_log("iop: USB mass storage stack loaded\n");
    done = 1;
    return 0;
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
void iop_delay_ms(unsigned ms) { (void)ms; }
#endif
