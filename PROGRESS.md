# Classic demake completion — v0.75 lineage / M118

**51.4% estimated complete / 48.6% remaining (51% / 49% rounded).** Scope: the released original adventure, all 90 dragonflies, Dragon Realms, eight released adventure levels and Ripto's arena. Expanded Mode is excluded. This is a subjective engineering estimate with an explicit weighted rubric, not a measured fraction of code, assets, or elapsed time. Source availability is tracked independently and earns no level-conversion credit by itself. Host tests are not emulator/hardware verification.

| Category | Weight | Estimated completion | Weighted points |
|---|---:|---:|---:|
| Core PS1 engine | 25% | 76% | 19.00 |
| Original locations and quests | 55% | 48% | 26.40 |
| Audio, menus and presentation | 10% | 35% | 3.50 |
| Testing and release readiness | 10% | 25% | 2.50 |
| Total | 100% | | 51.40 (rounds to 51%) |

## Evidence and scoring

Core: equal-weight estimates for native compiler/disc packaging (100), terrain streaming (90), textured graphics (85), movement and input (90), collision (80), camera (70), actor animation (60), combat and breath abilities (65), scene transitions (70), progression/save support (50). Average 76%. Ten native overlays share a resident selector and RAM session ledger; eight source-position adventure routes and return arrivals implemented using count thresholds. Actual portal actors, full unlock scripts, memory-card saves and native emulator verification are outstanding.

Location milestones: 0 = source only; 20 = converted static bank; 40 = native traversal prototype; 60 = subset of quest mechanics implemented; 80 = full original gameplay integrated; 100 = fidelity and continuous playthrough verified. The Hub, Dojo and CCC prototypes are credited at their highest evidenced stages; M118 integrates the three into one candidate, but only Hub and Dojo have partial Mednafen smoke-test evidence and no location has a continuous original playthrough.

| Location | Stage credit | Evidence |
|---|---:|---|
| Dragon Realms | 60% | v0.73 original spawn, six free dragonfly captures and eight source-position entrance/return routes host-tested |
| Dragonfly Dojo | 60% | Earlier native terrain, quest/capture/dialogue prototype |
| Crop Circle Country | 60% | v0.65 native traversal, six dragonfly identities, two transport rides and enemy/urn interactions exercised through host tests |
| Luau Island | 40% | Native traversal, recovered sky and swimming; 35 urns, 14 vases, 24 underwater gem identities, three free dragonflies, five switches and three gate state changes host-tested; major quest access routes incomplete |
| Cloud 9 | 40% | v0.71 standalone source-derived traversal; material restoration, measured pool, movement/jump/cache host tests |
| Monkey Monastery | 40% | v0.71 standalone source-derived traversal; material restoration, measured pool, movement/jump/cache host tests |
| Honey Marsh | 40% | v0.71 standalone source-derived traversal; material restoration, measured pool, movement/jump/cache host tests |
| Thieves Den | 40% | v0.71 standalone source-derived traversal; material restoration, measured pool, movement/jump/cache host tests |
| Jurassic Jungle | 40% | v0.71 standalone source-derived traversal; material restoration, measured pool, movement/jump/cache host tests |
| Ripto arena | 60% | v0.75 three-form combat prototype, source vulnerability classes, actual native attacks and defeat host-tested |

Equal-weight location average 48%. Original source location containers 10/10, native source-derived location prototypes 10/10 historically, fully verified continuous original locations 0/10. A per-world session ledger for implemented collectibles is integrated; the full original 90-dragonfly ledger and all minigames remain outstanding. CCC's six tested identities do not mean six verified in a complete playthrough or all CCC challenges completed.

Presentation: equal estimates for original music (10), sound effects (50), dialogue (50), menus and UI (30), average 35%. QA: host regression and reproducible-build coverage (80), partial independent Mednafen developer-EXE entry/movement/return (20), normal BIOS-only boot (0), real hardware testing (0), full campaign playthrough (0), average 25%. The 20% emulator subscore is limited to the two-world developer-EXE smoke tests; M118 CCC entry/return is statically linked and host-tested only. It is not a full boot or playthrough.

Use the same rubric for future milestones. A version increment or new synthetic test does not automatically raise completion. Reassess the categories when evidence changes; estimates may decrease if a regression is discovered.

## M118 — Three-world integration candidate
The current native selector/disc now contains Dragon Realms, Dragonfly Dojo and Crop Circle Country (3/10); Luau Island, Cloud 9, Monkey Monastery, Honey Marsh, Thieves Den, Jurassic Jungle and Ripto Arena remain unavailable in this build. The 8,699-sector BIN/CUE preserves nine original files and changes only original sectors 16, 20 and 21. Three overlays pass host transfer/CRC tests; 903 payload sectors verified, 1,818 read/corruption failures rejected, and seven absent world slots blocked. All nine CCC executable/data files are found by iso17_find and byte-identical to their source outputs. CCC uses SELECT+START to call resident menu72 at 0x801e1d1c; this is static/host evidence, not emulator execution. See [M118 status](milestones/M118.md), [documentation bundle](milestones/m118-docs.zip) and [builder/test codekit](milestones/m118-codekit.zip). CCC already held 60% location-stage credit from v0.65, so the weighted estimate remains 51.4%; fully verified continuous locations remain 0/10.

## v0.71 all-level scope audit
All 10 original location scene/texture pairs, 16 minigame scene chunks, five cinematic chunks, four demo sequences and 38 other auxiliary CNKs are inventoried. The full audit covers 64 CNK containers, 24,324 records, 56,866 references and 7,558 unique payloads. The 6,666 VAG records include 3,411 unique audio hashes (254,741,328 unique ADPCM bytes). Six new prototypes earn stage 40, not complete-level credit; unresolved material faces and unselected meshes are explicitly inventoried. Minigames, quests, boss AI, animations, transitions, global 90-dragonfly ledger and actual emulator/hardware playthrough remain incomplete. No independent extra credit for the inventory.

## v0.71 material and minigame asset pass
Six revised discs contain 458,099 packed faces (+50,918), with 20 selected material faces unresolved (Jurassic Jungle highlight map), 460 arena background faces still quarantined, and quantization exclusions retained. All 16 minigame largest scene records exported: 8,611 selected shapes, 6,441 matched, 866 duplicates, 1,304 unmatched, 809,792 triangles. Source candidates only, no minigame gameplay credit. Broader main-scene expansion completed for CCC and arena only. Four prior discs preserved. All 10 main locations and 16 minigames remain in scope.

## v0.72 unified native test disc
All ten v0.71 disc prototypes are preserved as source-compatible virtual volumes on one disc. The native selector loads a level into the shared overlay area; Start returns to the menu and retains the supported collectible/quest state in RAM. Ten snapshot tests and 100 ordered switch-pair host tests pass; original portal gating, save persistence, missing level content and hardware/emulator execution are not implemented or verified. This earns engine integration credit only, not additional location stage credit.

## v0.73 hub travel and shared progression
Six original placed hub dragonflies now capture-tested, 15 implemented identities total across hub/CCC/Luau in unified disc. Original eight adventure entry thresholds and coordinates recovered; Triangle near each floor-validated entry requests travel if the current session count qualifies. Select+Start from a level returns to the source hub return position; original exit devices/animation not implemented. Boss flag 30, floor and unlock logic unresolved; developer selector remains accessible without gates. No continuous original playthrough, all 16 minigames and complete 90-identity progression remain incomplete. The new hub cache is sized for adjacent and spawn unions; 11,515 occupied anchors audited, maximum 47 texture groups. All ten snapshot and 100 switch tests pass.

## v0.74 cross-world dragonfly progression
Six additional worlds have source-model and flag-based bubble capture. 23 source placements, 20 new captures host-tested (Dojo 3, Cloud 9 5, Monkey Monastery 3, Honey Marsh 4, Thieves Den 4, Jurassic Jungle 1). Two missing collision floors, one explicit Jurassic Jungle gate 8:26 remains locked. Total 35/90 reward identities exercised across accumulated milestones; 38 identities represented including the three new blocked/locked ones. No original waypoint flight or continuous access proof; original puzzle/door behavior not replaced by fake flag unlocks. A 26-container read-only reward audit finds references to 86/90 candidate slots; flags 5:203, 6:201, 7:201 and 8:203 lack direct matching evidence and require deeper script/minigame analysis. Flag references are not proof of unique original rewards. No additional location stage credit or memory-card persistence.

## v0.75 boss and flight integration
Three original Ripto body forms, source shield health/vulnerabilities, reconstructed fight timings and attacks; full three-phase host victory. 14 source animation curve payloads (16632 keys), 24 unresolved; not integrated. All 13 source locator chains across six worlds decoded, 233 points; native flight controller two circuits per route tested. Interception tests catch 22/23 placed dragonflies in those worlds, including both previously floor-blocked identities at later points in their routes; one gate remains locked. 37/90 rewards exercised across current and earlier milestones; 38 represented. Source audit covers 26 containers, 533 actor definitions and 238 dialogue scripts, with 88 award branches including 27 minigame branches. No native minigame mechanics, new general enemy AI, or permanent saves added. No emulator executable available.

## Milestones 87–88 — stability and performance

M87 avoids redundant journal scans in the card backend (40% fewer mock frame reads per save, 332 interruption cases passed). M88 deduplicates repeated NPC pose decompression requests (124,416 cold/warm synthetic blend cases passed; 11.82% fewer decompressions across cold cases). No new campaign stage, original asset validation, native disc, or hardware credit. See [M87](milestones/m87-save-io.md) and [M88](milestones/m88-pose-cache.md). The estimate remains 50.9%.

## Milestone 89 — CD streaming buffer ownership

Shared CD bus checks physical main-RAM aliases, preventing overlapping music, terrain, voice and quest destination reservations. 13,824 cross-channel cases, 8,640 conflicts blocked, ordinary scheduler regression and MIPS-I object compilation passed. No native disc or new campaign credit. See [M89](milestones/m89-cd-ram.md).

## Milestone 90 — Portal and progression integrity

First valid travel request wins; repeated request is idempotent. Preserved same-world restore path. Added gate total bounds, safe proximity arithmetic and format-compatible nibble CRC. 1,440 ordered transition pairs, 1,111 gate/count checks, 4,097 CRC lengths and M87 save regressions passed; MIPS-I object compiled. Fixture portal coordinates are not production data. No new native disc or campaign stage credit. See [M90](milestones/m90-portal-integrity.md).

## Milestone 91 — Dragonfly flight movement

Existing flight controller avoids dominant/zero-axis divisions and validates route indices and ranges before movement. 131,072 fixture steps and 19,974 waypoint arrivals match the prior algorithm; 333,294 to 89,633 division operations in the synthetic workload. UBSan and MIPS-I object compilation passed. Original routes, native timing and actual gameplay verification remain pending. No campaign stage credit. See [M91](milestones/m91-flight.md).

## Milestone 92 — Ripto combat integrity

Combat state and flag-index validation added to existing boss controller. 256 simulated victories, 152,562 ticks, 12,288 accepted hits, 140,274 rejected attacks, and 25,600 immutable post-victory attack/tick pairs. ASan, UBSan and MIPS-I object compilation passed. No new AI, animation, cutscene, native disc or campaign credit. See [M92](milestones/m92-boss.md).

## Milestone 93 — CCC reward integrity

Dialogue commits preserve collected identities and count new quest reward flags, not repeated Give instructions. 768 synthetic transactions, 160 rejected invalid transactions, replay and flag bounds tests passed with sanitizers. MIPS-I object compiled. Original generated script and native integration tests remain pending. No new reward identities or campaign stage credit. See [M93](milestones/m93-reward.md).

## Milestone 94 — Quest buffer ownership

Bind cached/in-flight quest sectors to their staging pointers; reread when a pointer changes and prevent publication into overlapping virtual-address output ranges. 128 synthetic combinations, ASan/UBSan and MIPS-I object compilation passed. Production quest banks and native integration remain pending. See [M94](milestones/m94-quest-buffer.md).

## Milestone 95 — Cross-system integration checks

Shared ledger mutation and workprint gate validation, physical quest-output RAM overlap checks, and a consolidated ten-run UBSan regression suite passed. Native archive recovery scans found 0/2 exact historical archives. See [M95](milestones/m95-cross-system.md). No new gameplay or native disc credit; estimate remains 50.9%.

## Milestone 96 — Resident overlay transfer

Added checked resident overlay transfer with actual CD17 and launch72 interfaces. 100 synthetic world-pair transfers, 600 read failures and 400 sector corruption cases passed. MIPS-I object compiled; M95 regressions 10/10 passed. Complete selector and original volume inputs still missing. See [M96](milestones/m96-loader.md).

## Milestone 97 — Resident selector and packaging

Native resident selector now links with M96 transfer code. 16 KiB diagnostic EXE, fixed return vector, 25,700 bytes resident headroom; 3,520 navigation cases and ten-volume synthetic packaging verified. Real child volumes remain missing. See [M97](milestones/m97-selector.md).

## Milestone 98 — Raw disc generation

Added streaming raw Mode2 Form1 encoder and verified BIN/CUE build wrapper. 4,402 sector tests, 410 reference comparisons, 19 corruption cases and M96/M97 regressions passed. Diagnostic 128-sector disc built twice identically, no gameplay volumes or emulator verification. See [M98](milestones/m98-raw-disc.md).

## M101 — Full PS2 source conversion

See [M101](milestones/m101-full-ps2-source.md) for actual whole-disc counts and 26 validated resource exports. No gameplay completion credit.

## M103 — Geometry quality

[Checked triangulation and source metadata consistency](milestones/m103-collision.md). 480 polygon tests, all 26 saved manifests and both recovered native discs checked. No gameplay completion credit.

## M104 — Two-location gameplay disc

[Native shared boot disc with recovered gameplay](milestones/m104-gameplay-disc.md). Both actual executable payloads verified by host loader, original assets preserved. Eight other locations and all minigames still require current build integration. Overall estimate unchanged.

## M105 — In-game return to selector

Two exact executable patches and native resident trampolines tested on 131,072 input paths. [M105 details](milestones/m105-return.md). Shared developer travel, not original portals; no additional campaign completion credit.

## M106 — Session progress

625 reward/enemy identities tracked across two recovered levels; 1024 host capture/restore operations, 2048 invalid-state checks, 131136 linked trampoline paths. [M106 details](milestones/m106-session-progress.md). Eight worlds and sixteen minigames still absent from current disc; historical estimate unchanged.

## M107 — Persistent save integration

[Experimental dedicated memory-card save](milestones/m107-memory-card.md). 256 journal round trips, 128 simulated interrupted writes and 2048 scripted protocol cases. Native disc produced; no emulator/hardware validation or new location completion credit.

## M108 — Respawn and loading optimization

[Details](milestones/m108-respawn.md). 512 death checkpoint/restore scenarios, 996 read/corruption cases; 92.4% fewer native CD read calls (not elapsed time). Two existing environments only; full campaign estimate unchanged.

## M109 — Original source recovered; falling and defeat animations

[Details](milestones/m109-source-fall.md). Full PS2 source and M29 source archive recovered. Both native overlays recompiled; 2604 vertical cases, 48 real collision-edge component cases, 291 animation palettes and 6038 disc sectors checked. Full emulator unavailable. Original eight additional locations remain unintegrated. Historical estimate unchanged.

## M110 — Native execution smoke test

[GPU selector fix and internal execution results](milestones/m110-execution.md). No independent emulator verification.

## M110 final — ISA-audited native run

Final disc SHA256 480000d4f7fff841789bf6078d762006638ad434d4741b48bde9dd4bd8f8967f. 38549 executable words checked, 94 gameplay frames, two overlay transitions and card reward retained in limited offline harness. Terrain artifacts remain; no independent emulator verification. See [M110](milestones/m110-execution.md).

## M113 — Actual independent emulator smoke test

[Mednafen execution and corrections](milestones/m113-mednafen.md). Two levels enter and return; dedicated empty-session card save/load across restart works. Major graphical errors and normal disc boot remain pending. Overall historical estimate unchanged.

## M115 — Scalar GTE projection

[Native renderer verification](milestones/m115-gte.md). Both worlds display terrain in Mednafen using hardware projection; native diagnostic max 1 pixel axis difference. Full visibility, other worlds and normal disc boot still pending.

## M116 — Adaptive terrain residency

[Visibility and cache validation](milestones/m116-visibility.md). Actual Mednafen captures show increased visible scenery in both worlds. No new levels; full-game estimate unchanged.


## Milestone 117 — Conservative visibility and adaptive-residency regression gate

Added an asset-independent host test that compiles the exact production M116 selector, camera-space transform, frustum planes and conservative AABB culler. Ten test cases cover malformed index headers, null pointers, world-coordinate limits, empty neighborhoods, inclusive bounds, stable source ordering, slot-cap fallback, resident-byte-budget fallback, exact budget acceptance and invalid block sizes failing closed.

The culling property pass exercised 30,000 randomized world-space AABBs across all 64 camera headings and all five clip planes. It sampled 224,102 vertices that remained inside the conservative frustum; none was hidden by the culler. 11,304 additional boxes were rejected when none of their tested points intersected that conservative frustum. Both UBSan and ASan+UBSan runs passed. Reproduce with `python3 tests/test_visibility117.py`; set `ETD_SANITIZERS=address,undefined` and preload the compiler's libasan for the combined sanitizer run.

This is a host-side safety gate, not a source-bank rebuild, emulator FPS measurement or gameplay milestone. The M116 source-bank test still requires the private recovered M29 workspace and original bank data. No production gameplay code, source assets, camera/FOV, collision, reward logic or level content changed; M117 earns no campaign/location completion credit.

The current estimate is 51.4% (51% rounded). The 0.5-point reassessment from 50.9% reflects only limited credit for the independent Mednafen developer-EXE entry/movement/return evidence in M113–M116. Normal BIOS-only boot, full campaign playthrough, real hardware, eight remaining locations and all sixteen minigames remain unverified or incomplete.
