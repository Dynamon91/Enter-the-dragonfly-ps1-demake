# M98 — Raw disc generation and verification

A streaming C11 encoder produces Mode2 Form1 2352-byte sectors from 2048-byte logical ISO sectors, including sync, BCD MSF address, duplicated XA subheader, EDC and P/Q ECC. Verification regenerates and compares every byte and rejects incorrect length. Existing output is not overwritten; partial failed conversions are removed. Build98 wraps the M97 linked selector/volume packer, stages output in a temporary sibling directory, verifies raw sectors and publishes a BIN/CUE plus SHA256 manifest. Supports exactly ten compatible native child volumes for campaign packaging or a menu-only diagnostic. No Form2, subchannel or Sony license/security data.

Executed: 4,402 encoded test sectors checked; 410 byte comparisons against Python reference derived from disc07.py, including frame/second/minute boundaries. 19 field corruptions, two raw-length faults, two invalid cooked inputs and overwrite prevention passed under UBSan. M97 ten synthetic-volume packer deterministic, 40 malformed headers rejected; 3,520 selector navigation and M96 100 world pairs/600 read failures/400 corruption cases rerun. Synthetic volumes are not distributed.

Built diagnostic PS-X EXE 16384 bytes, 128-sector cooked ISO and raw BIN (301056 bytes), cue, verified all 128 sectors and identical independent BIN builds. SHA256 BIN 95e11fd091e57486d8e97f7b3490b5fe8be85e07db0c62b6deb3f8502dd073f3. ISO 56ddfad5e2c5164056378e19899d703c7d24910ae9e2e3c2941e826870dd9eb8. The diagnostic is not a campaign disc and is not emulator-verified. No emulator available locally. Real child volumes, overlay rebuild inputs, card integration, presentation and full campaign remain missing. No new completion credit; 50.9% unchanged.

Reproduce:
    python3 tools/build98.py out --diagnostic
    python3 tests/test_raw98.py
    python3 tests/test_pack97.py

For campaign packing, provide ten --volume 'path.iso=BOOT.EXE;1' arguments in M97 canonical order instead of --diagnostic. Use a new output directory. The packer does not recreate missing assets or recompile supplied level overlays.
