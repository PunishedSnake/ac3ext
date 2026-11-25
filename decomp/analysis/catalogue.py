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
    ('overlay_4', '800ce2e4'): 'Builds purge messages from an indexed name and suffix, then emits characters and handles control bytes.',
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
