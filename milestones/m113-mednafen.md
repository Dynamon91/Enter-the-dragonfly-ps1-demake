# M113 — Independent Mednafen execution

User-provided Mednafen 1.32.1 AMD64 and SCPH5500 BIOS. Linux missing libtrio2 and libvorbisidec1: isolated libc formatting shim and fail-closed unused compressed audio decoder stub; unchanged PS1 core. Audio disabled. Developer EXE launch with CD attached using psx.dbg_exe_cdpath; normal BIOS disc boot remains pending.

Fixes: selector GPUSTAT bit 28 and CPU-to-GPU direction 2; SIO initial deselected data read primes receive latch for pad and card; complete GP0 command packets, separately counted image words, bounded FIFO poll; NTSC display range 16..256 instead of 24..264. Both native overlays source-recompiled, existing assets unchanged.

Actual independent emulator smoke tests: selector rendered and navigated; Hub and Dojo both entered, rendered, and returned via Select+Start; Hub responded to movement input. Significant graphical artifacts remain, including missing Hub ground and oversized Dojo polygons. Dedicated card copy: two saves of an empty session, same-session load, and load after emulator restart. Only frames 67/68 changed, both CRCs valid (generations 1 and 2). Nonempty progress not independently verified. No complete traversal, death, animation accuracy, performance, audio or real-hardware validation.

6034 raw sectors verified; nine unchanged gameplay/asset/variant files; original metadata sectors 16,20,21 changed. Hub EXE 518144 bytes and RAM margin 27568, Dojo EXE 591872 and margin 52448. BIN SHA256 9babe04334ba393d277d7e662d7615f0b8c8b995ad85a4169f43461359c73e2c. No new levels; eight additional environments and sixteen minigames absent from current disc.

Rebuild: python tools/build113.py /path/to/recovered/M29 rig/rig11_data.h output
Run installed Mednafen with configured user BIOS:
    mednafen -psx.region_autodetect 0 -psx.region_default jp -psx.dbg_exe_cdpath ETD_GAMEPLAY113.cue ETDLOAD.EXE
Use only copy of dedicated ETD107.mcr. Test used isolated HOME and filename format %x, never personal card. Actual screenshot captures and logs are included in the user source archive. No original game assets, emulator or BIOS committed.
