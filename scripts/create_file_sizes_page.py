#!/usr/bin/env python3
"""Create the 'File sizes' page, `docs/file_sizes.md`.

The page shows how much storage the project takes,
as in requirements R4.20 and R31.

It measures, for a commit:

- the size of the full repository, including its version history up to that commit
- the size of a shallow copy of the repository, without version history
- the size of the files needed to build the executable

Each size is measured by copying the repository, up to that commit, into
a temporary folder. This needs a clone with the full history
(e.g. `fetch-depth: 0`).

The history of the file sizes is the combination of
`docs/file_sizes.csv` and `build/file_sizes/file_sizes.csv`
(the history as on the website), if present.

It writes the page, `docs/file_sizes.csv` (R31.5),
which gets a new row if a file size of the current commit
differs from the newest row, and `docs/file_sizes.png` (R31.6)

Usage, from the project root:

    python3 scripts/create_file_sizes_page.py

To also add the commits that are tagged as a release:

    python3 scripts/create_file_sizes_page.py --releases
"""
import csv
import pathlib
import shutil
import subprocess
import sys
import tempfile

PAGE = pathlib.Path('docs/file_sizes.md')
HISTORY = pathlib.Path('docs/file_sizes.csv')
PLOT = pathlib.Path('docs/file_sizes.png')
WEBSITE_HISTORY = pathlib.Path('build/file_sizes/file_sizes.csv')
SIZE_COLUMNS = ['Full repository (MB)', 'Shallow copy (MB)', 'Build files (MB)']
HISTORY_COLUMNS = ['Commit', 'Date', 'Release'] + SIZE_COLUMNS + ['Commit message']
# The files and folders needed to build the executable.
# game.pro and game.pri were used until qmake was replaced by CMake (R2.13)
BUILD_FILES = [
    'src', 'include', 'resources', 'game.pro', 'game.pri', 'CMakeLists.txt', 'vcpkg.json'
]
BYTES_PER_MB = 1_000_000
# Allows to fetch a commit by its hash from this repository
UPLOAD_PACK = 'git -c uploadpack.allowAnySHA1InWant=true upload-pack'


def run(args, cwd=None):
    """Run a command and return its output."""
    return subprocess.run(args, capture_output=True, text=True, check=True, cwd=cwd).stdout.strip()


def get_folder_size(path):
    """Get the size of a folder, in bytes."""
    path = pathlib.Path(path)
    return sum(p.stat().st_size for p in path.rglob('*') if p.is_file() and not p.is_symlink())


def get_copy_size(commit, shallow):
    """Get the size of a copy of the repository up to a commit, in bytes.

    A shallow copy has no version history (R31.4)
    """
    folder = pathlib.Path(tempfile.mkdtemp())
    try:
        run(['git', 'init', '--quiet', str(folder)])
        depth = ['--depth', '1'] if shallow else []
        run(['git', 'fetch', '--quiet', '--no-tags', f'--upload-pack={UPLOAD_PACK}']
            + depth + [f'file://{pathlib.Path.cwd()}', commit], cwd=folder)
        run(['git', 'checkout', '--quiet', 'FETCH_HEAD'], cwd=folder)
        return get_folder_size(folder)
    finally:
        shutil.rmtree(folder)


def get_build_files_size(commit):
    """Get the size of the files needed to build the executable, in bytes."""
    lines = run(['git', 'ls-tree', '-r', '-l', commit, '--'] + BUILD_FILES).splitlines()
    # Each line is '<mode> blob <hash> <size>\t<path>'
    return sum(int(line.split('\t')[0].split()[3]) for line in lines if ' blob ' in line)


def to_mb(n_bytes):
    """Convert bytes to megabytes, as text."""
    return f'{n_bytes / BYTES_PER_MB:.2f}'


def measure(commit, release=''):
    """Measure the file sizes of a commit, as a row of the history (R31.4)."""
    commit = run(['git', 'rev-parse', f'{commit}^{{commit}}'])
    return {
        'Commit': commit,
        'Date': run(['git', 'log', '-1', '--format=%cI', commit]),
        'Release': release,
        'Full repository (MB)': to_mb(get_copy_size(commit, shallow=False)),
        'Shallow copy (MB)': to_mb(get_copy_size(commit, shallow=True)),
        'Build files (MB)': to_mb(get_build_files_size(commit)),
        'Commit message': run(['git', 'log', '-1', '--format=%s', commit]),
    }


def read_rows(path):
    """Read the rows of a history file, if it exists and has the right columns."""
    if not path.exists():
        return []
    with path.open(encoding='utf-8', newline='') as file:
        reader = csv.DictReader(file)
        if reader.fieldnames != HISTORY_COLUMNS:
            return []
        return list(reader)


def read_history():
    """Read the history of the file sizes, from the repository and the website."""
    rows = {}
    for row in read_rows(HISTORY) + read_rows(WEBSITE_HISTORY):
        if row['Commit'] in rows and not row['Release']:
            row['Release'] = rows[row['Commit']]['Release']
        rows[row['Commit']] = row
    return sorted(rows.values(), key=lambda r: r['Date'])


def get_releases():
    """Get the tags of the releases, such as 'v0.22', oldest first."""
    tags = run(['git', 'tag', '--list', 'v*', '--sort=creatordate']).splitlines()
    return [t for t in tags if t]


def update_history(add_releases):
    """Add the current commit, if it changed a file size, and the releases (R31.5)."""
    rows = read_history()
    known = {r['Commit'] for r in rows}
    if add_releases:
        for tag in get_releases():
            commit = run(['git', 'rev-parse', f'{tag}^{{commit}}'])
            if commit not in known:
                print(f'Measuring release {tag}', file=sys.stderr)
                rows.append(measure(commit, release=tag))
                known.add(commit)
    current = measure('HEAD')
    rows = sorted(rows, key=lambda r: r['Date'])
    if current['Commit'] not in known and (
        not rows or any(rows[-1][c] != current[c] for c in SIZE_COLUMNS)
    ):
        rows.append(current)
    rows = sorted(rows, key=lambda r: r['Date'])
    with HISTORY.open('w', encoding='utf-8', newline='') as file:
        writer = csv.DictWriter(file, fieldnames=HISTORY_COLUMNS)
        writer.writeheader()
        writer.writerows(rows)
    return rows, current


def create_plot(rows):
    """Show the file sizes per commit (R31.6).

    The horizontal axis does not show the commits.
    """
    import matplotlib  # pylint: disable=import-outside-toplevel
    matplotlib.use('Agg')
    import matplotlib.pyplot as plt  # pylint: disable=import-outside-toplevel
    xs = list(range(len(rows)))
    fig, ax = plt.subplots(figsize=(8, 4))
    for column in SIZE_COLUMNS:
        ax.plot(xs, [float(r[column]) for r in rows], marker='o', label=column.replace(' (MB)', ''))
    ax.set_xticks([])
    ax.set_xlabel('Commit')
    ax.set_ylabel('File size (Mb)')
    ax.set_ylim(bottom=0)
    ax.legend()
    fig.tight_layout()
    fig.savefig(PLOT)
    plt.close(fig)


def create_page(current):
    """Create the 'File sizes' page (R31)."""
    lines = [
        '# File sizes',
        '',
        'This page shows how much storage Conquer Chess takes,',
        'as in [the requirements of this page](requirements.md#r31-file-sizes).',
        '',
        '## Current version',
        '',
        f'For commit `{current["Commit"][:7]}`:',
        '',
        'Part                                     | Size (MB)',
        '-----------------------------------------|----------',
        f'Full repository, with version history    | {current["Full repository (MB)"]}',
        f'Shallow copy, without version history    | {current["Shallow copy (MB)"]}',
        f'Files needed to build the executable     | {current["Build files (MB)"]}',
        '',
        '## History',
        '',
        '[![The file sizes per commit](file_sizes.png)](file_sizes.png)',
        '',
        'The commits that changed the file sizes,',
        'and the commits that are tagged as a release, are in',
        '[`docs/file_sizes.csv`](file_sizes.csv).',
        '',
    ]
    PAGE.write_text('\n'.join(lines), encoding='utf-8')


def main():
    """Measure the file sizes and create the page."""
    rows, current = update_history(add_releases='--releases' in sys.argv)
    create_plot(rows)
    create_page(current)


if __name__ == '__main__':
    main()
