#pragma once

#include <stdbool.h>
#include <stdint.h>

/*
 * The Oric's ROMs: files in the machine's roms/ folder (emu_rom_read(),
 * ~/sdlemu/oric/roms), named as in esp32oric's roms/.
 */
typedef enum { ROM_BASIC11, ROM_BASIC10, ROM_MICRODISC, ROM_COUNT } rom_id_t;

const char *rom_store_name(rom_id_t id);    /* "basic11b.rom" */
uint32_t rom_store_size(rom_id_t id);       /* 16 KB, the Microdisc's 8 */

/* The ROM into buf (rom_store_size() bytes); false if there's none */
bool rom_store_load(rom_id_t id, uint8_t *buf);
