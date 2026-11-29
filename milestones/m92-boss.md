# M92 — Ripto combat-state integrity

Existing three-form boss prototype now validates phase, health, shield, timers and stage before processing attacks or ticks. Invalid state is rejected without mutation; flag access is bounded to 1024 bits. Original reconstructed timings, health values, vulnerability behavior, victory flags and struct layout unchanged. No automatic repair or invented reward. External runtime must handle invalid-state recovery.

Host tests with AddressSanitizer and UBSan: 256 deterministic pseudo-random combat simulations reached victory, 12,288 accepted hits (48 per fight), 152,562 ticks, 140,274 rejected attacks, 25,600 post-victory attack/tick pairs with unchanged state. 18 invalid combat-state cases, 1,088 flag indices and null checks passed. Clang freestanding MIPS-I object compiled (experimental backend), no undefined symbols.

Reproduce:
```sh
cc -O2 -fsanitize=undefined,address -Isrc tests/test_boss92.c -o /tmp/etd92
/tmp/etd92
clang --target=mipsel-none-elf -march=mips1 -mabi=32 -msoft-float -mno-abicalls -fno-pic -ffreestanding -O2 -Isrc -c tests/mips92.c -o /tmp/etd92.o
nm -u /tmp/etd92.o
```

Combat logic only, not original AI, actual player collision, rendering, cinematics or reward persistence. Additional validation has unmeasured native cost and compatibility with absent overlay glue remains unverified. No new playable disc or gameplay screenshot. Completion estimate remains 50.9%.
