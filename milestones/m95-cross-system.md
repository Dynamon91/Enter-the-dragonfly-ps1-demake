# M95 — Cross-system integration checks

Shared Classic/Expanded project-ID bitmap ledger checks count, mode, allowed bits and boss/visited flags before mutation. Existing workprint routing rejects corrupt ledger state before opening gates or committing boss completion. No structure layout changes; native validation cost unmeasured. The newer unified Session72 per-world ledger is separate; its existing tests were rerun, not replaced. Quest output overlap checks reuse M89 physical-RAM alias rules. No physical alias bypass for the output checks under the standard PS1 RAM mapping; still requires private staging ownership.

Actual consolidated host tests: 10/10 UBSan runs passed (M87, M89–M95 available portable code). M88 pose test was not available in the local bundle and was not rerun here. New tests cover 256 complete ledger permutations, 53,760 reward attempts, 526 corrupt states with all 35 workprint gate checks per state, and 1,152 RAM alias comparisons with 576 overlaps. MIPS-I relocatable object compiled with Clang, no undefined symbols. See test_results.txt.

## Reproduction
Run `python3 tools/regression95.py`. For native build recovery, `python3 tools/recover_native95.py /path/to/downloads` searches ZIP files by the original recorded full-source SHA-256 hashes. The current workspace had seven ZIP candidates, none matching either historical full native archive. The script is read-only and does not extract or replace files.

Full unified v0.75 source is the priority; M86 is a separate Dojo fork. The source tree lacks the resident selector C source, tools/build72.py, tools/raw72.c, production-generated portal/flight/dialogue/quest/pose tables, converted asset banks and the prior native disc build inputs. Test fixture headers cannot substitute for them. No new campaign content, disc or emulator screenshot; weighted estimate remains 50.9%.
