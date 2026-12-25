#!/usr/bin/env python3
"""Check that changes to the AI communication files only add lines at the bottom.

This checks requirements R8.3 and R8.5: in an AI communication file,
lines may only be added at the bottom, and no file may be removed.

Usage, from the project root:

    python3 scripts/check_ai_communication.py [base commit]

The base commit is what the changes are compared to, default 'origin/main'.
Only the AI communication files, named YYYYMMDD.md, are checked:
the README.md with the rules can be changed.
"""
import re
import subprocess
import sys

FOLDER = 'docs/ai_communication/'


def git(*args):
    return subprocess.run(['git', *args], capture_output=True, text=True, check=True).stdout


def main():
    base = sys.argv[1] if len(sys.argv) > 1 else 'origin/main'
    changes = git('diff', '--name-status', base, 'HEAD', '--', FOLDER).split('\n')
    problems = []
    for change in filter(None, changes):
        status, path = change.split('\t')[0], change.split('\t')[1]
        # Only the AI communication files, named YYYYMMDD.md, not the README
        if not re.search(r'/\d{8}\.md$', path):
            continue
        if status.startswith('A'):
            continue
        if status.startswith('D') or status.startswith('R'):
            problems.append(f'{path}: an AI communication file cannot be removed or renamed')
            continue
        old = git('show', f'{base}:{path}')
        new = git('show', f'HEAD:{path}')
        if not new.startswith(old.rstrip('\n')):
            problems.append(f'{path}: lines can only be added at the bottom')
    print('\n'.join(problems) if problems else 'The AI communication files only have lines added')
    sys.exit(1 if problems else 0)


main()
