# M103 — Collision triangulation and full-disc consistency

Replace unconditional fan triangulation in a new version of the source collision candidate scanner with checked ear clipping. Retains source vertices, winding, polygon offsets and flags. Rejects non-planar, duplicate, crossing, degenerate or ambiguous polygons, logs rejected candidate offsets and reasons. Does not decode the source BSP; strict normalized plane tolerance may quarantine legitimate curved or noisy faces. The earlier converter and manifests remain intact. Run the new converter against the original ISO before comparing visual results.

Executed: 480 seeded convex/concave polygons (3–32 vertices, randomized 3D rotation/translation, both windings) compared against independent vector-area calculation; fixed concave and collinear examples plus 7 malformed inputs. Synthetic scanner integration produced six triangles from a concave eight-vertex candidate with flags, offsets and vertices preserved. Existing M95 UBSan suite 10/10 passed. Reconciled actual M101 saved metadata: all 26 scene manifests, 24,324 CNK records, 15,603 matched mesh resources, 2,074,478 render triangles, 118,847 collision triangles and 6,666 audio references. These are historical manifest counts, not updated geometry results. M24 (3760 sectors) and M29 (5477 sectors) recovered gameplay BINs passed full raw sector regeneration and comparison (9237 sectors). No emulator executed.

M102 texture previews exist in current workspace; source code and binary banks not available for independent rerun and were not committed. PS2 ISO and M101 generated NPZs not mounted in current turn. No full-disc re-extraction or new playable campaign build. No change to historical 50.9% estimate. 

Reproduce:
    PYTHONPATH=tools python tests/test_collision103.py
    python tools/audit103.py /path/to/extracted/m101
    python tools/convert_collision103.py source.iso new_collision
