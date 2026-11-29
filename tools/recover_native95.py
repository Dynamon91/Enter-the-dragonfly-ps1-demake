#!/usr/bin/env python3
"""Locate the historical full native source ZIPs by their recorded SHA-256."""
from pathlib import Path
import hashlib, sys, zipfile
EXPECTED = {
    'acb82586eb525584caaf7d47fc84ac924516e4f0f28d424eec12ffcc895fbe51': 'v0.75 unified campaign source',
    'e8fa46962bd8d3676a0634eed79970e1675e953dc85906a3b5b685f9ccfc97ed': 'M86 recovered Dojo source',
}
found = set()
seen = set()
for root in map(Path, sys.argv[1:] or ['.']):
    candidates = [root] if root.is_file() else root.rglob('*.zip')
    for path in candidates:
        path = path.resolve()
        if path in seen:
            continue
        seen.add(path)
        try:
            h = hashlib.sha256()
            with path.open('rb') as stream:
                for block in iter(lambda: stream.read(1024 * 1024), b''):
                    h.update(block)
            digest = h.hexdigest()
            if digest in EXPECTED:
                with zipfile.ZipFile(path) as archive:
                    bad = archive.testzip()
                if bad:
                    print(f'CORRUPT {path}: {bad}')
                    continue
                found.add(digest)
                print(f'VERIFIED {EXPECTED[digest]}: {path}')
        except (OSError, zipfile.BadZipFile, RuntimeError) as error:
            print(f'UNREADABLE {path}: {error}', file=sys.stderr)
for digest, label in EXPECTED.items():
    if digest not in found:
        print(f'MISSING {label}: SHA256 {digest}')
print(f'{len(found)}/{len(EXPECTED)} exact historical source archives recovered from {len(seen)} candidates')
raise SystemExit(0 if len(found) == len(EXPECTED) else 1)
