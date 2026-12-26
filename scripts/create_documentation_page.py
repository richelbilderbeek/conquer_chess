#!/usr/bin/env python3
"""Create the 'Documentation' page, `docs/documentation.md`.

The page shows the class diagrams of the code and lists all classes and
files, each linking to its Doxygen documentation,
as in requirements R26.1, R26.2 and R26.4.

It reads the XML that Doxygen creates, so run Doxygen first:

    ./scripts/create_documentation.sh

Usage, from the project root:

    python3 scripts/create_documentation_page.py
"""
import collections
import pathlib
import re
import subprocess
import sys
import xml.etree.ElementTree as ET

XML_DIR = pathlib.Path('build/doxygen/xml')
PAGE = pathlib.Path('docs/documentation.md')
DOXYGEN_URL = 'https://richelbilderbeek.github.io/conquer_chess/doxygen/'


def read_compounds():
    """Read the classes and files from the Doxygen index."""
    index = ET.parse(XML_DIR / 'index.xml').getroot()
    classes, files = {}, {}
    for c in index.findall('compound'):
        name = c.findtext('name')
        if c.get('kind') in ('class', 'struct'):
            classes[c.get('refid')] = name
        elif c.get('kind') == 'file' and name.endswith(('.cpp', '.h')):
            files[c.get('refid')] = name
    return classes, files


def read_relations(classes):
    """Read the relations between the classes.

    Returns a list of (from, to, kind), where kind is 'derives' (from derives from to)
    or 'has' (from has a member of type to)
    """
    relations = set()
    for refid in classes:
        root = ET.parse(XML_DIR / f'{refid}.xml').getroot()
        compound = root.find('compounddef')
        for base in compound.findall('basecompoundref'):
            if base.get('refid') in classes:
                relations.add((refid, base.get('refid'), 'derives'))
        for member in compound.iter('memberdef'):
            if member.get('kind') != 'variable' or member.get('static') == 'yes':
                continue
            type_element = member.find('type')
            if type_element is None:
                continue
            for ref in type_element.iter('ref'):
                other = ref.get('refid')
                if other in classes and other != refid:
                    relations.add((refid, other, 'has'))
    return sorted(relations)


def find_groups(classes, relations):
    """Find the groups of related classes, largest group first."""
    parent = {c: c for c in classes}

    def find(c):
        while parent[c] != c:
            parent[c] = parent[parent[c]]
            c = parent[c]
        return c

    for a, b, _ in relations:
        parent[find(a)] = find(b)
    groups = collections.defaultdict(list)
    for c in classes:
        groups[find(c)].append(c)
    return sorted(
        (sorted(g, key=lambda c: classes[c]) for g in groups.values() if len(g) > 1),
        key=lambda g: (-len(g), classes[g[0]])
    )


def create_diagram(group, classes, relations):
    """Create the class diagram of a group as inline SVG, using Graphviz."""
    members = set(group)
    lines = [
        'digraph G {',
        '  rankdir=BT;',
        '  node [shape=box, style=filled, fillcolor="#f5f5f5", fontname="Lato", fontsize=11, target="_top"];',
        '  edge [fontname="Lato", fontsize=9];',
    ]
    for c in group:
        lines.append(f'  "{c}" [label="{classes[c]}", URL="{DOXYGEN_URL}{c}.html", tooltip="{classes[c]}"];')
    for a, b, kind in relations:
        if a in members and b in members:
            if kind == 'derives':
                lines.append(f'  "{a}" -> "{b}" [arrowhead=empty];')
            else:
                lines.append(f'  "{b}" -> "{a}" [arrowhead=diamond, style=dashed];')
    lines.append('}')
    svg = subprocess.run(
        ['dot', '-Tsvg'], input='\n'.join(lines), capture_output=True, text=True, check=True
    ).stdout
    svg = svg[svg.index('<svg'):]
    svg = re.sub(r'<!--.*?-->', '', svg, flags=re.S)
    svg = re.sub(r'<svg width="[^"]*" height="[^"]*"', '<svg style="max-width: 100%; height: auto;"', svg, count=1)
    # Markdown ends an HTML block at an empty line
    return '\n'.join(line for line in svg.split('\n') if line.strip())


def main():
    if not XML_DIR.is_dir():
        sys.exit(f'Cannot find {XML_DIR}. Run ./scripts/create_documentation.sh first')
    classes, files = read_compounds()
    relations = read_relations(classes)
    groups = find_groups(classes, relations)
    out = [
        '<!-- markdownlint-disable MD013 MD033 -->',
        '<!-- This page is created by scripts/create_documentation_page.py: do not edit it -->',
        '',
        '# Documentation',
        '',
        'This is the documentation of the C++ code of Conquer Chess,',
        f'created by [Doxygen](https://www.doxygen.nl) at every change of the code:',
        '',
        f'- [All classes]({DOXYGEN_URL}annotated.html)',
        f'- [All files]({DOXYGEN_URL}files.html)',
        f'- [All free functions]({DOXYGEN_URL}globals_func.html)',
        f'- [All member functions]({DOXYGEN_URL}functions_func.html)',
        f'- [All requirements that the tests make come true]({DOXYGEN_URL}requirements.html) (R2.10)',
        '',
        '## Class diagrams',
        '',
        'There is one class diagram for every group of related classes.',
        'An arrow with an open head goes from a class to the class it derives from.',
        'A dashed arrow with a diamond head goes from a class to the class that has it as a member.',
        'Click on a class to see its documentation.',
        'Classes that are not related to another class are only in the list of classes below.',
        '',
    ]
    for i, group in enumerate(groups, 1):
        names = ', '.join(f'`{classes[c]}`' for c in group[:3]) + (f' and {len(group) - 3} more' if len(group) > 3 else '')
        out += [f'### Group {i}: {names}', '', create_diagram(group, classes, relations), '']
    out += ['## Classes', '']
    for refid, name in sorted(classes.items(), key=lambda x: x[1]):
        out.append(f'- [`{name}`]({DOXYGEN_URL}{refid}.html)')
    out += ['', '## Files', '']
    for refid, name in sorted(files.items(), key=lambda x: x[1]):
        out.append(f'- [`{name}`]({DOXYGEN_URL}{refid}.html)')
    PAGE.write_text('\n'.join(out) + '\n', encoding='utf-8')
    print(f'Created {PAGE}: {len(classes)} classes in {len(groups)} groups, {len(files)} files')


main()
