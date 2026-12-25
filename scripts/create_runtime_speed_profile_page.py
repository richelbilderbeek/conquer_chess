#!/usr/bin/env python3
"""Create the 'Run-time speed profile' page, `docs/runtime_speed_profile.md`.

The page shows where the game spends its time while it is played,
as in requirements R4.4 and R5.

It reads:

- `build/profile/frames.txt`: the output of `./conquer_chess --profile`
  of a release build
- `build/profile/gprof.log`: the output of `gprof conquer_chess`

Usage, from the project root:

    ./scripts/create_runtime_speed_profile.sh

or, if the files above already exist:

    python3 scripts/create_runtime_speed_profile_page.py
"""
import pathlib
import re
import subprocess
import sys

PROFILE_DIR = pathlib.Path('build/profile')
PAGE = pathlib.Path('docs/runtime_speed_profile.md')
N_FUNCTIONS = 20


def read_frame_durations(text):
    """Read the average, median and slowest frame durations, in milliseconds."""
    durations = {}
    for kind in ('Average', 'Median', 'Slowest'):
        m = re.search(rf'^{kind} frame \(ms\): (\S+)$', text, re.M)
        if m is None:
            sys.exit(f'Cannot find the {kind.lower()} frame duration')
        durations[kind] = float(m[1])
    return durations


def read_flat_profile(text):
    """Read the functions that take the most time from the gprof flat profile.

    Returns a list of (percentage of time, self seconds, calls, function name)
    """
    rows = []
    in_profile = False
    for line in text.split('\n'):
        if line.strip().startswith('time   seconds   seconds'):
            in_profile = True
            continue
        if in_profile:
            if not line.strip():
                break
            parts = line.split(None, 6)
            if len(parts) == 7:
                rows.append((parts[0], parts[2], parts[3], parts[6]))
            elif len(parts) >= 4:
                rows.append((parts[0], parts[2], '', line.split(None, 3)[3]))
    return rows[:N_FUNCTIONS]


def create_call_graph(gprof_log):
    """Create a call graph as inline SVG, with gprof2dot and Graphviz."""
    dot = subprocess.run(
        ['gprof2dot', '--format=prof', '--node-thres=2', '--edge-thres=1', '--strip', str(gprof_log)],
        capture_output=True, text=True, check=True
    ).stdout
    svg = subprocess.run(['dot', '-Tsvg'], input=dot, capture_output=True, text=True, check=True).stdout
    svg = svg[svg.index('<svg'):]
    svg = re.sub(r'<!--.*?-->', '', svg, flags=re.S)
    svg = re.sub(r'<svg width="[^"]*" height="[^"]*"', '<svg style="max-width: 100%; height: auto;"', svg, count=1)
    return '\n'.join(line for line in svg.split('\n') if line.strip())


def escape(text):
    return text.replace('|', '\\|')


def main():
    frames_file, gprof_log = PROFILE_DIR / 'frames.txt', PROFILE_DIR / 'gprof.log'
    for f in (frames_file, gprof_log):
        if not f.exists():
            sys.exit(f'Cannot find {f}. Run ./scripts/create_runtime_speed_profile.sh first')
    durations = read_frame_durations(frames_file.read_text(encoding='utf-8'))
    functions = read_flat_profile(gprof_log.read_text(encoding='utf-8'))
    out = [
        '<!-- markdownlint-disable MD013 MD033 -->',
        '<!-- This page is created by scripts/create_runtime_speed_profile_page.py: do not edit it -->',
        '',
        '# Run-time speed profile',
        '',
        'This page shows where the game spends its time while it is played.',
        'It is created by the script that builds the website,',
        'which plays a random game of 8123 frames with a release build of the game,',
        'without graphics.',
        '',
        '## How long a frame takes',
        '',
        '| Frame   | Time (ms) |',
        '|---------|-----------|',
        f'| Average | {durations["Average"]:.4f} |',
        f'| Median  | {durations["Median"]:.4f} |',
        f'| Slowest | {durations["Slowest"]:.4f} |',
        '',
        '## Where the time is spent',
        '',
        f'These are the {N_FUNCTIONS} functions in which the game spends the most time,',
        'as measured by [gprof](https://sourceware.org/binutils/docs/gprof/):',
        '',
        '| % time | Self (s) | Calls | Function |',
        '|--------|----------|-------|----------|',
    ]
    for percentage, seconds, calls, name in functions:
        out.append(f'| {percentage} | {seconds} | {calls} | `{escape(name)}` |')
    out += [
        '',
        '## Call graph',
        '',
        'This call graph shows the functions that take at least 2% of the time,',
        'as created by [gprof2dot](https://github.com/jrfonseca/gprof2dot).',
        'Each function shows the percentage of time spent in it and in the functions it calls,',
        'the percentage of time spent in itself (in brackets) and how often it is called.',
        '',
        create_call_graph(gprof_log),
        '',
    ]
    PAGE.write_text('\n'.join(out) + '\n', encoding='utf-8')
    print(f'Created {PAGE}')


main()
