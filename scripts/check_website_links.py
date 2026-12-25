#!/usr/bin/env python3
"""Check, and optionally fix, the links on the website.

This checks the requirements:

- R4.10: Whenever a script is mentioned, its name is displayed in `monospace`
  and it always links to the underlying script
- R4.11: Every image on the website is a clickable link to that image
- R4.12: Every mention of a file of the repository, in `monospace`,
  links to that file

It also checks that every page in the navigation exists.

Usage, from the project root:

    python3 scripts/check_website_links.py        # Check
    python3 scripts/check_website_links.py --fix  # Fix

Files that are not checked:

- the AI communication files, as these can only be added to (R8.3)
- the 'Documentation' page, which is created by a script
"""
import collections
import pathlib
import re
import subprocess
import sys

REPO_URL = 'https://github.com/richelbilderbeek/conquer_chess/blob/main/'
SCRIPT_EXTENSIONS = ('.sh', '.py', '.R')
SKIPPED = ('docs/ai_communication/', 'docs/documentation.md')

# A link, an image, or an image that is a link
LINK_RE = re.compile(r'\[!\[[^\]]*\]\([^)]*\)\]\([^)]*\)|!?\[[^\]]*\]\([^)]*\)|<https?://[^>]*>')
IMAGE_RE = re.compile(r'^!\[([^\]]*)\]\(([^)\s]*)([^)]*)\)$')
CODE_RE = re.compile(r'`([^`]+)`')
SCRIPT_RE = re.compile(r'(?<![\w/.`-])((?:\./)?(?:[\w-]+/)*[\w-]+(?:\.sh|\.py|\.R))(?![\w`])')


def get_repo_files():
    files = subprocess.run(['git', 'ls-files'], capture_output=True, text=True, check=True).stdout.split()
    files = [f for f in files if not f.startswith('docs/docs/')]
    basenames = collections.Counter(pathlib.PurePosixPath(f).name for f in files)
    return set(files), basenames


def resolve(text, files, basenames, all_files):
    """Return the repository path of a mentioned file, or None."""
    path = text.strip()
    if path.startswith('./'):
        path = path[2:]
    if path in files:
        return path
    if '/' not in path and basenames[path] == 1:
        return next(f for f in all_files if pathlib.PurePosixPath(f).name == path)
    return None


def fix_text(text, files, basenames, problems, where):
    """Fix a piece of text that is not a link."""
    def fix_code(m):
        path = resolve(m[1], files, basenames, files)
        if path is None:
            return m[0]
        problems.append(f'{where}: `{m[1]}` does not link to the file (R4.12)')
        return f'[`{m[1]}`]({REPO_URL}{path})'

    def fix_script(m):
        path = resolve(m[1], files, basenames, files)
        if path is None or not path.endswith(SCRIPT_EXTENSIONS):
            return m[0]
        problems.append(f'{where}: script {m[1]} is not in monospace with a link (R4.10)')
        return f'[`{m[1]}`]({REPO_URL}{path})'

    # Inline code is kept as is, except for linking file names
    parts = re.split(r'(`[^`]+`)', text)
    out = []
    for part in parts:
        if part.startswith('`') and part.endswith('`') and len(part) > 1:
            out.append(CODE_RE.sub(fix_code, part))
        else:
            out.append(SCRIPT_RE.sub(fix_script, part))
    return ''.join(out)


def fix_line(line, files, basenames, problems, where):
    out, last = [], 0
    for m in LINK_RE.finditer(line):
        out.append(fix_text(line[last:m.start()], files, basenames, problems, where))
        link = m[0]
        image = IMAGE_RE.match(link)
        if image:
            problems.append(f'{where}: image {image[2]} is not a link to itself (R4.11)')
            link = f'[{link}]({image[2]})'
        out.append(link)
        last = m.end()
    out.append(fix_text(line[last:], files, basenames, problems, where))
    return ''.join(out)


def process(path, files, basenames, problems):
    lines = path.read_text(encoding='utf-8').split('\n')
    in_fence = False
    for i, line in enumerate(lines):
        if line.strip().startswith(('```', '~~~')):
            in_fence = not in_fence
            continue
        if in_fence or line.lstrip().startswith('<'):
            continue
        lines[i] = fix_line(line, files, basenames, problems, f'{path}:{i + 1}')
    return '\n'.join(lines)


def check_navigation(problems):
    """Every page in the navigation of zensical.toml must exist."""
    for i, line in enumerate(pathlib.Path('zensical.toml').read_text(encoding='utf-8').split('\n')):
        m = re.search(r'=\s*"([^"]+\.md)"', line)
        if m and not (pathlib.Path('docs') / m[1]).exists():
            problems.append(f'zensical.toml:{i + 1}: page docs/{m[1]} does not exist')


def main():
    do_fix = '--fix' in sys.argv
    files, basenames = get_repo_files()
    pages = sorted(pathlib.Path('docs').rglob('*.md'))
    problems = []
    check_navigation(problems)
    for page in pages:
        if str(page).startswith(SKIPPED):
            continue
        n_before = len(problems)
        new = process(page, files, basenames, problems)
        if do_fix and len(problems) > n_before:
            page.write_text(new, encoding='utf-8')
    print('\n'.join(problems))
    if do_fix:
        print(f'Fixed {len(problems)} problems')
    elif problems:
        print(f'Found {len(problems)} problems. Tip: run python3 scripts/check_website_links.py --fix')
        sys.exit(1)
    else:
        print('All links are fine')


main()
