# Milestone 87 — memory-card save I/O optimization

Based on milestone 86, commit 73dcfe9c0ad73e63efb35c20427633402d2e3e51, classic-v0.75. The existing BIOS-backed save path selected the journal twice: once to protect a corrupt nonempty pair and again to commit. Reuse the selected generation under the existing serialized I/O lease. Preserve the schema, ownership checks, inactive-copy invalidation, payload writes, header-last commit and full readback. Reject invalid snapshots before issuing card I/O.

Host regression: 1,662 → 998 128-byte frame reads with two valid copies, including ownership-marker reads but excluding mount and close. 332 writes unchanged. All 332 frame-write interruption positions preserve the prior committed state in the mock; read failure, corrupt empty-pair and invalid snapshot tests pass. This counts logical mock operations, not actual card latency. Freestanding MIPS-I object compilation passed with Clang (experimental MIPS-I backend); no native executable linked, disc rebuilt or emulator boot performed. No change to game content or the 50.9% completion estimate.

Reproduce:
```sh
cc -O2 -Isrc tests/test_save87.c -o /tmp/etd_save87
/tmp/etd_save87
```

The resident selector and generated asset banks are absent from the checked-in source checkpoint. Dedicated-card provisioning, selector integration, actual BIOS/SIO and card-change behavior, emulator and real hardware verification remain necessary. This is not a playable release.
