# M105: In-game return to selector

Select + Start in Dragon Realms or Dragonfly Dojo returns to the resident developer selector. Start alone preserves the original reset. Release the buttons before selecting another world. This is developer travel, not original portals, and reloading resets the world state. No save implementation or new levels. No emulator/hardware run. The actual M24/M29 executables were patched at one instruction each, after controller polling; reserved k0/k1 used and displaced load reproduced. All nine unmodified files, including all eight asset banks and old sky variant, preserved at original LBAs. Source input must match exact SHA256. Five original sectors changed (16,20,21,31,4998); eight appended; 5485 sectors checked; independent build identical. 131072 actual MIPS instruction-path tests, 32768 return chords; 494 payload sectors compared; 20 injected loader errors rejected; six invalid patch inputs rejected. GPU/CD/SPU behavior not emulator-tested. Old native code uses synchronous CD reads and GPU fences; selector checks DMA idle and stops SPU voices. MIPS interpreter only executes hook subset, not hardware.

Build: python tools/build105.py /path/to/ETD_PSX_M29.bin new_output
Test: python tests/test_hook105.py /path/to/ETD_PSX_M29.bin new_output/ETD_GAMEPLAY105.bin
Test loader: cc -std=c99 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -Isrc -Inew_output tests/test_gameplay104.c -o test105 && ./test105 new_output/ETD_GAMEPLAY105.bin

BIN SHA256 f5132f73e81413f4fbb010a2ced0bb8ca844ab9c31dd7b352228bfc2c9d91a33. Full campaign estimate 50.9%; two recovered environments, eight unavailable, no minigames verified. Original PS2 ISO not present in this session; only recovered M24/M29 builds and source manifests.
