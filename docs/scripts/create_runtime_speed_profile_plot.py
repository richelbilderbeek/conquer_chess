#!/usr/bin/env python3
"""Create the plot of the run-time speed history, as in requirement R5.6.

It reads `docs/runtime_speed_profiles.csv`, which has one row per commit
that changed the run-time speed (R5.4), from the oldest to the newest commit,
and creates `docs/runtime_speed_profiles.png`.

Usage, from the project root:

    python3 docs/scripts/create_runtime_speed_profile_plot.py
"""
import csv
import pathlib

import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt  # noqa: E402

CSV_FILE = pathlib.Path('docs/runtime_speed_profiles.csv')
PLOT_FILE = pathlib.Path('docs/runtime_speed_profiles.png')
# The maximum time the calculation of a frame can take,
# at 60 frames per second (R9.17), in milliseconds (R5.8)
MAX_FRAME_TIME = 1000.0 / 60.0
COLUMNS = {
    'Average frame (ms)': '#1f77b4',
    'Median frame (ms)': '#2ca02c',
    'Slowest frame (ms)': '#d62728',
}


def main():
    with CSV_FILE.open(encoding='utf-8', newline='') as f:
        rows = list(csv.DictReader(f))
    fig, ax = plt.subplots(figsize=(8, 4))
    x = list(range(1, len(rows) + 1))
    for column, color in COLUMNS.items():
        ax.plot(x, [float(r[column]) for r in rows], marker='o', color=color, label=column.replace(' (ms)', ''))
    # Each commit is a timepoint, the commit numbers are not shown
    ax.set_xticks([])
    ax.set_xlabel('Commits that changed the run-time speed, from old to new')
    ax.set_ylabel('Time (ms)')
    # R5.8: the vertical axis goes up to the maximum time a frame can take,
    # shown as a horizontal dashed line
    highest = max([MAX_FRAME_TIME] + [float(r[c]) for r in rows for c in COLUMNS])
    ax.axhline(MAX_FRAME_TIME, color='black', linestyle='--', label='Maximum (60 frames per second)')
    ax.set_ylim(bottom=0, top=1.05 * highest)
    ax.legend()
    fig.tight_layout()
    fig.savefig(PLOT_FILE, dpi=100)
    print(f'Created {PLOT_FILE}')


main()
