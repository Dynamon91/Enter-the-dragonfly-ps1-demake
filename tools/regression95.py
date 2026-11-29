#!/usr/bin/env python3
"""Run portable checkpoint tests; fixtures are not production game banks."""
from pathlib import Path
import os, subprocess, tempfile
root = Path(__file__).resolve().parents[1]
cc = os.environ.get('CC', 'cc')
cases = [('test_save87', []), ('test_cd89', []), ('test_cd89', ['-DETD_B80_TEST_PSX_RAM']), ('test_transition90', []), ('test_flight91', []), ('test_boss92', []), ('test_reward93', []), ('test_quest94', []), ('test_progress95', []), ('test_quest_alias95', ['-DETD_B80_TEST_PSX_RAM'])]
with tempfile.TemporaryDirectory() as td:
    for index, (name, flags) in enumerate(cases):
        print(f'== {name} {" ".join(flags)} ==', flush=True)
        binary = Path(td) / str(index)
        subprocess.run([cc, '-std=c99', '-O2', '-g', '-fsanitize=undefined', '-fno-sanitize-recover=all', '-I'+str(root/'src'), '-I'+str(root/'tests/fixtures'), *flags, str(root/'tests'/f'{name}.c'), '-o', str(binary)], check=True)
        subprocess.run([str(binary)], check=True)
print(f'{len(cases)}/{len(cases)} checkpoint regression runs passed')
