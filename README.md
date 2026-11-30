# Spyro: Enter the Dragonfly — PS1 demake

**Experimental fan project | Classic development checkpoint M118 | 51.4% estimated completion**

![Classic campaign engineering estimate](https://img.shields.io/badge/Classic%20campaign%20estimate-51.4%25-blue)

The goal is to recreate the entire released adventure on the original PlayStation: Dragon Realms, eight adventure worlds, Ripto's arena, 90 dragonflies and all 16 minigames. Target hardware: MIPS R3000A, 2 MiB RAM, 1 MiB VRAM and 512 KiB SPU RAM. An expanded restoration of the originally planned adventure is a separate future scope, not a substitute for the Classic campaign.

## Latest development

- **M118:** [Three-world integration candidate](milestones/M118.md). Dragon Realms, Dragonfly Dojo and Crop Circle Country are now selectable in the current PS1 BIN/CUE candidate. All three overlays pass resident-loader host tests; all nine CCC files are found and byte-identical. CCC returns to the selector on SELECT + START, statically linked to the resident menu. Seven locations remain unavailable in this build; no M118 emulator verification has been performed. See the [M118 documentation bundle](milestones/m118-docs.zip) and [builder/test codekit](milestones/m118-codekit.zip).

- **M117:** [Conservative visibility and adaptive-residency regression gate](milestones/m117-culling-validation.md). Ten asset-independent host tests compile the exact M116 selector/culler headers; 30,000 randomized AABBs across all 64 camera headings, 224,102 conservatively visible vertex samples, zero sampled false-negatives, and clean ASan/UBSan runs. Test-only milestone; no new gameplay content.

- **M116:** [Adaptive terrain residency](milestones/m116-visibility.md). Both native Hub and Dojo scenes show expanded visible scenery in Mednafen; 29,337 anchor selections and 19,840 floor-equivalence checks. No measured FPS claim.

- **M115:** [Scalar GTE projection](milestones/m115-gte.md). Both recovered worlds render terrain in Mednafen; 16,335 projection comparisons with at most one pixel of axis error in the diagnostic.

- **M113:** [Independent Mednafen execution](milestones/m113-mednafen.md). Hub and Dojo entered, responded to movement, and returned to the selector using the developer-EXE launch path. Normal BIOS-only disc boot remains unverified.

- **M109:** [Original source recovery and falling/defeat animations](milestones/m109-source-fall.md). The recovered modified Definitive Edition source and M29 native workspace support source-built Hub and Dojo overlays; the supplied disc is not authenticated retail media.

- Earlier milestones: [full progress report](PROGRESS.md), [asset restoration policy](ASSET_RESTORATION.md), [development history](milestones/history).
- Active branches: [main](https://github.com/Dynamon91/Enter-the-dragonfly-ps1-demake/tree/main) and [classic-v0.75](https://github.com/Dynamon91/Enter-the-dragonfly-ps1-demake/tree/classic-v0.75), kept synchronized. The branch name identifies the development lineage, not a complete playable release.

## Campaign status

| Measure | Current evidence |
|---|---:|
| Source location containers available historically | 10/10 |
| Historical native location prototypes | 10/10 |
| Current M118 integrated selector entries | 3/10 (7 unavailable) |
| Reward identities exercised across earlier milestones | 37/90 |
| Reward identities represented | 38/90 |
| Fully verified continuous locations | 0/10 |
| Native minigames completed and verified | 0/16 |
| Emulator / real hardware verification | Partial Mednafen developer-EXE smoke test in Hub and Dojo; M118 CCC path is host/static-tested only; full boot, campaign playthrough and real hardware pending |

The 51.4% weighted estimate is a subjective engineering estimate, not a verified playable completion percentage: engine 76%, locations 48%, presentation 35%, validation 25%. The validation score gives limited credit to the independent Mednafen developer-EXE smoke tests in Hub and Dojo (entry, movement and return); M118 adds host-only validation for the third overlay and does not claim CCC emulator execution, normal BIOS-only disc boot, a full campaign playthrough or real-hardware verification. Prior source evidence includes 13 decoded flight paths, 233 locator points and a three-form Ripto combat prototype. Original portal scripts, remaining rewards and quests, complete minigames, cinematics, original audio and permanent memory-card integration remain incomplete.

## Historical development preview

![v0.37 decoded character poses and memory comparison](docs/screenshots/v0.37.png)

*Historical host C-decoded pose data and source-derived reference rasterization, not an emulator screenshot or M88 preview.*

## Source and build requirements

This repository includes a linked developer-selector build path but is not a self-contained playable campaign. Run `python3 tools/build98.py out --diagnostic` to build a verified raw BIN/CUE containing only the resident selector, without gameplay volumes. Generated proprietary asset banks, the recovered M29 source workspace, emulator/BIOS files, executables and disc images are not included. The two-world M116 checkpoint requires the recovered M29 source and rig data; see the M116 milestone. The M118 three-world candidate requires the CCC v0.65 output; its builder and host tests are in the [M118 codekit](milestones/m118-codekit.zip). See [M118 status](milestones/M118.md) and the [documentation bundle](milestones/m118-docs.zip). Run python3 tests/test_visibility117.py for the asset-independent selector/culling regression gate. No new playable image was produced for M87–M98.

Reproduce the available checkpoint regressions and locate the historical native source archives:

```sh
python3 tools/regression95.py
python3 tools/recover_native95.py /path/to/downloads
```

Next priorities: integrate the remaining seven locations and all sixteen minigames into the current disc; finish source-driven quests, enemies, animations, dialogue and audio; then verify the three-world build and later full campaign in an emulator and on real hardware.

Spyro and Enter the Dragonfly belong to their respective rights holders. This independent project is not affiliated with them.

## M101 — Full PS2 source conversion

[Full-disc extraction and validation results](milestones/m101-full-ps2-source.md). All 26 original gameplay containers processed, not just the earlier prototypes. Source-only geometry candidates, not a playable campaign.

## M103 — Geometry quality

[Collision triangulation and manifest checks](milestones/m103-collision.md). New converter quarantines ambiguous polygons instead of generating invalid collision triangles. Requires original source ISO to regenerate all scenes.

## M104 — Two-location gameplay disc

[Rebuild and validation instructions](milestones/m104-gameplay-disc.md). Native selector plus two recovered gameplay executables and original asset banks, retaining all original file LBAs. Requires the exact recovered M29 disc input. Not a full campaign or emulator-tested release.

## M105 — In-game return to selector

[Build and test instructions](milestones/m105-return.md). Select + Start returns to the shared developer selector from either recovered level; original Start-only reset preserved. No emulator verification, new levels or persistent progress.

## M106 — Session progression

[Build and verification](milestones/m106-session-progress.md). Select + Start retains collected gems, consumed baskets and defeated Dojo enemies across developer level switching within one session. Native linked disc; not memory-card saving or emulator verification.

## M107 — Experimental memory-card saves

[Build and test instructions](milestones/m107-memory-card.md). L1 saves, R1 loads from a dedicated slot-1 card created by tools/card107.py. Do not use existing personal save cards. Native linked disc; serial timing and emulator execution remain unverified.

## M108 — Automatic respawn and batched loading

[Build and tests](milestones/m108-respawn.md). Zero-health reload retaining collectible/enemy flags in both recovered levels; CD read calls reduced from 500 to 38 across two overlay loads. Native linked disc, hardware/emulator unverified.

## M109 — Original source recovery and animated falling/defeat

[Source recovery and rebuild instructions](milestones/m109-source-fall.md). Exact eight-part source checksums in [recovery109.json](recovery109.json). Recompiled both recovered gameplay overlays with falling/landing/defeat using original source clips; emulator execution unverified. Eight remaining campaign locations and sixteen minigames still need integration.
