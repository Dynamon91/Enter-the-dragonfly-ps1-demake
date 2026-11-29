# M91 — Dragonfly flight movement optimization and route validation

Patch the existing flight75.h controller. Preserve the previous linear step and waypoint arrival semantics for valid routes. Zero axes and dominant axes have exact known movement, so skip their division. Validate indices, route range, initial waypoint, positive speed and nonnegative activation radius. Use widened arithmetic for differences/products; reject out-of-range intermediate results without publishing partially updated positions. Retain the original helper names and Flight75 layout. Requires generated routepoints75 to be a complete array, as in the fixture; production header is missing.

## Executed tests

- 131,072 movement steps and 19,974 arrivals exactly match the previous controller across two synthetic paths and 64 speeds.
- Algorithm-level division count: 333,294 reference vs 89,633 optimized (73.1% fewer in this fixture). Counts derived from branch conditions, not hardware cycle measurements.
- Invalid route indices/offsets/lengths/speeds, extreme positions, overflow rejection and activation/reset tested with UBSan.
- Clang MIPS-I freestanding object compilation passed; nm -u showed no undefined symbols. No native disc link, emulator run or timing measurements.

```sh
cc -O2 -fsanitize=undefined -Isrc -Itests/fixtures tests/test_flight91.c -o /tmp/etd91
/tmp/etd91
clang --target=mipsel-none-elf -march=mips1 -mabi=32 -msoft-float -mno-abicalls -fno-pic -ffreestanding -O2 -Isrc -Itests/fixtures -c tests/mips91.c -o /tmp/etd91.o
nm -u /tmp/etd91.o
```

Synthetic fixture routes are not gameplay assets. Original 13 flight paths and 233 locator points require the absent production bank and native overlay glue for verification. No added reward, changed flight design, new playable disc or completion credit. Overall estimate remains 50.9%.
