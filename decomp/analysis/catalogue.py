"""Generate per-image function evidence tables from the checked-in listings."""
import csv
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent
NOTES = {
    ('resident', '80028074'): 'Scans a NUL-terminated format string, emits literal bytes and dispatches percent conversions.',
    ('resident', '80054ebc'): 'Script command dispatcher. Commands 0x37 and 0x38 select entries through the resident selector.',
    ('resident', '8005697c'): 'Handles selector 255, otherwise compares masked 11-bit IDs and requests a change on mismatch.',
    ('overlay_3', '8011e474'): 'Scrolls entries, updates their visible range and emits GPU packets.',
    ('overlay_4', '800cdefc'): 'Reset the cursor and zero all 1,100 character cells.',
    ('overlay_4', '800cdf38'): 'Scroll up one row by copying 24 rows forward and clearing the last 44 cells.',
    ('overlay_4', '800cdf88'): 'Start a new line at column zero, scrolling if already on row 24.',
    ('overlay_4', '800cdf90'): 'Interior entry eight bytes into the newline routine. Continues using incoming v0/v1 register values.',
    ('overlay_4', '800cdfdc'): 'Carriage return. Reset the column and preserve the row.',
    ('overlay_4', '800cdfec'): 'Move left one cell, wrapping to the previous row and clamping at the origin.',
    ('overlay_4', '800ce040'): 'Destructive backspace. Move left, print a space and move left again.',
    ('overlay_4', '800ce070'): 'Set cursor position, clamping column to 0..43 and row to 0..24.',
    ('overlay_4', '800ce0c0'): 'Dispatch terminal controls 1/2 (cursor mode), 8 (backspace), 10 (newline) and 13 (carriage return).',
    ('overlay_4', '800ce154'): 'Emit one byte, dispatch controls, wrap printable output and call the resident helper with 0x3F for nonzero input.',
    ('overlay_4', '800ce218'): 'Write a NUL-terminated byte string to the grid, interpreting embedded controls and wrapping lines.',
    ('overlay_4', '800ce2e4'): 'Build a purge message from an indexed name and category suffix, emit it and report whether the next name pointer is null.',
    ('overlay_4', '800ce498'): 'Print the indexed byte from the shared table at offset 0x948 if printable and reset the cursor animation counter.',
    ('overlay_4', '800ce4a0'): 'Interior entry eight bytes into the indexed-character routine. Requires the shared table base in v0.',
    ('overlay_4', '800ce554'): 'Draw the 44 by 25 grid with 6 by 16 glyphs and an optional blinking or cycling cursor.',
    ('overlay_4', '800ce808'): 'Interpret timed four-byte script records. Emit characters, strings or up to two purge messages per invocation of opcode 4; opcode zero reports completion.',
    ('overlay_4', '800ce9b4'): 'Select an eight-byte rectangle by the active buffer index and pass it to the resident MoveImage routine at 0x800A8500 with destination (704,0).',
    ('overlay_4', '800ce9f4'): 'Build transition primitives, including five textured strips, and switch the overlay to state 2 when their width collapses.',
    ('overlay_4', '800ced74'): 'Allocate overlay state and paired drawing buffers, reset the terminal and initialize five texture-page descriptors.',
    ('overlay_4', '800ceefc'): 'Per-frame state machine. Select drawing buffers, render the terminal, run the transition and login script, and signal completion in state 11.',
}
for index in sorted((ROOT.parent / 'jp-rev1/source').glob('*/functions.tsv')):
    rows = list(csv.DictReader(index.open(), delimiter='\t'))
    image = index.parent.name
    with (ROOT / (image + '.tsv')).open('w') as out:
        writer = csv.writer(out, delimiter='\t', lineterminator='\n')
        writer.writerow(('entry', 'symbol', 'listing:line', 'behavior_evidence', 'visible_calls', 'named_data_refs', 'catalogue_warning'))
        for filename in sorted({r['file'] for r in rows}):
            lines = (index.parent / filename).read_text().splitlines()
            group = sorted((r for r in rows if r['file'] == filename), key=lambda r: int(r['line']))
            for i, row in enumerate(group):
                start = int(row['line'])
                end = int(group[i+1]['line'])-1 if i+1 < len(group) else len(lines)
                code = re.sub(r'/\*.*?\*/', '', '\n'.join(lines[start-1:end]), flags=re.S)
                body = code.partition('{')[2]
                calls = sorted(set(re.findall(r'\b([A-Za-z_]\w*)\s*\(', body)) - {'if','switch','while','for','return','sizeof','do'})
                refs = sorted(set(re.findall(r'\b_?(?:DAT|PTR|s)_[A-Za-z0-9_]+', body)))
                features = [label for pattern,label in [(r'\bswitch\s*\(','switch dispatch'),(r'\b(?:do|while|for)\b','loop'),(r'\(\*[^()]*\)\s*\(','indirect call expression')] if re.search(pattern,body)]
                returns = re.findall(r'\breturn\s+((?:0x[0-9a-f]+|-?\d+|param_\d+))\s*;',body)
                if returns: features.append('visible returns ' + ', '.join(dict.fromkeys(returns)))
                named_calls = [c for c in calls if not c.startswith(('FUN_', 'func_0x', 'SUB', 'CONCAT', 'ZEXT', 'SEXT'))]
                if named_calls: features.append('invokes ' + ', '.join(named_calls))
                statements = body.strip().removesuffix('}').strip()
                if statements and len(statements) < 165 and statements.count(';') <= 3 and '{' not in statements:
                    features.append('body: ' + ' '.join(statements.split()))
                note = NOTES.get((image,row['entry']), ' / '.join(features) or 'Purpose unresolved')
                writer.writerow((row['entry'],row['symbol'],filename+':'+str(start),note,','.join(calls),','.join(refs),row['warnings']))
