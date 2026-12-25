#!/usr/bin/env python3
"""Doxygen input filter that shows which requirements a test makes come true.

As in requirement R2.10, every test that makes a requirement come true
mentions the ID of that requirement (such as `R2.4` or `F3.7.3.3`)
in a comment. Doxygen does not show comments inside a function,
so this filter adds a `\\requirements` command, as defined in the Doxyfile,
to the documentation of each test function, listing the requirements
mentioned in its body, each linking to the 'Requirements' page.
Doxygen collects these in a page called 'Requirements'.

The command is added on the line of the function itself,
so that the line numbers stay the same.

Usage, as Doxygen does:

    python3 scripts/add_requirements_to_doxygen.py src/race.cpp
"""
import pathlib
import re
import sys

REQUIREMENTS_URL = 'https://richelbilderbeek.github.io/conquer_chess/requirements/'
REQUIREMENTS_PAGE = pathlib.Path(__file__).resolve().parent.parent / 'docs' / 'requirements.md'

# A requirement ID, such as R2.4, F3.7.3.3, F1.2.CC.8 or FA.4.2
ID_RE = re.compile(r'(?<![\w.])((?:R\d+|F(?:\d+|[A-D]|I{1,3}))(?:\.(?:\d+|CC))+)(?![\w])')
TEST_FUNCTION_RE = re.compile(r'^void (test_\w*)\(\)')


def read_section_anchors():
    """Map each section prefix, such as 'R2' or 'F4', to the anchor of its section."""
    anchors = {}
    if not REQUIREMENTS_PAGE.exists():
        return anchors
    for line in REQUIREMENTS_PAGE.read_text(encoding='utf-8').split('\n'):
        m = re.match(r'^### ((?:R|F)[0-9A-DI]+)\. (.*)$', line)
        if m:
            title = f'{m[1]} {m[2]}'.lower()
            anchors[m[1]] = re.sub(r'[^a-z0-9 -]', '', title).replace(' ', '-')
    return anchors


def find_requirement_ids(lines):
    """Collect the requirement IDs mentioned in the comments of some lines, in order of appearance."""
    ids = []
    for line in lines:
        comment = line[line.index('//'):] if '//' in line else ''
        for requirement_id in ID_RE.findall(comment):
            if requirement_id not in ids:
                ids.append(requirement_id)
    return ids


def create_command(ids, anchors):
    links = []
    for requirement_id in ids:
        anchor = anchors.get(requirement_id.split('.')[0], '')
        links.append(f'<a href="{REQUIREMENTS_URL}#{anchor}">{requirement_id}</a>')
    return '/** \\requirements ' + ', '.join(links) + ' */ '


def add_requirements(text, anchors):
    lines = text.split('\n')
    for i, line in enumerate(lines):
        if not TEST_FUNCTION_RE.match(line):
            continue
        # The body ends at the first closing brace at the start of a line
        end = next((j for j in range(i + 1, len(lines)) if lines[j].startswith('}')), len(lines))
        ids = find_requirement_ids(lines[i + 1:end])
        if ids:
            lines[i] = create_command(ids, anchors) + line
    return '\n'.join(lines)


def main():
    path = pathlib.Path(sys.argv[1])
    text = path.read_text(encoding='utf-8', errors='replace')
    if path.suffix == '.cpp':
        text = add_requirements(text, read_section_anchors())
    sys.stdout.write(text)


main()
