# M96 — Resident overlay transfer

Recovered an actual resident-loader entry point, open_world96, that uses the existing CD17 controller, Session72 ABI, validated virtual-volume directory, and launch72 assembly handoff. The transfer reads the EXE header, copies payload sectors into uncached main RAM, and calculates CRC from the actual copied bytes before publishing world/base/sectors/visited and clearing the pending request. The existing probe78 API remains available for card restore. Reuses the M90 nibble CRC and M89 physical alias overlap protection. Caller must supply the authenticated volume descriptors, initialize the CD controller, quiesce DMA and return to the selector before calling. On failed transfer the previous overlay bytes may be destroyed; the selector must remain resident and retry or choose another world. Metadata remains unchanged.

## Tests executed
- 100 synthetic ordered world transfers (10 x 10), 600 injected read failures, 400 sector corruption cases; all passed ASan and UBSan.
- Successful copies compared byte for byte; source snapshots and arrival values preserved. Six sector reads for the fixture with three payload sectors. This eliminates a separate payload verification pass for this launch path; actual CD timing unmeasured.
- Insufficient capacity, overlapping buffers, invalid world and legacy preflight tested.
- Native MIPS-I object compiled with clang: 3528 bytes text, 2048 bytes BSS, only expected external symbols cd17_read and launch72. No final link or hardware verification.
- Existing M95 suite: 10/10 runs passed again.

Reproduce:
```sh
cc -std=c99 -O2 -g -fsanitize=undefined,address -fno-omit-frame-pointer -no-pie -Isrc tests/test_loader96.c -o /tmp/etd96
/tmp/etd96
clang --target=mipsel-none-elf -march=mips1 -mabi=32 -msoft-float -mno-abicalls -fno-pic -ffreestanding -O2 -Isrc -c src/loader_transfer96.c -o /tmp/etd96.o
python3 tools/regression95.py
```

The missing selector menu, original volume manifests, generated assets and complete build tooling prevent producing a campaign disc. The test volumes contain synthetic data, not gameplay assets. No new content or completion credit; weighted estimate remains 50.9%.
