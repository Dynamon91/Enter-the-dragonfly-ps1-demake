# M116 — Adaptive terrain residency and conservative culling

Native MIPS-I rebuild of Dragon Realms and Dragonfly Dojo from recovered M29 source, retaining scalar GTE projection. Choose the largest complete anchor neighborhood up to 2560 units that fits the existing per-arena byte and slot budgets. Preserve old near-block coverage. Remove the player-relative terrain cutoff and reject off-camera blocks and triangles before projection. Broad-phase XZ rejection before exact existing floor test. No changes to camera pose/FOV, source geometry, textures, collision, or rewards.

29,337 anchor selections checked independently; 18,294 expanded. All 620 actual bank center loads successful, 19,840 floor queries match original on identical resident sets. Expanded coverage may expose more distant collision. Hub 542720/548864 bytes, Dojo 471040/471040. Existing 16/28 slot caps. 542 executable payload sectors verified, 1092 injected faults rejected, 2604 vertical cases, 256 card round trips, 128 torn writes, 78 read failures, 37 ownership failures, 1024 corrupt bits. 6036 raw sectors verified. Nine original files preserved at original LBAs; only metadata sectors 16,20,21 changed. BIN SHA256 4c1407047aeff1a8bd2c58ed50e7b25babf8e7a00156478dfbb12af08f50cd0a.

Mednafen 1.32.1 developer EXE launch with attached CD; same user BIOS and local shims, sound disabled. Both levels enter, respond to movement, return to selector. Actual spawn captures show Hub 5 -> 9 sectors and Dojo 12 -> 17 sectors, zero packet drops and missing textures at spawn. Increased initial CD reads; larger visible scenes may have higher GPU cost. No measured FPS claim. Remaining graphics artifacts, full-world draw distance, normal BIOS boot, sound, nonempty card persistence, eight remaining worlds and sixteen minigames still pending. Historical full game estimate unchanged at 50.9%.

Build: python tools/build116.py /path/to/recovered/M29 rig/rig11_data.h output
Host tests: python tests/test_visibility116.py /path/to/recovered/M29
Run: mednafen -psx.region_autodetect 0 -psx.region_default jp -psx.dbg_exe_cdpath ETD_GAMEPLAY116.cue ETDLOAD.EXE

Source package includes actual emulator screenshots and logs. No PS2 asset banks, BIOS or emulator committed.
