# M93 — CCC dialogue reward integrity

Existing source-derived conversation VM now preserves the six collected CCC identities (flags 200, 201, 203, 204, 205, 206, group 2). Count only newly committed quest reward flags 204 and 206, rather than repeat Give instructions. Reject newly staged capture-only flags and more new quest identities than pending awards before publishing committed flags. Captures already committed remain irreversible even if a dialogue snapshot predates the capture. Other flags retain existing transaction semantics; no general concurrent flag merge. No Talk60 layout change. The CCC capture tally shares the same six-ID list. Original reward conditions are not recreated or invented.

## Executed tests

ASan/UBSan host test: 768 synthetic transactions (64 initial flag combinations, six scripts, with/without a late capture); 192 new award events across separate scenarios, 160 invalid transactions rejected, replay and 1,088 flag index cases passed. Clang freestanding MIPS-I object compiled with no undefined symbols (experimental backend). The existing original-script test expectation was adjusted for duplicate Give suppression but cannot be rerun without generated talkdata60.h. Native overlay integration, exact script compatibility, timing and actual gameplay remain unverified.

```sh
cc -O2 -fsanitize=undefined,address -fno-omit-frame-pointer -Isrc -Itests/fixtures tests/test_reward93.c -o /tmp/etd93
/tmp/etd93
clang --target=mipsel-none-elf -march=mips1 -mabi=32 -msoft-float -mno-abicalls -fno-pic -ffreestanding -O2 -Isrc -Itests/fixtures -c tests/mips93.c -o /tmp/etd93.o
nm -u /tmp/etd93.o
```

Fixtures are test-only, not replacement original scripts. This milestone does not implement new unique rewards or rebuild a native disc. The full generated asset banks and unified build inputs remain missing. Overall estimate remains 50.9%.
