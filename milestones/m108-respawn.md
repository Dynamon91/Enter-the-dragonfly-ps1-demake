# M108 — Automatic respawn and batched native loading

Two-location development disc. Zero health reloads the current overlay at the original prototype entrance, preserving loose gems, consumed baskets and defeated Dojo enemies. Temporary state resets. Select+Start has priority and returns manually; Start alone retains old reset. Reconstructed behavior, not original PS2 death animation/lives/checkpoints. Falling death not implemented. Hub still has debug damage input; Dojo combat provisional. Invalid checkpoint or disc failure falls back to manual selector, not an infinite retry. Manual M107 dedicated memory-card functionality retained.

Exact health addresses verified in disassembly: Hub 0x8018f6b8 (init 0x8001a0fc, damage 0x80014658); Dojo 0x8017b9f0 (init 0x80013044, damage 0x80016674). Hook checks cache and initialization; healthy paths retain registers, HI/LO and displaced load. Native synchronous CD17 reads up to 16 sectors directly into uncached overlay RAM, computes CRC from written bytes using existing 2048 byte scratch. No session publication or launch on partial transfer. Hub 232 -> 18 calls, Dojo 268 -> 20, combined 500 -> 38. 92.4% fewer CD calls, not measured loading time.

Executed: 512 checkpoint/restore scenarios with actual reward tables; 3072 invalid/repeated requests; 131072 normal and 256 health/first-entry/empty-cache linked trampoline paths in limited instruction interpreter with ABI-clobbering C stubs. 494 actual payload sectors compared; 996 injected read/corruption cases; eight missing worlds blocked. M107 card regressions: 256 round trips, 128 torn writes, 78 pre-write faults, 37 ownership failures, 1024 bit flips, 2048 protocol mock paths, 278 timeouts, 141 reply corruptions. Resident EXE 30720 bytes, raw disc 5492 sectors, nine unmodified files preserved, five original sectors changed. Independent builds byte-identical. BIN SHA256 7f1caf14ab8200a2d9fb43c551a91accb7749c5dc9a4ef7409fb9de9a6e00ad2.

Build: python tools/build108.py /path/to/ETD_PSX_M29.bin new_output
Card: python tools/card107.py new_output/ETD107.mcr
Tests:
    cc -std=c99 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -Isrc -Inew_output tests/test_death108.c -o test_death108
    ./test_death108
    cc -std=c99 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -Isrc -Inew_output tests/test_transfer108.c -o test_transfer108
    ./test_transfer108 new_output/ETD_GAMEPLAY108.bin
    python tests/test_hook108.py /path/to/ETD_PSX_M29.bin new_output/ETD_GAMEPLAY108.bin

No actual emulator or hardware run; original PS2 source image and eight remaining level banks not mounted. All sixteen minigames absent. Historical full game completion estimate 50.9% unchanged. No new gameplay screenshot. Use copy of the supplied dedicated card, never personal card.
