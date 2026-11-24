/* Display output.
 *
 * PS2 (M1 path): at each guest VBlank the PS1 display area is uploaded from the
 * VRAM model to the GS as a texture and drawn as one full-screen sprite.
 * PS1 15-bit pixels are bit-identical to GS PSMCT16; 24-bit display mode (FMVs)
 * uses R,G,B byte order, the same as PSMCT24 uploads. gsKit_sync_flip waits for
 * the real VSync, which also paces the game (one guest VBlank per PS2 VBlank).
 * This software path remains as the AC3_SWRAST build; the default EE build uses
 * GS-native rendering (gs_backend.c).
 *
 * Host: no window; screenshots come from AC3_SCREEN_DUMP (gpu.c). */
#include <string.h>
#include "ac3rt.h"
#include "devices.h"
#include "gpu_internal.h"

#if defined(_EE) && !defined(AC3_SWRAST)
#include "gs_backend.h"
/* GS-native rendering: the PS1 framebuffer is displayed in place from the GS mirror. */
int  display_init(void) { return gsb_init(); }
void display_present(uint32_t disp_start, uint32_t disp_mode, int disp_off) { gsb_present(disp_start, disp_mode, disp_off); }
int  display_paces(void) { return 1; }

#elif defined(_EE)
#include <gsKit.h>
#include <dmaKit.h>
#include <kernel.h>

static GSGLOBAL *s_gs;
static GSTEXTURE s_tex;
static uint8_t   s_stage[640 * 512 * 3] __attribute__((aligned(128)));

int display_init(void)
{
    dmaKit_init(D_CTRL_RELE_OFF, D_CTRL_MFD_OFF, D_CTRL_STS_UNSPEC, D_CTRL_STD_OFF, D_CTRL_RCYC_8, 1 << DMA_CHANNEL_GIF);
    dmaKit_chan_init(DMA_CHANNEL_GIF);
    s_gs = gsKit_init_global();                  /* NTSC 640x448 interlaced, double buffered */
    s_gs->PSM = GS_PSM_CT24;
    s_gs->PSMZ = GS_PSMZ_16S;
    s_gs->ZBuffering = GS_SETTING_OFF;
    s_gs->PrimAlphaEnable = GS_SETTING_OFF;
    gsKit_init_screen(s_gs);
    gsKit_mode_switch(s_gs, GS_ONESHOT);
    memset(&s_tex, 0, sizeof s_tex);
    s_tex.Width = 640; s_tex.Height = 512; s_tex.PSM = GS_PSM_CT24;
    s_tex.Vram = gsKit_vram_alloc(s_gs, gsKit_texture_size(640, 512, GS_PSM_CT32), GSKIT_ALLOC_USERBUFFER);
    s_tex.Filter = GS_FILTER_NEAREST;
    s_tex.Mem = (u32 *)s_stage;
    rt_log("display: GS %dx%d, texture at VRAM %08x\n", s_gs->Width, s_gs->Height, (unsigned)s_tex.Vram);
    return 0;
}

void display_present(uint32_t disp_start, uint32_t disp_mode, int disp_off)
{
    static const int widths[4] = { 256, 320, 512, 640 };
    int w = (disp_mode & 0x40) ? 368 : widths[disp_mode & 3];
    int h = (disp_mode & 0x24) == 0x24 ? 480 : 240;
    int x0 = (int)(disp_start & 0x3FF), y0 = (int)((disp_start >> 10) & 0x1FF);
    int depth24 = (disp_mode & 0x10) != 0;

    uint32_t t0 = prof_now();
    gsKit_clear(s_gs, GS_SETREG_RGBAQ(0, 0, 0, 0x80, 0));
    if (!disp_off) {
        if (depth24) {
            uint8_t *d = s_stage;
            for (int y = 0; y < h; y++) {
                const uint8_t *row = (const uint8_t *)&g_vram[((y0 + y) & 511) * 1024];
                int start = x0 * 2;
                for (int b = 0; b < w * 3; b++) *d++ = row[(start + b) & 2047];
            }
            s_tex.PSM = GS_PSM_CT24;
        } else {
            uint16_t *d = (uint16_t *)s_stage;
            for (int y = 0; y < h; y++)
                for (int x = 0; x < w; x++)
                    *d++ = g_vram[((y0 + y) & 511) * 1024 + ((x0 + x) & 1023)];
            s_tex.PSM = GS_PSM_CT16;
        }
        s_tex.Width = (u32)w; s_tex.Height = (u32)h;
        gsKit_texture_upload(s_gs, &s_tex);
        gsKit_prim_sprite_texture(s_gs, &s_tex, 0.0f, 0.0f, 0.0f, 0.0f,
                                  (float)s_gs->Width, (float)s_gs->Height, (float)w, (float)h,
                                  1, GS_SETREG_RGBAQ(0x80, 0x80, 0x80, 0x80, 0));
    }
    gsKit_queue_exec(s_gs);
    prof_add(PROF_PRESENT, t0);
    uint32_t t1 = prof_now();
    gsKit_sync_flip(s_gs);
    prof_add(PROF_VSYNC_WAIT, t1);
}

int display_paces(void) { return 1; }

#else

int  display_init(void) { return 0; }
void display_present(uint32_t disp_start, uint32_t disp_mode, int disp_off) { (void)disp_start; (void)disp_mode; (void)disp_off; }
int  display_paces(void) { return 0; }

#endif
