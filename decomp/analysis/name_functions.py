"""Produce a variant-aware name map. Run with Python 3 from any directory."""
import csv
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SOURCE = ROOT.parent / 'jp-rev1/source'
NAMES = {
    'resident': dict(zip(
        '80028074 80054ebc 8005697c 800a8318 800a8440 800a8500 800a85c0 800a8688 800a87f8 800a88b8 800aa6fc 800aa8e0 800ab0a4'.split(),
        'format_and_emit script_dispatch select_entry_by_id ClearImage LoadImage MoveImage ClearOTag ClearOTagR PutDrawEnv DrawOTagEnv check_gpu_timeout LoadImage2 parse_tim_blocks'.split())),
    'overlay_3': {'8011e474': 'scroll_and_draw_visible_entries'},
    'overlay_4': dict(zip(
        '800cdefc 800cdf38 800cdf88 800cdf90 800cdfdc 800cdfec 800ce040 800ce070 800ce0c0 800ce154 800ce218 800ce2e4 800ce498 800ce4a0 800ce554 800ce808 800ce9b4 800ce9f4 800ced74 800ceefc'.split(),
        'terminal_clear terminal_scroll_up terminal_newline terminal_newline_tail terminal_carriage_return terminal_move_left terminal_backspace terminal_set_cursor terminal_control terminal_emit_byte terminal_write_string terminal_emit_purge_message terminal_emit_indexed_byte terminal_emit_indexed_byte_tail terminal_draw terminal_script_step terminal_copy_vram_rect terminal_draw_transition terminal_init terminal_update'.split())),
}

def read(path):
    with path.open() as stream:
        return list(csv.DictReader(stream, delimiter='\t'))

changed = {(r['image'], r['function_entry']) for r in read(ROOT.parent / 'lwt-en-v1.1/changed-words.tsv')}
groups = defaultdict(list)
entries = []
for table in sorted(SOURCE.glob('*/functions.tsv')):
    for row in read(table):
        image, address = table.parent.name, row['entry']
        ranges = [tuple(int(v, 16) for v in span.split('-')) for span in row['byte_ranges_end_exclusive'].split(',')]
        # Compare all covered bytes and their relative layout across images.
        key = (row['sha256_of_ranges'], tuple((a-ranges[0][0], b-a) for a,b in ranges))
        symbol = row['symbol']
        name = NAMES.get(image, {}).get(address)
        if name:
            basis = 'reviewed listing'
        elif symbol.isidentifier() and not symbol.startswith(('FUN_', 'LAB_', 'func_', 'sub_', 'fragment_', 'thunk_FUN_')):
            name, basis = symbol, 'existing catalogue symbol'
        else:
            basis = 'unresolved'
        if name:
            groups[key].append((image, name))
        entries.append((image, address, name, basis, key))

with (ROOT / 'function_names.tsv').open('w') as stream:
    out = csv.writer(stream, delimiter='\t', lineterminator='\n')
    out.writerow(('image','address','proposed_name','basis','LWT_function_bytes'))
    for image, address, name, basis, key in entries:
        peers = groups[key]
        if not name and sum(size for _, size in key[1]) >= 32 and len({n for _, n in peers}) == 1:
            name = peers[0][1]
            basis = 'candidate: identical code bytes to ' + peers[0][0]
        out.writerow((image,address,name or '',basis,'modified' if (image,address) in changed else 'same'))
    out.writerow(('resident','80025178','lwt_select_entry_with_state_override','reviewed replacement','LWT only'))
