# Milestone 88 — NPC pose cache deduplication

Patch the existing four-frame quest animation cache, not a replacement animation system. When two requested frames are identical and initially absent, reuse the slot decoded earlier in the same request. Keep the initial pinning pass to protect other requested cached poses. No change to animation samples, interpolation formula, storage format, cache allocation or source asset requirements. The hit counter now includes same-request reuse.

## Measured host regression

`python3 tests/test_pose88.py`

The test builds the actual header against synthetic packed pose records and a fixture interpolation function. All 62,208 cold and 62,208 warm four-frame combinations, 432 idle pairs, and repeated-frame and invalid-argument cases passed. Every decoded byte and blended component matched the fixture reference. Cold blend decompressions: 248,832 before, 219,420 after (11.82% fewer). All-identical cold blend: four to one. Cold idle pairs: 864 to 828. Baseline run uses BASELINE=1 and the parent version of the header supplied as the script argument.

These are decode operation counts, not FPS or measured PS1 timings. Original packed animation headers and native runtime integration remain unverified. No new game content, disc, emulator screenshot or full campaign completion credit. Overall estimate remains 50.9%.
