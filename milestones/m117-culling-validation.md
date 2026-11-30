# M117 — Conservative visibility and adaptive-residency regression gate

M117 adds an asset-independent host regression for the exact M116 production headers: adaptive selector, fixed-point camera transform, five frustum planes and conservative block AABB culling. No game code or proprietary assets are modified.

## Selector checks

Ten test cases cover:
- malformed index magic/count/stride/length, null pointers and out-of-range coordinates;
- empty neighborhoods and inclusive AABB boundary behavior;
- stable source-order output;
- preserving the near set when the 16-slot cap or 536 KiB resident budget forces a smaller radius;
- exact resident-budget acceptance;
- malformed candidate sizes rejected fail-closed.

## Visibility checks

30,000 randomized world-space AABBs were tested across all 64 camera headings. The test sampled 224,102 vertices that were inside the conservative five-plane frustum; **zero sampled false-negatives** occurred. All five clip planes were explicitly exercised. 11,304 additional boxes were culled when none of their tested points intersected the conservative frustum.

The test passed ten cases under UBSan and under ASan+UBSan. Run:

```sh
python3 tests/test_visibility117.py
ETD_SANITIZERS=address,undefined LD_PRELOAD="$(cc -print-file-name=libasan.so)" ASAN_OPTIONS=detect_leaks=0:abort_on_error=1 python3 tests/test_visibility117.py
```

## Limits and completion accounting

This test is asset-independent and does not replace the source-bank comparison in M116, which requires the private recovered M29 workspace and source banks. It is not an emulator, hardware, FPS or full-level test. It adds no gameplay, location, reward, cinematic, minigame or campaign completion credit. No camera/FOV, source geometry, textures, collision, reward logic or level content changed.

The current weighted estimate is 51.4% (51% rounded). The 0.5-point change from the previous 50.9% estimate is solely a conservative validation-score reassessment for the partial independent Mednafen developer-EXE entry/movement/return evidence already recorded in M113–M116. Normal BIOS-only disc boot, full campaign playthrough and real hardware remain unverified.
