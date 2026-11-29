# sdloric: the Oric Atmos on Linux and macOS through SDL 3

esp32oric's Oric (`../esp32oric/components/oric`, platform independent)
on the sdlemu runtime (`../sdlemu`, its CLAUDE.md: the workflow, the Pi,
the lessons), the 6502 esp32emu's (`m6502`, flat: no slow pages, as
esp32oric's sdkconfig). The machine's own behaviour, lessons and tests are
esp32oric's CLAUDE.md (and `docs/oric-hardware.md`); this project is the
glue.

## Layout

| Path | What |
|---|---|
| `src/main.c` | The Oric as an `emu_machine_t`: esp32oric's `main/main.c` through `../sdlemu/tools/port_glue.py` and `port_finish.py`, then by hand: the ROM messages name `~/sdlemu/oric/roms`, the data folder's wording, `shutdown()` writes the disks' changed tracks and a CSAVE still recording (the core's tape eject; the drive stays remembered) |
| `src/keymap.c`, `src/settings.c` | esp32oric's, through `port_glue.py` (`emu/log.h`, `emu/nvs.h`: section `oric`) |
| `src/rom_store.c` | esp32oric's through `port_rom_store.py`, its load by hand: `basic11b.rom`, `basic10.rom`, `microdis.rom` in `~/sdlemu/oric/roms/` (`emu_rom_read()`), esp32oric's checks (the banner, the reset vector) |
| `CMakeLists.txt` | The core's sources globbed (`CONFIGURE_DEPENDS`); no defines: not the host build's test hooks (`M6502_HOST_HOOK`, `ORIC_HOST_HOOK`) |

Keep `src/main.c` in step with esp32oric's `main/main.c` (sdlemu's
CLAUDE.md, "Following the siblings").

## Build, run, check

```sh
../sdlemu/tools/pi.sh sdloric build
../sdlemu/tools/pi.sh sdloric headless     # or run: the window here
../sdlemu/tools/console.sh i 'T PRINT 2+2\n'
../sdlemu/tools/pi.sh sdloric shot out.png
```

Console: the runtime's (`h`) and esp32oric's: `k <n>` tap matrix key n
(row * 8 + column: 32 SPACE, 61 RETURN), `K <n> 0|1`, `T <text>` (`\n`
RETURN; leading spaces dropped), `N` the button underneath (NMI), `W`
rewind the tape. A `T` while the last one is still being typed is dropped
(the core's `oric_type()` refuses it; the console still says ok): a key
takes 5 frames, 0.1 s, so wait for a long line (a SAVE sent 3 s after a
30-character line was lost).

The web API's drives count from 1: 1 Tape, 2 A:, 3 B:. `/api/new?size=`
makes a blank: 1 a tape (an empty `.tap`), 537856 a disk of 2 x 42 tracks,
1024256 2 x 80 (unformatted MFM_DISK `.dsk`: Sedoric's `INIT`). `POST
/api/drive/2/offer` takes a disk's offer (the Microdisc on, a restart).

Checked on the Pi (2026-11-29, headless, a scratch data folder and
settings file; esp32oric c5d0d70; built with GCC 15.2, no warnings):
- BASIC 1.1 to Ready (37631 bytes free) at 50 frames a second, ~1% of a
  core, warp ~150 times real time; `PRINT 6*7` and a FOR loop; the Oric-1's
  BASIC 1.0 (47870 bytes free) the same; the machine card's rows.
- Tape: Zorgon's Revenge (one file) and Harrier (two) from the downloads
  (`~/Development/oric-dl`), `CLOAD""` at once: the title, the game in
  play; a blank tape from the web API took `CSAVE"HI"` (49 bytes in the
  file), and in a new process with Tape on Real time `CLOAD"HI"` (warp
  through it) loaded it, RUN ran it.
- Microdisc: a copy of Sedoric 3's system disk in A: booted to its menu;
  `SAVE"HELLO"` changed the image (63 bytes, tracks 20 and 83), `DIR`
  listed HELLO.COM; ejected and put back through the web API, `LOAD` and
  `RUN` ran it; in a new process (the disk remembered) the same. A blank
  disk in B:, Sedoric's `INIT B,17,42,D` (formatted under warp, a master
  disk), a program saved on it; that disk alone in A: booted Sedoric 3.0
  and ran it. Oric DOS 1.13's 80-track disk booted to its menu. A disk in
  A: with the Microdisc off: the offer in `/api/status`, taken through the
  web API: the Oric restarted with the Microdisc and booted Sedoric.
- Sound: PipeWire's dummy output recorded (`pw-record --target <sink> -P
  '{ stream.capture.sink=true }'`): the keys' clicks while typing, then
  `ZAP`, `PING` and `EXPLODE`'s noise.

Not yet: the window by hand, the keyboard by hand (the console has no HID
keys: the keymap untested), sound heard, more software.
