# Spyro: Enter the Dragonfly — PS1 demake

**Experimental fan project | Classic development checkpoint M98 | 50.9% estimated completion**

![Classic campaign engineering estimate](https://img.shields.io/badge/Classic%20campaign%20estimate-50.9%25-blue)

The goal is to recreate the entire released adventure on the original PlayStation: Dragon Realms, eight adventure worlds, Ripto's arena, 90 dragonflies and all 16 minigames. Target hardware: MIPS R3000A, 2 MiB RAM, 1 MiB VRAM and 512 KiB SPU RAM. An expanded restoration of the originally planned adventure is a separate future scope, not a substitute for the Classic campaign.

## Latest development

- **M98:** [Raw BIN/CUE disc pipeline](milestones/m98-raw-disc.md). Streaming Mode2 Form1 encoder, verified diagnostic BIN/CUE, 4,402 sector tests and 410 independent reference comparisons.

- **M97:** [Linked resident developer selector and disc packer](milestones/m97-selector.md). Native MIPS-I EXE linked, 3,520 navigation cases passed, deterministic ten-volume synthetic packaging verified.

- **M96:** [Resident overlay transfer](milestones/m96-loader.md). 100 ordered world transfers, 600 read failures and 400 corruption cases tested; native loader entry point compiled to MIPS-I.

- **M95:** [Cross-system integration checks](milestones/m95-cross-system.md). 10/10 portable regression runs passed; 53,760 ledger attempts and 1,152 quest RAM alias comparisons. Historical source recovery helper added.

- **M94:** [Quest sector buffer ownership](milestones/m94-quest-buffer.md). 128 cache/retry/cancellation combinations tested; changed staging buffers trigger fresh reads and stale output is rejected.

- **M93:** [CCC dialogue reward integrity](milestones/m93-reward.md). 768 synthetic transactions tested; 160 invalid transactions rejected. Existing collected flags preserved, repeated Give events suppressed.

- **M92:** [Ripto combat-state integrity](milestones/m92-boss.md). 256 simulated victories, 152,562 ticks, 12,288 accepted hits; invalid state and flag-index safeguards.

- **M91:** [Dragonfly flight movement optimization](milestones/m91-flight.md). 131,072 equivalent fixture movement steps, 19,974 arrivals; 73.1% fewer division operations in the tested workload.

- **M90:** [Portal and progression integrity](milestones/m90-portal-integrity.md). 1,440 ordered transition request pairs, 1,111 gate/count cases, 4,097 CRC lengths and 332 interrupted-save cases passed.

- **M89:** [CD streaming physical RAM ownership](milestones/m89-cd-ram.md). 13,824 cross-channel alias cases tested; 8,640 conflicts blocked, normal scheduler and MIPS-I object compilation passed.

- **M88:** [NPC pose-cache optimization](milestones/m88-pose-cache.md). 124,416 cold/warm synthetic blend cases passed with unchanged decoded values; 11.82% fewer cold-case decompressions across the exhaustive test.
- **M87:** [Save journal optimization](milestones/m87-save-io.md). 1,662 to 998 mock frame reads per save; all 332 interrupted-write positions preserve the previous committed state in the test.
- Earlier milestones: [progress report](PROGRESS.md), [asset restoration notes](ASSET_RESTORATION.md), [history](milestones/history).
- Active branch: [classic-v0.75](https://github.com/Dynamon91/Enter-the-dragonfly-ps1-demake/tree/classic-v0.75). The branch name identifies the development lineage, not a new playable release.

## Campaign status

| Measure | Current evidence |
|---|---:|
| Source location containers available historically | 10/10 |
| Historical native location prototypes | 10/10 |
| Reward identities exercised across earlier milestones | 37/90 |
| Reward identities represented | 38/90 |
| Fully verified continuous locations | 0/10 |
| Native minigames completed and verified | 0/16 |
| Emulator / real hardware verification | Pending |

The 50.9% weighted estimate is unchanged: engine 76%, locations 48%, presentation 35%, verification 20%. It is not a verified playable completion percentage. Prior source evidence includes 13 decoded flight paths, 233 locator points and a three-form Ripto combat prototype. The original portal scripts, remaining rewards and quests, complete minigames, cinematics, original audio and permanent memory-card integration remain incomplete.

## Historical development preview

![v0.37 decoded character poses and memory comparison](docs/screenshots/v0.37.png)

*Historical host C-decoded pose data and source-derived reference rasterization, not an emulator screenshot or M88 preview.*

## Source and build requirements

This repository includes a linked developer-selector build path but is not a self-contained playable campaign. Run `python3 tools/build98.py out --diagnostic` to build a verified raw BIN/CUE containing only the resident selector, without gameplay volumes. Generated proprietary asset banks, complete build inputs, executables and disc images are not included. Use locally obtained source assets and a compatible MIPS-I toolchain to recover the complete native build. No new playable image was produced for M87–M98.

Reproduce the available checkpoint regressions and locate the historical native source archives:

```sh
python3 tools/regression95.py
python3 tools/recover_native95.py /path/to/downloads
```

Next priorities: recover the missing unified build inputs; integrate the save and animation changes into the native runtime; complete remaining source-driven gameplay, dialogue and audio across every location; verify continuous play on an emulator and real hardware.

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
