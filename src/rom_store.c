#include <stdio.h>
#include <string.h>
#include "emu/emu.h"
#include "rom_store.h"

static const struct {
    const char *name;
    uint32_t size;
    const char *banner;                 /* text the ROM holds */
} roms[ROM_COUNT] = {
    [ROM_BASIC11] = { "basic11b.rom", 16 * 1024, "ORIC EXTENDED BASIC V1.1" },
    [ROM_BASIC10] = { "basic10.rom", 16 * 1024, "ORIC EXTENDED BASIC V1.0" },
    [ROM_MICRODISC] = { "microdis.rom", 8 * 1024, "ORIC EXTENDED BASIC" },   /* (its copies of the banners) */
};

const char *rom_store_name(rom_id_t id)
{
    return id < ROM_COUNT ? roms[id].name : "";
}

uint32_t rom_store_size(rom_id_t id)
{
    return id < ROM_COUNT ? roms[id].size : 0;
}

/* Its banner somewhere, its reset vector (the image's last bytes but two)
 * inside it: $C000 up for BASIC, $E000 up for the Microdisc's EPROM
 */
static bool plausible(rom_id_t id, const uint8_t *p)
{
    uint32_t size = roms[id].size;
    uint16_t reset = p[size - 4] | (p[size - 3] << 8);
    if (reset < 0x10000 - size) {
        return false;
    }
    size_t n = strlen(roms[id].banner);
    for (uint32_t i = 0; i + n <= size; i++) {
        if (p[i] == 'O' && memcmp(p + i, roms[id].banner, n) == 0) {
            return true;
        }
    }
    return false;
}

bool rom_store_load(rom_id_t id, uint8_t *buf)
{
    if (id >= ROM_COUNT) {
        return false;
    }
    uint32_t size = roms[id].size;
    return emu_rom_read(roms[id].name, buf, size) == (long)size && plausible(id, buf);
}
