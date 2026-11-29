# M90 — Portal request integrity and campaign CRC optimization

Portal requests now preserve the first accepted destination; repeated input for that destination is idempotent. Invalid session headers, invalid destinations and competing requests are rejected. Same-world restore requests remain consumable by the selector. Proximity arithmetic handles extreme coordinates without signed overflow. Gate checks reject out-of-range campaign totals above the 90-reward Classic limit.

Shared session/journal CRC uses a 16-entry (64-byte) nibble lookup table, two update steps per byte instead of eight bitwise steps. Polynomial, seed, final XOR, stored CRC fields and save schema are unchanged. Actual PS1 latency is not measured. No change to original portal thresholds, placements, geometry or gate script evidence.

## Tests executed

- 4,097 payload lengths: reference CRC, streaming split and arbitrary seed match, plus standard CRC-32 vector.
- 1,440 ordered travel-request pairs, 10 same-world restore requests, invalid-state checks.
- 1,111 gate/count combinations, proximity boundaries and extreme coordinates, CRC corruption and over-cap reward ledger.
- Existing M87 regression: 998 frame reads, 332 writes, all 332 interrupted-write positions preserve last committed state.
- MIPS-I relocatable object compiled with Clang (experimental backend).

```sh
cc -O2 -fsanitize=undefined -Isrc -Itests/fixtures tests/test_transition90.c -o /tmp/etd90
/tmp/etd90
cc -O2 -Isrc tests/test_save87.c -o /tmp/etd90save
/tmp/etd90save
clang --target=mipsel-none-elf -march=mips1 -mabi=32 -msoft-float -mno-abicalls -fno-pic -ffreestanding -O2 -Isrc -Itests/fixtures -c tests/mips90.c -o /tmp/etd90.o
```

The portal fixture contains synthetic coordinates and is only for tests; production generated portaldata73.h remains absent. The source checkpoint cannot build the unified native disc without missing generated inputs and resident loader glue. No new gameplay reward or full location verification; completion estimate remains 50.9%.
