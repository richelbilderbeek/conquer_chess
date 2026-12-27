#!/usr/bin/env python3
"""Create the 'File sizes' page, `docs/file_sizes.md`.

The page shows how much storage the project takes,
as in requirements R4.20 and R31.

It measures, for the current commit:

- the size of the full repository, including its version history.
  This needs a clone with the full history (e.g. `fetch-depth: 0`)
- the size of a shallow copy of the repository, without version history
- the size of the files needed to build the executable

It reads `build/file_sizes/file_sizes.csv`, if present: the history
of the file sizes, as on the website. Without it, the history starts anew.

It writes the page, `docs/file_sizes.csv` (R31.5),
which gets a new row if a file size of the current commit
differs from the newest row, and `docs/file_sizes.png` (R31.6)

Usage, from the project root:

    python3 scripts/create_file_sizes_page.py
"""
import csv
import datetime
import pathlib
import shutil
import subprocess
import tempfile

PAGE = pathlib.Path('docs/file_sizes.md')
HISTORY = pathlib.Path('docs/file_sizes.csv')
PLOT = pathlib.Path('docs/file_sizes.png')
PREVIOUS_HISTORY = pathlib.Path('build/file_sizes/file_sizes.csv')
HISTORY_COLUMNS = [
    'Commit', 'Date', 'Full repository (MB)', 'Shallow copy (MB)', 'Build files (MB)', 'Commit message'
]
# The files and folders needed to build the executable
BUILD_FILES = [
    'src', 'include', 'resources', 'game.pro', 'game.pri', 'CMakeLists.txt', 'vcpkg.json'
]
BYTES_PER_MB = 1_000_000


def run(args, cwd=None):
    """Run a command and return its output."""
    return subprocess.run(args, capture_output=True, text=True, check=True, cwd=cwd).stdout.strip()


def get_folder_size(path):
    """Get the size of a file or folder, in bytes."""
    path = pathlib.Path(path)
    if path.is_file():
        return path.stat().st_size
    return sum(p.stat().st_size for p in path.rglob('*') if p.is_file() and not p.is_symlink())


def get_full_repository_size():
    """Get the size of the full repository, including version history, in bytes."""
    git_dir = pathlib.Path(run(['git', 'rev-parse', '--git-common-dir']))
    tracked = run(['git', 'ls-files', '-z']).split('\0')
    files_size = sum(pathlib.Path(f).stat().st_size for f in tracked if f and pathlib.Path(f).is_file())
    return get_folder_size(git_dir) + files_size


def get_shallow_copy_size():
    """Get the size of a shallow copy of the repository, without version history, in bytes."""
    folder = pathlib.Path(tempfile.mkdtemp())
    try:
        target = folder / 'repo'
        run(['git', 'clone', '--quiet', '--depth', '1', f'file://{pathlib.Path.cwd()}', str(target)])
        return get_folder_size(target)
    finally:
        shutil.rmtree(folder)


def get_build_files_size():
    """Get the size of the files needed to build the executable, in bytes."""
    tracked = run(['git', 'ls-files', '-z', '--'] + BUILD_FILES).split('\0')
    return sum(pathlib.Path(f).stat().st_size for f in tracked if f and pathlib.Path(f).is_file())


def to_mb(n_bytes):
    """Convert bytes to megabytes, as text."""
    return f'{n_bytes / BYTES_PER_MB:.2f}'


def read_history():
    """Read the history of the file sizes, as a list of rows."""
    if PREVIOUS_HISTORY.exists():
        with PREVIOUS_HISTORY.open(encoding='utf-8', newline='') as file:
            reader = csv.DictReader(file)
            if reader.fieldnames == HISTORY_COLUMNS:
                return list(reader)
    return []


def update_history(sizes):
    """Add the current commit to the history, if it changed a file size (R31.5)."""
    rows = read_history()
    commit = run(['git', 'rev-parse', 'HEAD'])
    date = run(['git', 'log', '-1', '--format=%cs'])
    message = run(['git', 'log', '-1', '--format=%s'])
    row = {
        'Commit': commit,
        'Date': date,
        'Full repository (MB)': to_mb(sizes['full']),
        'Shallow copy (MB)': to_mb(sizes['shallow']),
        'Build files (MB)': to_mb(sizes['build']),
        'Commit message': message,
    }
    columns = ['Full repository (MB)', 'Shallow copy (MB)', 'Build files (MB)']
    if not rows or (rows[-1]['Commit'] != commit and any(rows[-1][c] != row[c] for c in columns)):
        rows.append(row)
    with HISTORY.open('w', encoding='utf-8', newline='') as f:
        writer = csv.DictWriter(f, fieldnames=HISTORY_COLUMNS)
        writer.writeheader()
        writer.writerows(rows)
    return rows


def create_plot(rows):
    """Show the file sizes as a time plot (R31.6)."""
    import matplotlib  # pylint: disable=import-outside-toplevel
    matplotlib.use('Agg')
    import matplotlib.pyplot as plt  # pylint: disable=import-outside-toplevel
    dates = [datetime.date.fromisoformat(r['Date']) for r in rows]
    fig, ax = plt.subplots(figsize=(8, 4))
    for column in ['Full repository (MB)', 'Shallow copy (MB)', 'Build files (MB)']:
        ax.plot(dates, [float(r[column]) for r in rows], marker='o', label=column.replace(' (MB)', ''))
    ax.set_ylabel('Size (MB)')
    ax.set_ylim(bottom=0)
    ax.legend()
    fig.autofmt_xdate()
    fig.tight_layout()
    fig.savefig(PLOT)
    plt.close(fig)


def create_page(sizes, rows):
    """Create the 'File sizes' page (R31)."""
    newest = rows[-1]
    lines = [
        '# File sizes',
        '',
        'This page shows how much storage Conquer Chess takes,',
        'as in [the requirements of this page](requirements.md#r31-file-sizes).',
        '',
        '## Current version',
        '',
        f'For commit `{newest["Commit"][:7]}`:',
        '',
        'Part                                     | Size (MB)',
        '-----------------------------------------|----------',
        f'Full repository, with version history    | {to_mb(sizes["full"])}',
        f'Shallow copy, without version history    | {to_mb(sizes["shallow"])}',
        f'Files needed to build the executable     | {to_mb(sizes["build"])}',
        '',
        '## History',
        '',
        '[![The file sizes over time](file_sizes.png)](file_sizes.png)',
        '',
        'The commits that changed the file sizes are in',
        '[`docs/file_sizes.csv`](file_sizes.csv).',
        '',
    ]
    PAGE.write_text('\n'.join(lines), encoding='utf-8')


def main():
    """Measure the file sizes and create the page."""
    sizes = {
        'full': get_full_repository_size(),
        'shallow': get_shallow_copy_size(),
        'build': get_build_files_size(),
    }
    rows = update_history(sizes)
    create_plot(rows)
    create_page(sizes, rows)


if __name__ == '__main__':
    main()
