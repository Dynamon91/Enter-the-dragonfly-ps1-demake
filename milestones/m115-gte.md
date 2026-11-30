# M115 — Scalar GTE projection and independent emulator checks

M114 established corrected CPU projection; M115 uses direct scalar MIPS o32 ABI gte_screen115 with explicit coprocessor transfer delays, avoiding the legacy output-buffer path. Integer projection fallback outside signed-16-bit coordinate bounds. Exact underlying cause of the old corruption not conclusively isolated. No asset, camera, collision, reward table or streaming radius changes.

Mednafen 1.32.1 developer EXE launch with attached CUE (M113 runtime shims and user BIOS, sound disabled): both Hub and Dojo entered, rendered continuous textured terrain, responded to movement and returned via Select+Start. Native diagnostic 16,335 projections over 15 depths, maximum one pixel per axis difference versus integer perspective, zero errors over two pixels. Actual emulator captures in user package. No measured FPS or real hardware claim. Limited terrain residency and visual artifacts still present.

6034 raw sectors verified; 9 unchanged original files; only LBAs 16,20,21 changed. Hub EXE 518144 bytes, margin 26896; Dojo EXE 591872 bytes, margin 51648. 540 payload sectors checked and 1088 injected transfer faults rejected. Host: 2604 vertical cases; 256 card roundtrips, 128 interrupted writes, 78 pre-write faults, 37 ownership faults, 1024 corrupt bits rejected. BIN SHA256 989474cb5af84470c75b08fe1e7978accb7302266a71238af4a3b273ee330bf7. No independent emulator tests of nonempty card persistence, death, audio or normal BIOS-only boot. Two of ten environments in current build; sixteen minigames absent. Historical 50.9% overall estimate unchanged.

Build: python tools/build115.py /path/to/recovered/M29 rig/rig11_data.h output
Probe: python tools/build_probe115.py /path/to/recovered/M29 output/probe115.exe
Run: mednafen -psx.region_autodetect 0 -psx.region_default jp -psx.dbg_exe_cdpath ETD_GAMEPLAY115.cue ETDLOAD.EXE

No original game assets, BIOS or emulator committed. User source ZIP includes rig and emulator evidence.
