# M109 — Original source recovery and source-built falling/death animations

Recovered all eight original Library archive parts. Exact filenames and part/ISO/M29 SHA-256 checksums are in recovery109.json. Reassembled 1,423,341,568-byte PS2 Definitive Edition 1.2.1 ISO; all 103 source file hashes match the M101 audit. Source is the user-provided modified disc, not an authenticated retail image. Full M29 native source archive also recovered. Later Crop Circle archive entries exist in Library but their raw-byte materialization was denied; no new level beyond the two current prototypes is claimed. All 26 PS2 environment containers are accessible again, not fully playable.

Both actual M24/M29 overlays rebuilt from source, not patched legacy executables. Source-level resident ABI uses validated Live106 view and fixed jump vectors for resume, checkpoint and respawn. Reward tables matched prior binary exactly; existing dedicated-card format retained. Void handling checks destination cache, uses swept vertical floor query, lands on lower surfaces or starts defeat at 1400-unit fall. 200-unit long-fall threshold, 96 velocity cap, and 8 glide cap reconstructed, not original PS2 scripts. Native source-derived 43-joint long-fall (1187), long-fall-land (768), defeated (900) clips baked at 15 Hz; two 30 Hz ticks per sampled frame, original 245 poses unchanged. 291 total poses. XYZ Euler order and linear interpolation provisional, no facial morph. Collision candidates are not fully verified original BSP. No original water/lava death scripts, lives/checkpoints, death sound or cinematic work. Hub debug damage input removed.

Executed: 2604 synthetic vertical cases; 48 actual collision-edge host component cases (11 lower landings and 37 void outcomes), 291 C decoder matrices and 780 playback timing paths; 512 checkpoint/restore scenarios and 3072 rejected requests. 544 actual executable payload sectors compared, 1096 injected read/CRC faults rejected; 550 -> 41 CD calls versus single sectors. Card tests 256 round trips, 128 torn writes, 78 read faults, 37 ownership failures, 1024 bit flips, 2048 protocol paths and 278 timeouts. 6038 raw sectors verified; nine original files unchanged at original LBAs; only metadata sectors 16,20,21 changed. Independent complete rebuild byte-identical. Hub RAM margin 23968, Dojo 48960 bytes. BIN SHA256 f00baca9d37ce1047a8c2c8d66a16c2e2b7ed81fe3935ed2da22e9ee2cefe271. No PS1 emulator installed and network DNS blocked. No emulator/hardware execution, actual frame timing, wall accuracy, audio or card serial timing verification. Full game historical estimate 50.9% unchanged.

Reproduce:
    python tools/recover_source109.py /path/to/parts /path/to/output
    # extract exact M29 source archive; regenerate animation data using recovered tools/animation09.py to M29/build_m09/animation.
    # Copy M29/build_m29/play/scene.h into a fresh rig folder.
    ETD_M29_ROOT=/path/to/M29 PYTHONPATH=/path/to/M29/tools python tools/rig109.py source.iso rig
    python /path/to/M29/tools/pack_rig11.py rig
    python tools/build109.py /path/to/M29 rig/rig11_data.h out
    python tools/card107.py out/ETD107.mcr
    cc -std=c99 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -Isrc tests/test_fall109.c -o test_fall
    ./test_fall

Source ISO, M29 archive and generated art are not committed. Local user source package includes generated rig and full host test reports. Only a copy of the dedicated development card should be used. Run CUE in a compatible emulator with authorized boot support and verify actual movement, fall, defeat, respawn, rewards and save/load.
