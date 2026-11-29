# M107 — Experimental persistent saves

Two-location native PS1 development build. Select + Start in a level checkpoints collected rewards; in the selector L1 saves to slot 1, R1 loads. Use only a copy of the supplied dedicated ETD107.mcr card image, not a normal memory card; do not remove it during saving. No formatting, directory writes or autosave. A card interrupted on the very first write with neither record valid may need replacement. Manual card load replaces current session.

Two 128-byte journal frames (67,68) in a preallocated save file; 625 permanent flags in 79 bytes, generation, profile, presence, last world, visited bits and CRC32. Actual reward tables extracted from exact original executables. Strict directory/owner verification rejects other allocations and broken-sector maps, with pre-write recheck of both copies. Native SIO0 polled driver has bounded timeouts. Protocol test stubs simulate byte exchange, not actual hardware timing; hot-swap behavior not validated.

Tests executed: 256 journal round trips, 128 partial writes, 78 pre-write read faults, 37 ownership failures, 1024 bit flips rejected. 2048 SIO protocol paths, 278 byte timeouts, 141 checked reply corruptions. 131072 normal + 64 first-entry hook paths, 494 executable payload sectors and 20 injected loader failures. Raw disc 5491 sectors, two independent builds identical. Five original sectors changed; nine unmodified files preserved. BIN SHA256 69b4432c4505950c9e8e10c70dfa4b752df86bf6d066b2671a6452e532fed725. Card image SHA256 febbaf591198fa19d00807086923ff88138afe5c5f0821ff8dc09bfbefe081be. No full emulator or hardware execution. Preview uses example totals and simulated success message. Eight other worlds and all sixteen minigames still missing; overall historical estimate remains 50.9%.

References: https://psx-spx.consoledev.net/dev/ps1/sio/controllersandmemorycards/memory-card-read-write-commands/ and https://psx-spx.consoledev.net/dev/ps1/sio/controllersandmemorycards/memory-card-data-format/.

Reproduce:
    python tools/build107.py /path/to/ETD_PSX_M29.bin new_output
    python tools/card107.py new_output/ETD107.mcr
    cc -std=c99 -O2 -fsanitize=address,undefined -no-pie -Isrc -Inew_output tests/test_save107.c -o test_save107
    ./test_save107 new_output/ETD107.mcr
    cc -std=c99 -O2 -fsanitize=address,undefined -no-pie -Isrc tests/test_sio107.c -o test_sio107
    ./test_sio107
    python tests/test_hook106.py /path/to/ETD_PSX_M29.bin new_output/ETD_GAMEPLAY107.bin
