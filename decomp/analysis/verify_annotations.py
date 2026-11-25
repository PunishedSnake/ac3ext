"""Check the reading copies against their raw listings, by image and entry."""
import argparse
import csv
import re
from pathlib import Path

from annotate import HERE, MARK, TOKEN


def tokens(text):
    """Discard comments and spacing while preserving quoted strings and literals."""
    result = []
    pos = 0
    for match in TOKEN.finditer(text):
        result.extend(text[pos:match.start()].split())
        if not match[0].startswith(('/*', '//')):
            result.append(match[0])
        pos = match.end()
    result.extend(text[pos:].split())
    return result


def compare(original, annotated, alias, entry):
    before, after = tokens(original), tokens(annotated)
    if len(before) != len(after):
        raise ValueError(f'{entry}: token count changed')
    for old, new in zip(before, after):
        if old != new and not (old.isidentifier() and new.isidentifier()):
            raise ValueError(f'{entry}: {old!r} changed to {new!r}')
    if not re.search(r'\b'+re.escape(alias)+r'\s*\(', annotated):
        raise ValueError(f'{entry}: missing {alias}')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directory', type=Path)
    output = parser.parse_args().directory
    with (output/'symbols.tsv').open() as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    names = {(r['image'],r['entry']):r['alias'] for r in rows}
    if len(names) != len(rows):
        raise ValueError('duplicate image and entry in symbol index')
    seen = set()
    for path in (HERE.parent/'jp-rev1/source').glob('*/code_*.c'):
        image = path.parent.name
        raw = MARK.split(path.read_text())
        named = MARK.split((output/'jp'/image/path.name).read_text())
        if raw[1::2] != named[1::2]:
            raise ValueError(f'{path}: address markers differ')
        for addr, a, b in zip(raw[1::2], raw[2::2], named[2::2]):
            key = image, addr
            if key in seen:
                raise ValueError(f'duplicate entry {key}')
            compare(a,b,names[key],key)
            seen.add(key)
    for path in (HERE.parent/'lwt-en-v1.1/ghidra').glob('*/*.c'):
        key = path.parent.name, path.stem
        compare(path.read_text(),(output/'lwt'/key[0]/path.name).read_text(),names[key],key)
        seen.add(key)
    if seen != set(names):
        raise ValueError(f'unmatched index entries: {seen ^ set(names)}')
    print(f'Checked all {len(seen)} indexed image/address pairs and their listing tokens.')


if __name__ == '__main__':
    main()
