#ifndef AC3_CAMPAIGN_ICON_H
#define AC3_CAMPAIGN_ICON_H

#include <stdint.h>
#include <string.h>

static uint32_t icon_le32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 |
           (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

static int campaign_record_valid(const uint8_t *p, unsigned size)
{
    uint32_t sum = 0x41434533;
    for (unsigned i = 4; i < size; i += 4)
        sum ^= icon_le32(p + i);
    return sum == icon_le32(p);
}

/* Packed counterpart of o2_campaign_milestones (0x800F5B04).
 * o2_pilot_snapshot_store packs two mission ranks into each byte. */
static int pilot_has_all_endings(const uint8_t *pilot)
{
    static const unsigned milestones[] = {34, 39, 18, 53, 48};
    for (unsigned i = 0; i < sizeof milestones / sizeof milestones[0]; ++i) {
        unsigned mission = milestones[i], rank = 0;
        for (unsigned difficulty = 0; difficulty < 4; ++difficulty) {
            unsigned packed = pilot[514 + difficulty * 30 + mission / 2];
            rank |= (packed >> (4 * (mission % 2))) & 15;
        }
        if (!rank) return 0;
    }
    return 1;
}

/* Header and all three pilots fit in the first 8192-byte PS1 file block,
 * even when the second file block is fragmented. Caller supplies 128 KiB. */
static int card_has_all_endings(const uint8_t *image)
{
    if (memcmp(image, "MC", 2)) return 0;
    for (unsigned block = 1; block <= 15; ++block) {
        const uint8_t *entry = image + 128 * block;
        if (icon_le32(entry) != 0x51 || memcmp(entry + 10, "BISLPSP02020AC3ES", 17))
            continue;
        const uint8_t *file = image + 8192 * block;
        const uint8_t *header = file + 640;
        if (icon_le32(header + 4) != 0x00990426 || !campaign_record_valid(header, 128))
            continue;
        for (unsigned slot = 0; slot < 3; ++slot) {
            const uint8_t *pilot = file + 768 + 1152 * slot;
            if ((header[8] & (1u << slot)) && campaign_record_valid(pilot, 1152) &&
                pilot_has_all_endings(pilot)) return 1;
        }
    }
    return 0;
}
#endif
