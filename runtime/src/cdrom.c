/* CD-ROM controller (1F801800-1F801803), modelled at register level for libcd.
 *
 * Sectors come from a raw MODE2/2352 image in the game folder (DISC1.BIN). A
 * synthesized virtual ISO for the merged disc replaces this in M4.
 *
 * Responses: INT3 = first response (acknowledge), INT2 = second response
 * (complete), INT1 = data sector ready, INT5 = error. One interrupt is visible
 * at a time; the next is delivered after the game acknowledges the current one.
 */
#include <string.h>
#include "ac3rt.h"
#include "devices.h"

#define SECTOR_RAW 2352
#define MAX_EVENTS 8

enum { ST_ERROR = 0x01, ST_MOTOR = 0x02, ST_SEEK_ERR = 0x04, ST_ID_ERR = 0x08,
       ST_SHELL = 0x10, ST_READ = 0x20, ST_SEEK = 0x40, ST_PLAY = 0x80 };

typedef struct { uint64_t due; uint8_t irq; uint8_t len; uint8_t resp[12]; uint8_t sector; } Event;

static FILE    *s_img;
static uint32_t s_img_sectors;
static uint8_t  s_index, s_ie = 0x1F, s_if, s_stat = ST_MOTOR, s_mode;   /* IE: the BIOS CD init leaves 0x1F */
static uint8_t  s_param[16], s_nparam;
static uint8_t  s_resp[16], s_resp_len, s_resp_pos;
static Event    s_ev[MAX_EVENTS];
static int      s_nev;
static uint32_t s_setloc = 0, s_pos = 0;
static int      s_setloc_pending, s_reading;
static uint64_t s_next_sector;
static uint8_t  s_sector[SECTOR_RAW], s_last_header[8];
static uint8_t  s_data[SECTOR_RAW], s_pending[SECTOR_RAW];
static uint32_t s_data_len, s_data_pos, s_pending_len;
static int      s_data_ready;

#ifndef _EE
#include <stdlib.h>
static int cd_log(void) { static int v = -1; if (v < 0) { const char *e = getenv("AC3_CD_LOG"); v = e && *e == '1'; } return v; }
#define CDLOG(...) do { if (cd_log()) rt_log(__VA_ARGS__); } while (0)
#else
#define CDLOG(...) do { } while (0)
#endif

static uint8_t bcd2bin(uint8_t b) { return (uint8_t)((b >> 4) * 10 + (b & 15)); }
static uint8_t bin2bcd(uint32_t v) { return (uint8_t)(((v / 10) << 4) | (v % 10)); }

int cdrom_open(const char *name)
{
    s_img = storage_open(name);
    if (!s_img) { rt_log("cdrom: no disc image %s (CD reads will fail)\n", name); s_stat |= ST_SHELL; return -1; }
    fseek(s_img, 0, SEEK_END);
    s_img_sectors = (uint32_t)(ftell(s_img) / SECTOR_RAW);
    rt_log("cdrom: %s, %" PRIu32 " sectors\n", name, s_img_sectors);
    return 0;
}

static void push_event(uint64_t delay_us, uint8_t irq, const uint8_t *resp, uint8_t len, int sector)
{
    if (s_nev >= MAX_EVENTS) { rt_log("cdrom: event queue full\n"); return; }
    uint64_t base = s_nev ? s_ev[s_nev - 1].due : rt_time_us();
    Event *e = &s_ev[s_nev++];
    e->due = base + delay_us;
    e->irq = irq; e->len = len; e->sector = (uint8_t)sector;
    memcpy(e->resp, resp, len);
}

static void ack_stat(uint64_t delay_us, uint8_t irq) { push_event(delay_us, irq, &s_stat, 1, 0); }

static int read_sector(uint32_t lba)
{
    if (!s_img || lba >= s_img_sectors) return -1;
    fseek(s_img, (long)lba * SECTOR_RAW, SEEK_SET);
    return fread(s_sector, 1, SECTOR_RAW, s_img) == SECTOR_RAW ? 0 : -1;
}

static uint32_t sector_period_us(void) { return (s_mode & 0x80) ? 6667u : 13333u; }

static void command(uint8_t cmd)
{
    uint8_t r[8];
    CDLOG("cd: cmd %02X params %u [%02X %02X %02X]\n", cmd, s_nparam, s_param[0], s_param[1], s_param[2]);
    switch (cmd) {
    case 0x01: ack_stat(1000, 3); s_stat &= ~ST_SHELL; break;                  /* Getstat */
    case 0x02:                                                                   /* Setloc */
        s_setloc = (uint32_t)(bcd2bin(s_param[0]) * 60 * 75 + bcd2bin(s_param[1]) * 75 + bcd2bin(s_param[2])) - 150;
        s_setloc_pending = 1;
        ack_stat(1000, 3);
        break;
    case 0x06: case 0x1B:                                                        /* ReadN / ReadS */
        if (s_setloc_pending) { s_pos = s_setloc; s_setloc_pending = 0; }
        s_stat = (uint8_t)((s_stat | ST_MOTOR | ST_READ) & ~ST_PLAY);
        ack_stat(1000, 3);
        s_reading = 1;
        s_next_sector = rt_time_us() + 20000 + sector_period_us();               /* seek + first sector */
        break;
    case 0x08:                                                                   /* Stop */
        s_reading = 0; ack_stat(1000, 3);
        s_stat &= ~(ST_READ | ST_PLAY | ST_SEEK | ST_MOTOR); ack_stat(100000, 2);
        break;
    case 0x09:                                                                   /* Pause */
        ack_stat(1000, 3);
        s_reading = 0; s_stat &= ~(ST_READ | ST_PLAY | ST_SEEK);
        ack_stat(s_mode & 0x80 ? 35000 : 70000, 2);
        break;
    case 0x0A:                                                                   /* Init */
        s_reading = 0; s_mode = 0x20; s_stat = ST_MOTOR;
        ack_stat(1000, 3); ack_stat(20000, 2);
        break;
    case 0x0B: case 0x0C: ack_stat(1000, 3); break;                             /* Mute / Demute */
    case 0x0D: ack_stat(1000, 3); break;                                         /* Setfilter */
    case 0x0E: s_mode = s_param[0]; ack_stat(1000, 3); break;                    /* Setmode */
    case 0x0F: r[0] = s_stat; r[1] = s_mode; r[2] = 0; r[3] = s_param[0]; r[4] = s_param[1];   /* Getparam */
        push_event(1000, 3, r, 5, 0); break;
    case 0x10: push_event(1000, 3, s_last_header, 8, 0); break;                  /* GetlocL */
    case 0x11: {                                                                 /* GetlocP */
        uint32_t a = s_pos + 150, rel = s_pos;
        r[0] = 1; r[1] = 1;
        r[2] = bin2bcd(rel / 4500); r[3] = bin2bcd((rel / 75) % 60); r[4] = bin2bcd(rel % 75);
        r[5] = bin2bcd(a / 4500); r[6] = bin2bcd((a / 75) % 60); r[7] = bin2bcd(a % 75);
        push_event(1000, 3, r, 8, 0); break;
    }
    case 0x13: r[0] = s_stat; r[1] = 1; r[2] = 1; push_event(1000, 3, r, 3, 0); break;   /* GetTN */
    case 0x14: {                                                                 /* GetTD */
        uint32_t a = bcd2bin(s_param[0]) == 0 ? s_img_sectors + 150 : 150;
        r[0] = s_stat; r[1] = bin2bcd(a / 4500); r[2] = bin2bcd((a / 75) % 60);
        push_event(1000, 3, r, 3, 0); break;
    }
    case 0x15: case 0x16:                                                        /* SeekL / SeekP */
        s_pos = s_setloc; s_setloc_pending = 0; s_reading = 0;
        s_stat = (uint8_t)((s_stat | ST_MOTOR) & ~(ST_READ | ST_PLAY));
        ack_stat(1000, 3); ack_stat(20000, 2);
        break;
    case 0x19:                                                                   /* Test */
        if (s_param[0] == 0x20) { r[0] = 0x94; r[1] = 0x09; r[2] = 0x19; r[3] = 0xC0; push_event(1000, 3, r, 4, 0); }
        else { rt_log("cdrom: Test %02X\n", s_param[0]); ack_stat(1000, 3); }
        break;
    case 0x1A:                                                                   /* GetID */
        ack_stat(1000, 3);
        { const uint8_t id[8] = { ST_MOTOR, 0x00, 0x20, 0x00, 'S', 'C', 'E', 'I' }; push_event(20000, 2, id, 8, 0); }
        break;
    case 0x1E: ack_stat(1000, 3); ack_stat(100000, 2); break;                   /* ReadTOC */
    default:
        rt_log("cdrom: command %02X not handled (%u params)\n", cmd, s_nparam);
        r[0] = s_stat | ST_ERROR; r[1] = 0x40;
        push_event(1000, 5, r, 2, 0);
    }
    s_nparam = 0;
}

/* Load the next sector; returns 1 if it should be reported with INT1. */
static int next_sector(void)
{
    if (read_sector(s_pos) != 0) { s_reading = 0; return 0; }
    memcpy(s_last_header, s_sector + 12, 8);
    s_pos++;
    uint8_t submode = s_sector[18];
    if ((s_mode & 0x40) && (submode & 0x04))      /* XA-ADPCM audio sector: goes to the SPU (M2) */
        return 0;
    if (s_mode & 0x20) { memcpy(s_pending, s_sector + 12, 2340); s_pending_len = 2340; }
    else { memcpy(s_pending, s_sector + 24, 2048); s_pending_len = 2048; }
    return 1;
}

void cdrom_tick(uint64_t now)
{
    if (s_reading && now >= s_next_sector) {
        s_next_sector += sector_period_us();
        if (now > s_next_sector + 10 * sector_period_us()) s_next_sector = now + sector_period_us();
        if (next_sector()) {
            uint8_t st = s_stat;
            if (s_nev < MAX_EVENTS) { Event *e = &s_ev[s_nev++]; e->due = now; e->irq = 1; e->len = 1; e->resp[0] = st; e->sector = 1; }
        }
    }
    if (s_if || !s_nev || now < s_ev[0].due) return;
    Event e = s_ev[0];
    memmove(&s_ev[0], &s_ev[1], (size_t)(s_nev - 1) * sizeof(Event));
    s_nev--;
    memcpy(s_resp, e.resp, e.len);
    s_resp_len = e.len; s_resp_pos = 0;
    s_if = e.irq;
    if (e.sector) {                    /* sector buffer now holds this sector; BFRD loads the FIFO */
        memcpy(s_data, s_pending, s_pending_len);
        s_data_len = s_pending_len; s_data_pos = 0; s_data_ready = 0;
    }
    CDLOG("cd: INT%u resp %02X len %u (ie %02X)\n", s_if, s_resp[0], s_resp_len, s_ie);
    if (s_if & s_ie & 0x1F) irq_raise(RT_IRQ_CDROM);
}

uint8_t cdrom_read(uint32_t port)
{
    switch (port) {
    case 0:
        return (uint8_t)(s_index | 0x08 | 0x10 |                      /* param FIFO empty, not full */
                         (s_resp_pos < s_resp_len ? 0x20 : 0) |
                         (s_data_ready && s_data_pos < s_data_len ? 0x40 : 0));
    case 1: return s_resp_pos < s_resp_len ? s_resp[s_resp_pos++] : 0;
    case 2: return s_data_ready && s_data_pos < s_data_len ? s_data[s_data_pos++] : 0;
    case 3: return (s_index & 1) ? (uint8_t)(0xE0 | s_if) : (uint8_t)(0xE0 | s_ie);
    }
    return 0;
}

void cdrom_write(uint32_t port, uint8_t v)
{
    if (port) CDLOG("cd: W %u.%u = %02X\n", port, s_index, v);
    if (port == 0) { s_index = v & 3; return; }
    switch (port * 4 + s_index) {
    case 1 * 4 + 0: command(v); break;
    case 2 * 4 + 0: if (s_nparam < 16) s_param[s_nparam++] = v; break;
    case 2 * 4 + 1: s_ie = v & 0x1F; break;
    case 3 * 4 + 0:                                                   /* request register */
        if (v & 0x80) { if (!s_data_ready) { s_data_ready = 1; s_data_pos = 0; } }
        else s_data_ready = 0;
        break;
    case 3 * 4 + 1:                                                   /* interrupt flag: acknowledge */
        s_if &= (uint8_t)~(v & 0x1F);
        if (v & 0x40) s_nparam = 0;
        if (!s_if) s_resp_len = s_resp_pos = 0;
        break;
    default: break;                                                   /* audio volume registers */
    }
}

uint32_t cdrom_dma_read_word(void)
{
    uint32_t w = 0;
    for (int i = 0; i < 4; i++)
        w |= (uint32_t)(s_data_pos < s_data_len ? s_data[s_data_pos++] : 0) << (8 * i);
    return w;
}
