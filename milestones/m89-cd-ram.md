# M89 — Physical RAM ownership for CD streaming

The shared CD bus compared virtual addresses, so cached/uncached aliases and RAM mirrors could reserve the same physical bytes. Canonicalize addresses for the PS1's standard 2 MiB main-RAM mapping, reject non-main-RAM and cross-mirror transfers, and preserve ordinary host pointer semantics. Applies to the existing one-, two-, three- and four-ticket schedulers using the common bus helper. No changes to burst size, scheduler priority, asset formats or ticket structures. This assumes standard PS1 memory mapping and main-RAM CD staging; no direct scratchpad transfers are supported. This protects buffer ownership, not CPU-cache coherency or external DMA writers.

## Tests executed

- 13,824 cross-channel alias cases across all three address segments, four RAM mirrors, eight offsets and 12 ordered channel pairs: 8,640 conflicts rejected for both asynchronous and foreground requests, with no physical submissions or spurious fault.
- 48 mirror boundary checks, invalid memory regions/null/out-of-disc request checks.
- Ordinary host scheduling with UBSan: four 32-sector tickets, 16 bursts, foreground read, single physical owner and terminal buffer reuse passed.
- Clang freestanding MIPS-I object compile passed (experimental MIPS-I backend). No full native link or emulator/hardware run.

```sh
cc -std=c99 -O2 -Wall -Wextra -DETD_B80_TEST_PSX_RAM -Isrc tests/test_cd89.c -o /tmp/etd_alias89
/tmp/etd_alias89
cc -std=c99 -O2 -Wall -Wextra -fsanitize=undefined -Isrc tests/test_cd89.c -o /tmp/etd_sched89
/tmp/etd_sched89
clang --target=mipsel-none-elf -march=mips1 -mabi=32 -msoft-float -mno-abicalls -fno-pic -ffreestanding -O2 -Isrc -c tests/mips89.c -o /tmp/etd_mips89.o
```

The generated native build inputs remain missing. No measured frame-rate, new disc, new campaign content or completion credit. Overall estimate 50.9%.
