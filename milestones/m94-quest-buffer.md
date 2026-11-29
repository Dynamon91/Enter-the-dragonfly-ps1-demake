# M94 — Quest sector buffer ownership

Fix the existing asynchronous quest reader: associate cached and in-flight sectors with their actual staging pointer. Same-buffer cache reuse is preserved; changed-buffer requests issue a fresh read. Poll in-flight reads to terminal completion before changing owner. Text and program publication require the correct completed buffer; reject overlapping virtual-address output ranges and null destinations.

Adds one pointer (4 bytes on PS1) to QuestIo83. The hit counter still counts same-LBA cache candidates, including a candidate that needs a new read when its pointer changes. The caller must keep the original buffer alive until terminal completion, reserve cached bytes exclusively and mount only when no ticket is outstanding. Output overlap checks use virtual addresses; caller must not provide distinct physical RAM aliases. This is not a full native integration.

## Tests executed

128 synthetic cache/retry/cancel combinations (two kinds, two IDs, two original buffers, two next buffers, cancellation on/off and four wait lengths). Also tested a buffer change during a read, busy controller, terminal failure, wrong-buffer publication and overlapping output. ASan/UBSan passed. Clang MIPS-I freestanding relocatable compiled, no undefined symbols. Production VM and caption CRC bank are absent; fixture headers are test-only.

```sh
cc -O2 -g -fsanitize=undefined,address -fno-omit-frame-pointer -Isrc -Itests/fixtures tests/test_quest94.c -o /tmp/etd94
/tmp/etd94
clang --target=mipsel-none-elf -march=mips1 -mabi=32 -msoft-float -mno-abicalls -fno-pic -ffreestanding -O2 -Isrc -Itests/fixtures -c tests/mips94.c -o /tmp/etd94.o
nm -u /tmp/etd94.o
```

No original quest integration, new unique rewards, playable disc, hardware timing or emulator screenshot. Overall weighted estimate unchanged: 50.9%.
