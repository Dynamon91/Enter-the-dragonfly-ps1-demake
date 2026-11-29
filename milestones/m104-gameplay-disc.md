# M104 — Two-location recovered gameplay disc

This builds a new native selector around the exact recovered M29 disc, retaining the existing Dragon Realms (ETD_POOL.EXE) and Dragonfly Dojo (ETD_NINJ.EXE) executables and asset files. The source M29 image is not committed. This is a development build, not a complete campaign or verified release. Load the CUE in a compatible PS1 emulator; reset the emulator to change levels (old overlays do not have the return-to-selector interface). No persistent shared progress or new level gameplay implemented. No emulator execution here.

Build: `python3 tools/build104.py /path/to/ETD_PSX_M29.bin new_output` (clang, ld.lld, llvm-objcopy, C11 cc). The exact M29 SHA256 is recorded in the builder. All old file LBAs preserved. Only original sectors 16,20,21 changed; 8 new sectors appended. 5485 total sectors checked; 11 existing gameplay files byte-identical. Two independent builds byte-identical. Native loader compiled and linked. Host loader ASan/UBSan tested with actual disc: 494 payload sectors compared and 20 read/CRC failure cases rejected; eight absent worlds blocked. Reproduce:

    cc -std=c99 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -Isrc -Inew_output tests/test_gameplay104.c -o test104
    ./test104 new_output/ETD_GAMEPLAY104.bin

BIN SHA256: 329919c52581b2b98ca113dd97e84b57b32c23f74438e05d88b8f3d322f24586. Menu preview uses actual draw routine with host rectangle renderer, not an emulator screenshot. No hardware verification or retail boot security. Weighted historical overall estimate remains 50.9%; packaging recovered prototypes does not implement additional gameplay. Original PS2 image and generated asset banks remain unavailable in current session; full 10 locations and 16 minigames remain project scope.
