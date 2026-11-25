"""Render image-scoped reading copies of the JP and changed LWT listings."""
import argparse
import csv
import re
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
TOKEN = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|\b[A-Za-z_]\w*\b', re.S)
MARK = re.compile(r'^/\* ([0-9a-f]{8}) \*/$', re.M)
METHOD = re.compile(r'\bGame::(\w+)\s*\([^(){};]*\)\s*\{\s*cover\(0x([\da-fA-F]+)[uU]?\)')
NOTES = {
    ('loader','801233e8'): ('boot_from_cd', 'Sets up the CD drive, locates the executable, flushes the cache and hands off through Exec.'),
    ('loader','80123e14'): ('initialize_sound_bank', 'Configures sound volumes and tick mode, opens the VAB header and waits for the bank transfer.'),
    ('loader','801271a4'): ('pack_gpu_draw_offset', 'Packs two signed 11-bit drawing offsets into the GP0 E5h command word.'),
    ('resident','8002d3f4'): ('update_stream_face_display', 'Processes changed stream metadata before drawing face panels. The three display IDs still need a visual mapping.'),
    ('resident','80056234'): ('radio_schedule_cue', 'Scans the cue queue for a free slot and stores a cue index with its delay.'),
    ('resident','800565e8'): ('radio_begin_stream_cue', 'Starts a radio cue and updates the stream phase.'),
    ('resident','80056a54'): ('radio_queue_mission_stream', 'Indexes the mission stream list before queuing the selected cue.'),
    ('resident','80056778'): ('radio_step_timed_sequence', 'Advances timed events that control voice playback and display panels.'),
    ('resident','8004197c'): ('radio_close_panel', 'Resets the panel counter and selects animated or immediate closure.'),
    ('resident','800261a8'): ('main_start', 'Startup transfers control here after initializing the resident heap.'),
    ('resident','8005697c'): ('music_play_selector', 'Selector 255 cancels playback. Compare the low 11 stream-ID bits before restarting. Return the selector to the caller.'),
    ('resident','80025178'): ('lwt_music_play_selector', 'Command 0x37 uses this replacement. After the cancel check, state 30 (0x1e) forces selector 4 for lookup and return.'),
    ('resident','80054ebc'): ('script_dispatch', 'In LWT, command 0x37 uses the saved selector and the replacement handler. Command 0x38 still calls the original with an inline selector.'),
    ('resident','80041920'): ('radio_set_panel', 'Sets panel state, atlas index and screen coordinates for the subtitle display.'),
    ('resident','80057cc4'): ('movie_subtitles_loaded', 'Clears the pending flag after a movie subtitle resource request. The association with individual movies needs a playback trace.'),
    ('overlay_3','8011e474'): ('credits_scroll_and_draw', 'Scrolls the credits draw list. LWT extends the visibility threshold from -49 to -112.'),
}

def rows(path):
    with path.open() as stream:
        return list(csv.DictReader(stream, delimiter='\t'))

def upstream_index(root):
    found = defaultdict(set)
    for path in sorted(root.rglob('*.cpp')):
        for method, addr in METHOD.findall(path.read_text()):
            found[addr.lower()].add((method, path.relative_to(root).as_posix()))
    return found

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('upstream', type=Path, help='sal063 checkout at 31f7019b')
    parser.add_argument('output', type=Path, help='new output directory')
    args = parser.parse_args()
    data = HERE.parent
    source = data / 'jp-rev1/source'
    upstream = upstream_index(args.upstream / 'engine/sim/game')
    if not upstream:
        parser.error('no upstream address markers found')
    entries = rows(HERE / 'function_names.tsv')
    originals = {}
    evidence = {}
    for table in sorted(source.glob('*/functions.tsv')):
        image = table.parent.name
        originals.update({(image,r['entry']):r['symbol'] for r in rows(table)})
        evidence.update({(image,r['entry']):r['behavior_evidence'] for r in rows(HERE / (image+'.tsv'))})
    owners = defaultdict(set)
    for image, addr in originals:
        owners[addr].add(image)
    tokens = defaultdict(dict)
    records = {}
    for row in entries:
        image, addr = key = row['image'], row['address']
        candidates = sorted(upstream.get(addr, ()))
        # Known overlay method prefixes distinguish entries sharing a load address.
        prefix = {'overlay_1':('t1_','o1_'), 'overlay_2':('o2_',),
                  'overlay_3':('o3_',), 'overlay_4':('o4_',)}.get(image, ())
        scoped = {m for m,p in candidates if prefix and m.startswith(prefix)}
        methods = scoped or {m for m,p in candidates if not re.match(r'(?:o[1-4]|t1)_', m)}

        name, basis = row['proposed_name'], row['basis']
        note = evidence.get(key,'')
        if key in NOTES:
            name, note = NOTES[key]
            basis = 'reviewed'
        elif not name and len(methods) == 1 and (scoped or owners[addr] == {image}) and image != 'loader':
            name = next(iter(methods))
            basis = 'upstream candidate'
        if not name and 'body: ' in note:
            body = note.split('body: ',1)[1]
            match = re.fullmatch(r'return (0x[0-9a-f]+|[0-9]+|DAT_[0-9a-f]+|param_[0-9]+);', body)
            if match:
                name = 'return_'+match[1].lower()
            elif body == 'return;':
                name = 'empty_return'
            if name:
                basis = 'listing expression'
        if not name:
            name, basis = 'entry', 'unresolved'
        alias = f'{image}_{name}_{addr}'
        original = originals.get(key, 'FUN_'+addr)
        # Keep unambiguous SDK names intact so named call sites agree with definitions.
        if original.isidentifier() and not original.startswith(('FUN_', 'LAB_', 'thunk_FUN_')):
            alias = original
        if key == ('resident','800a7388'):
            original = alias = 'RotTransPers3'
            basis = 'existing listing symbol'
        tokens[image]['FUN_'+addr] = alias
        records[key] = (alias,basis,note,original,','.join(m+'@'+p for m,p in candidates))
    args.output.mkdir(parents=True,exist_ok=False)
    with (args.output/'symbols.tsv').open('w') as stream:
        writer = csv.writer(stream,delimiter='\t',lineterminator='\n')
        writer.writerow(('image','entry','alias','basis','comment','original','upstream_candidates'))
        for key, fields in records.items():
            writer.writerow((*key,*fields))
    def render(image, addr, body):
        alias,basis,note,original,_ = records[image,addr]
        mapping = {**tokens['resident'], **tokens[image]} if image.startswith('overlay') else tokens[image]
        # A named SDK symbol may occur at more than one entry. Rename its definition only.
        if original != alias and original != 'FUN_'+addr:
            body = re.sub(r'(?m)^(?![ \t])([^\n;{}]*?\b)'+re.escape(original)+r'(?=\s*\()',r'\g<1>'+alias,body,count=1)
        if image == 'resident' and addr in {'8005697c','80025178'}:
            mapping = {**mapping,'param_1':'selector','uVar1':'requested_stream','uVar2':'current_stream'}
        body = TOKEN.sub(lambda m:mapping.get(m[0],m[0]),body)
        return f'/* {basis}. {note.replace("*/","* /")} */\n'+body
    for path in sorted(source.glob('*/code_*.c')):
        image = path.parent.name
        parts = MARK.split(path.read_text())
        result = parts[0]
        for addr, body in zip(parts[1::2],parts[2::2]):
            result += f'/* {addr} */\n'+render(image,addr,body)
        target = args.output/'jp'/image/path.name
        target.parent.mkdir(parents=True,exist_ok=True)
        target.write_text(result)
    for path in sorted((data/'lwt-en-v1.1/ghidra').glob('*/*.c')):
        image = path.parent.name
        target = args.output/'lwt'/image/path.name
        target.parent.mkdir(parents=True,exist_ok=True)
        target.write_text(render(image,path.stem,path.read_text()))

if __name__ == '__main__':
    main()
