<h1 align="center">sdloric</h1>

<p align="center">
  <b>An Oric Atmos in an SDL 3 window on Linux or macOS.</b><br>
  6502A at 1 MHz, the ULA's serial attributes, a 6522 VIA, the AY-3-8912, BASIC 1.1 (and the
  Oric-1's 1.0), TAP tapes and the Oric Microdisc's disks.
</p>

<p align="center">
  <img alt="Raspberry Pi 5" src="https://img.shields.io/badge/Raspberry%20Pi-5-c51a4a">
  <img alt="Linux arm64 and amd64" src="https://img.shields.io/badge/Linux-arm64%20%7C%20amd64-333">
  <img alt="macOS arm64" src="https://img.shields.io/badge/macOS-arm64-333">
  <img alt="SDL 3" src="https://img.shields.io/badge/SDL-3-1d4ed8">
  <img alt="6502" src="https://img.shields.io/badge/CPU-6502A-555">
  <img alt="MIT licence" src="https://img.shields.io/badge/licence-MIT-green">
</p>

<p align="center">
  <b>Work in progress:</b> not everything has been tested, and games and demos may or may not
  work satisfactorily.
</p>

<p align="center">
  <img alt="Zorgon's Revenge, loaded from its TAP tape: its title in HIRES, green and yellow letters, the hero and the princess" src="docs/images/zorgons-revenge.png" width="49%">
  <img alt="Harrier in play: a ship on a blue sea under a cyan sky, the score, rockets, bombs and fuel in text rows" src="docs/images/harrier.png" width="49%">
  <br>
  <img alt="Sedoric 3 on the Microdisc: HELLO.COM in the directory, LOAD, LIST and RUN: HELLO FROM SEDORIC" src="docs/images/sedoric.png" width="49%">
  <img alt="The setup screen in the window: Model Atmos or Oric-1, Tape Fast or Real time, Microdisc Off or On, the sound, Media and Start" src="docs/images/setup.png" width="49%">
  <br>
  <sub>Zorgon's Revenge and Harrier from tape; a program saved on a Sedoric disk and run from it
  after a restart; the setup screen.</sub>
</p>

sdloric runs [esp32oric](https://github.com/rlucencic/esp32oric)'s Oric Atmos on 64-bit Linux (arm64 and amd64) and Apple Silicon macOS. SDL 3 provides the window, sound and input. The machine is the
same code as on the ESP32 boards: esp32oric's platform-independent core and
[esp32emu](https://github.com/rlucencic/esp32emu)'s 6502 core, on
[sdlemu](https://github.com/rlucencic/sdlemu), the family's desktop runtime: a setup
screen in the window, sound, the host's keyboard, a web page on your network and a
console.

It belongs to the SDL desktop family of the ESP32 emulators:
[sdlzx](https://github.com/rlucencic/sdlzx) (ZX Spectrum),
[sdlcpc](https://github.com/rlucencic/sdlcpc) (Amstrad CPC),
[sdlcbm](https://github.com/rlucencic/sdlcbm) (Commodore 64 and 128),
[sdlcoco](https://github.com/rlucencic/sdlcoco) (Tandy Color Computer 2 and 3),
[sdlgs](https://github.com/rlucencic/sdlgs) (Apple IIGS),
[sdlmsx](https://github.com/rlucencic/sdlmsx) (MSX1 and MSX2),
[sdlxl](https://github.com/rlucencic/sdlxl) (Atari 800XL and 130XE),
[sdlste](https://github.com/rlucencic/sdlste) (Atari STE),
[sdlpc](https://github.com/rlucencic/sdlpc) (IBM PC/XT and PC/AT),
[sdlmac](https://github.com/rlucencic/sdlmac) (Macintosh Plus, SE, Classic),
[sdlmac2](https://github.com/rlucencic/sdlmac2) (Macintosh LC and II),
[sdlmac3](https://github.com/rlucencic/sdlmac3) (Macintosh LC II and LC III),
[sdlarc](https://github.com/rlucencic/sdlarc) (Acorn Archimedes),
[sdlami](https://github.com/rlucencic/sdlami) (Amiga 500, 2000, 600, 1200),
[sdlql](https://github.com/rlucencic/sdlql) (Sinclair QL),
[sdlelectron](https://github.com/rlucencic/sdlelectron) (Acorn Electron),
[sdlcoupe](https://github.com/rlucencic/sdlcoupe) (SAM Coupé),
[sdlpcw](https://github.com/rlucencic/sdlpcw) (Amstrad PCW).

## Features

**The machine**
- The 6502A at 1 MHz (the ULA's fetches fall between the CPU's: no contention), 64 KB of RAM
  (48 KB seen, 16 KB under the ROM). Full speed on the Pi 5 with about 1% of one core
- The Oric Atmos with BASIC 1.1, or the Oric-1 with BASIC 1.0
- The ULA: 40 × 28 text and 240 × 200 HIRES with three text rows below, eight colours, serial
  attributes (ink, paper, double height, flashing, the alternate character set), 50 or 60 Hz
  frames
- The 6522 VIA (its timers and interrupts, the keyboard, the tape) and the AY-3-8912: three
  channels, noise and envelopes (BASIC's `PING`, `ZAP` and `EXPLODE`, the keys' clicks)
- The button underneath (NMI: BASIC's warm start)

**Tapes and disks**
- **Cassettes** from TAP files: `CLOAD` and `CSAVE` at once (BASIC's tape routines trapped), or
  in **real time** at 2400 or 300 baud through the VIA, for loaders of their own; `CSAVE` adds
  its files to the end of the tape in the drive (a blank tape is an empty `.tap`)
- **The Oric Microdisc**: its EPROM, a WD1793 and drives A: and B: with writable MFM_DISK
  (`.dsk`) images. Boots Sedoric and Oric DOS from their system disks; new blank disks (42 or
  80 tracks a side) from the setup screen or the web page, for Sedoric's `INIT`
- A disk while the Microdisc is off offers to switch it on

**Around it**
- **A window** of its own on the Pi's desktop (X11 or Wayland), resizable, full screen
  with Ctrl+Alt+F; the picture in a TV's shape (240 × 224 at 4:3), sharp pixels
- **Setup screen** in the window, first thing at start and any time with Ctrl+Alt+M:
  the model, the tape's speed, the Microdisc, the sound's volume, the tape and the disks
  (insert, eject, new blank ones), Start / Back / Restart, Reset
- **The computer's keyboard**: keys by position, as the boards' Bluetooth keyboards
- **Web page** at `http://<the Pi>:8080/`: drop images (or ZIP files) onto it, insert them,
  make blank ones, and watch the machine and its drives live
- **Sound** through SDL (PipeWire, PulseAudio or ALSA), the machine paced by the clock
- **Console** on the terminal and on `127.0.0.1:6400`: keys, typing, media, screenshots

## Getting started

### 1. What you need

- 64-bit Linux (including Raspberry Pi 5), Apple Silicon macOS, or Windows x64 or ARM64
  (Visual Studio's C compiler) with SDL 3.4 or newer. See
  [desktop build dependencies](https://github.com/rlucencic/sdlemu#building).
- [esp32emu](https://github.com/rlucencic/esp32emu), [sdlemu](https://github.com/rlucencic/sdlemu)
  and [esp32oric](https://github.com/rlucencic/esp32oric), cloned next to this project
- The ROMs (below)

### 2. Build

```sh
git clone https://github.com/rlucencic/esp32emu.git
git clone https://github.com/rlucencic/sdlemu.git
git clone https://github.com/rlucencic/esp32oric.git
git clone https://github.com/rlucencic/sdloric.git && cd sdloric
cmake -S . -B build -G Ninja && cmake --build build
```

### 3. ROMs

In the data folder's `oric/roms/` (`~/sdlemu/oric/roms`), named as in esp32oric's
[roms/README.md](https://github.com/rlucencic/esp32oric/blob/main/roms/README.md), which says
where to get them: `basic11b.rom` (the Atmos's BASIC 1.1), `basic10.rom` (the Oric-1's BASIC
1.0) and `microdis.rom` (the Microdisc's EPROM). Not part of this repository.

### 4. First start

1. `build/sdloric`: the setup screen opens in a window.
2. Choose the model and click **Start**: BASIC's `Ready`.
3. Put tapes and disks into `~/sdlemu/oric/`, drop them on the window or the web page, and
   insert them on the setup screen's **Media** page. A tape: `CLOAD""`. A disk: the Microdisc
   **On**, a system disk (Sedoric, Oric DOS) in A:, **Restart**: it boots.

## Using it

| To | Do |
|---|---|
| Get back to the setup screen | Ctrl+Alt+M (the machine waits meanwhile) |
| Full screen | Ctrl+Alt+F |
| Run as fast as it goes (warp) | Ctrl+Alt+W, again for real speed: a real-time tape or a disk's format in seconds |
| Take a screenshot | Ctrl+Alt+S (into `~/sdlemu/screenshots`), or the console's `s` |
| Insert a tape or disk | The setup screen's **Media** page, drop it on the window or the web page, or name it on the command line: `build/sdloric game.tap` |
| Start straight into the machine | `build/sdloric -S`, with the setup screen's rows as `--choice`: `build/sdloric -S --choice Microdisc=On` |

Media live in `~/sdlemu/oric/`, settings in `~/.config/sdlemu/settings.ini`; the inserted
media are remembered across starts. `build/sdloric --help` lists the options.

Keyboard, by position (the Atmos's layout is a US one's): Tab and Esc are ESC, Ctrl is CTRL,
Alt is FUNCT, Backspace and Delete are DEL, the cursor keys are the Oric's; Caps Lock switches
BASIC's CAPS (CTRL-T); F12 or Pause is the button underneath. A gamepad gives keys: the d-pad or
the left stick the cursor keys, A and X SPACE, B, Y and Start RETURN, Back ESC.

## How it works

```mermaid
flowchart LR
  subgraph emu [Emulation thread]
    EMU["Emulation<br>6502A · ULA · VIA · AY-3-8912<br>cassette · Microdisc"]
  end
  subgraph main [Main thread]
    WIN["Window · setup screen<br>SDL 3"]
  end
  subgraph others [Other threads]
    WEB[Web page :8080]
    CON[Console :6400]
  end
  EMU -- picture --> WIN
  EMU -- sound --> SND[SDL audio]
  WIN -- keys --> EMU
  DATA[("~/sdlemu<br>oric · oric/roms")]
  EMU <--> DATA
  WEB <--> DATA
```

- **[esp32oric](https://github.com/rlucencic/esp32oric)'s `components/oric`**: the Oric,
  platform independent: the same code runs on the ESP32 boards.
- **`src/`**: the glue, esp32oric's `main/` ported: memory, ROMs, settings, keyboard map,
  media and status.
- **[sdlemu](https://github.com/rlucencic/sdlemu)**: the window, the setup screen, sound,
  input, the web page, the console, the data folder and the settings.
- **[esp32emu](https://github.com/rlucencic/esp32emu)**: the 6502 core.

## Development

```sh
../sdlemu/tools/pi.sh sdloric build       # from another computer: sync to the Pi, build there
../sdlemu/tools/pi.sh sdloric run         # its window on this computer (ssh -C -Y)
../sdlemu/tools/pi.sh sdloric headless    # no window: drive it through the console
../sdlemu/tools/console.sh i 'T PRINT 2+2\n' 's /tmp/shot.png'
```

`CLAUDE.md` has the details: the layout, how it was ported, the checks; esp32oric's own
`CLAUDE.md` has the machine's.

## Limitations

- Checked on the Pi through its console and screenshots: both BASICs, tape games, saving and
  loading on a tape and on Sedoric disks across restarts, a blank disk formatted and booted,
  Oric DOS booting, the sound's output recorded. Not yet by hand in the window, with the sound
  heard, or with much software.
- Over X forwarding (`ssh -Y`) every changed picture crosses the network.

## Credits

- The 6502 core is esp32emu's own
- The ROMs: Tangerine's and Oric International's BASIC 1.0 and 1.1, and the Microdisc's EPROM.
  None of them are part of this repository
- The Oric's hardware as its manuals (the Atmos's, the Oric Advanced User Guide, the service
  manual, the Microdisc's) and the WD1793's and AY-3-8912's data sheets describe it, with the
  community's notes: esp32oric's `docs/oric-hardware.md` has the sources
- [SDL](https://libsdl.org) 3 for the window, the sound and the input

## Licence

[MIT](LICENSE). The ROMs are not covered by it.
