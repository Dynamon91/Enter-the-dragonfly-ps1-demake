# M97 — Linked resident developer selector

New selector97.c provides actual init72/menu72 implementations, manual pad polling, 320x240 developer menu and pending-world dispatch to M96 open_world96. All ten location names present. Uses existing loader72 assembly/linker and CD17 transport. Diagnostic build deliberately disables all ten missing volumes. No original gameplay data or substitute scenes. DMA-active return halts without resetting hardware; requires reboot. Overlay return must have quiesced CD/SPU and DMA. Persistent card lifecycle and original menu/cinematics not integrated.

build97.py builds the selector and generates its manifest from exactly ten supplied compatible cooked virtual ISO volumes in this order: Dragon Realms, Dragonfly Dojo, Crop Circle Country, Luau Island, Cloud 9, Monkey Monastery, Honey Marsh, Thieves Den, Jurassic Jungle, Ripto arena. Each supplied boot filename must include its ISO version suffix. Validates ISO header, root extents and PS-X EXE load range and CRC. Packages unchanged child volumes behind a boot ISO prefix. Raw Mode2 encoding and boot testing are still required; CRC generated from inputs checks integrity, not provenance.

Actual tests: native MIPS R3000 / MIPS-I ELF linked; diagnostic PS-X EXE 16384 bytes; entry 0x801e0000, return 0x801e0010, BSS end 0x801e3b9c, 25700 bytes resident margin. 3520 selector navigation/pending cases UBSan passed. M96 100 transfers, 600 read faults and 400 corruption tests rerun. 10 synthetic virtual volumes preserved byte-for-byte in two identical logical ISO builds; 40 malformed headers rejected. Temporary synthetic disc deleted, not distributed. Diagnostic executable has no gameplay and is not emulator-verified. Local diagnostic executable SHA256 737a84d5e34299a94b7d93c77cb3ca36a025985ae06451fa5fc3c812e0fdf8e3. This hash is for the local build using the existing assembly and CD transport semantics.

Reproduce:
    python3 tools/build97.py out --diagnostic
    cc -O2 -fsanitize=undefined -Isrc tests/test_selector97.c -o /tmp/etd97 && /tmp/etd97
    python3 tests/test_pack97.py

For real packaging pass ten repeated --volume 'path.iso=BOOT.EXE;1' arguments instead of --diagnostic. Requires actual native child volumes, not original PS2 CNKs directly. Existing child executables will not automatically incorporate source changes from M87–M95; full child build recovery and integration remain required. No full disc or emulator screenshot. Overall weighted estimate remains 50.9%.
