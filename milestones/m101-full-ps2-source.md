# M101 — Full PS2 source conversion

Source: supplied Definitive Edition 1.2.1 modified PS2 ISO, SHA256 1f2c3f69bc5eb0e7707651eef98339e4008646d9289bd8c55be2a2db9c789c05; not an authenticated retail disc. All 10 campaign and 16 minigame containers processed from the ISO, independently of older prototypes.

Whole disc: 103 files, 64 CNK containers, 24,324 records, 7,558 unique record hashes, 6,666 VAG record occurrences and 3,411 unique VAG payloads. 3,805 candidate GEOM records, 64 candidate PXT records, 12,676 unclassified, 1,113 empty.

Scene metadata: 20,233 selected shape entries, 15,603 named resource matches, 2,206 duplicate entries within scene exports, 2,424 unresolved. 3,237,049 vertices and 2,074,478 triangles across 26 local-coordinate exports; shared meshes repeated across containers. Collision: 83,036 polygon candidates, 118,847 triangles. All 26 source-to-export validation runs passed for vertices, UVs, material IDs, source offsets, index bounds and accounting. Collision scanner is heuristic, may yield false positives/spikes and lacks complete BSP traversal. Prefer shorter dedicated collision records over composite scene resources. World transforms, binding, animation, optimization and runtime collision are not validated. Audio indexed only, not integrated. No complete playable native disc; overall 50.9% historical estimate unchanged. 88.02% of selected shape entries matched or deduplicated, not project completion.

## Reproduce

Run with existing tools/cnk.py, tools/recover.py and tools/spyro_mesh.py and numpy installed, in a fresh output directory:
    python tools/audit101.py source.iso out/audit
    python tools/convert_collision101.py source.iso out/collision
    python tools/convert_mesh101.py source.iso out/collision/collision_manifest.json out/mesh
    python tools/validate101.py source.iso out

The source ISO and converted binary assets are not committed. Full local conversion package contains tools, source-reference manifests and candidate-geometry previews.
