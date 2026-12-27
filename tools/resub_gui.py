#!/usr/bin/env python3
"""Re-Sublimation builder: a window over tools/resub_build.py.

    python3 tools/resub_gui.py

Pick your two Japanese discs, the folders holding translation patches, the
2024 soundtrack (optional), the game ELF and an output folder, then BUILD.
The ELF is any ready one on your disk; Download has ac3resub.py get the newest.
With "Disc image" ticked it also writes a bootable PS2 DVD image beside the
output folder (AC3_RESUB.iso) for a DVD-R, OPL or PCSX2.
The log shows what the builder does; the result is the same as running
resub_build.py by hand. Needs Python 3 with tkinter (on Linux: the
python3-tk package; macOS: the python.org installer, or brew install
python-tk). Start it through ac3resub.py, which sets everything else up.
"""
import os
import queue
import re
import shutil
import subprocess
import sys
import threading
import tkinter as tk
from tkinter import filedialog, messagebox, ttk

HERE = os.path.dirname(os.path.abspath(__file__))
BUILDER = os.path.join(HERE, 'resub_build.py')
REPO = os.path.dirname(HERE)

BG, PANEL, FG, DIM, ACCENT, BAR = '#0b0d10', '#14181d', '#d8d8d8', '#7a8088', '#f08818', '#3a1c06'
DISC_TYPES = [('Disc image', '*.cue *.bin *.CUE *.BIN'), ('All files', '*')]
MUSIC_TYPES = [('Album archive', '*.zip *.ZIP'), ('All files', '*')]
ELF_TYPES = [('PS2 executable', '*.elf *.ELF'), ('All files', '*')]


class Field:
    """A labelled path entry with a Browse button."""

    def __init__(self, parent, row, label, browse, hint=''):
        ttk.Label(parent, text=label, style='Label.TLabel').grid(row=row, column=0, sticky='w', pady=2)
        self.var = tk.StringVar()
        ttk.Entry(parent, textvariable=self.var, width=64).grid(row=row, column=1, sticky='we', padx=8)
        ttk.Button(parent, text='Browse', command=lambda: self._browse(browse)).grid(row=row, column=2, sticky='e')
        if hint:
            ttk.Label(parent, text=hint, style='Hint.TLabel').grid(row=row + 1, column=1, sticky='w', padx=8)

    def _browse(self, browse):
        path = browse()
        if path:
            self.var.set(path)

    def get(self):
        return self.var.get().strip()


class App:
    def __init__(self, root, launcher=None):
        self.root = root
        self.launcher = launcher
        self.proc = None
        self.fetched = None             # while ac3resub.py looks for a game: '', then the game
        self.lines = queue.Queue()
        root.title('Ace Combat 3: Electrosphere Re-Sublimation - Builder')
        root.configure(bg=BG)
        root.minsize(820, 560)
        self._style()

        head = tk.Frame(root, bg=BG)
        head.pack(fill='x', padx=20, pady=(16, 4))
        tk.Label(head, text='ACE COMBAT 3: ELECTROSPHERE', bg=BG, fg=DIM, font=('Helvetica', 11, 'bold')).pack(anchor='w')
        tk.Label(head, text='RE-SUBLIMATION  BUILDER', bg=BG, fg=ACCENT, font=('Helvetica', 20, 'bold')).pack(anchor='w')
        tk.Label(head, text='Everything is made from your own files and stays on your machine.', bg=BG, fg=DIM,
                 font=('Helvetica', 9)).pack(anchor='w')

        # the foot first: on a low screen the log gives way, never the BUILD button
        run = tk.Frame(root, bg=BG)
        run.pack(side='bottom', fill='x', padx=20, pady=(4, 12))
        self.status = tk.StringVar(value='Ready.')
        self.build_btn = ttk.Button(run, text='BUILD', style='Accent.TButton', command=self.build)
        self.build_btn.pack(side='right')
        tk.Label(run, textvariable=self.status, bg=BG, fg=FG, anchor='w').pack(side='left', fill='x', expand=True)
        self.progress = ttk.Progressbar(root, mode='determinate', maximum=100, style='Accent.Horizontal.TProgressbar')
        self.progress.pack(side='bottom', fill='x', padx=20, pady=6)

        form = ttk.Frame(root, style='Panel.TFrame', padding=(14, 8))
        form.pack(fill='x', padx=20, pady=8)
        form.columnconfigure(1, weight=1)
        self.disc1 = Field(form, 0, 'Disc 1', lambda: filedialog.askopenfilename(filetypes=DISC_TYPES))
        self.disc2 = Field(form, 2, 'Disc 2', lambda: filedialog.askopenfilename(filetypes=DISC_TYPES),
                           'Japanese SLPS-02020 / 02021, .cue or .bin (v1.0 is converted if its patch is given)')

        ttk.Label(form, text='Translations', style='Label.TLabel').grid(row=4, column=0, sticky='nw', pady=4)
        box = ttk.Frame(form, style='Panel.TFrame')
        box.grid(row=4, column=1, sticky='we', padx=8)
        self.patches = tk.Listbox(box, height=4, bg=BG, fg=FG, selectbackground=BAR, highlightthickness=0,
                                  borderwidth=1, relief='solid')
        self.patches.pack(fill='x')
        ttk.Label(form, text='Folders or .xdelta files (Load Word Team, Project NEMO, ...): each becomes a language',
                  style='Hint.TLabel').grid(row=5, column=1, sticky='w', padx=8)
        buttons = ttk.Frame(form, style='Panel.TFrame')
        buttons.grid(row=4, column=2, sticky='ne')
        ttk.Button(buttons, text='Add folder', command=self.add_folder).pack(fill='x')
        ttk.Button(buttons, text='Add file', command=self.add_file).pack(fill='x', pady=2)
        ttk.Button(buttons, text='Remove', command=self.remove_patch).pack(fill='x')

        self.music = Field(form, 6, 'Soundtrack', self.pick_music,
                           '2024 remastered album: folder or zip, FLAC / MP3 / WAV (optional)')
        self.appen = Field(form, 8, 'AppenDisc', self.pick_appendisc,
                           'SLPM-80453, from the album "Direct Audio": its .cue, or the folder with its tracks (optional)')
        self.ac2 = Field(form, 10, 'Ace Combat 2', lambda: filedialog.askopenfilename(filetypes=DISC_TYPES),
                         'the American disc, SLUS-00404, .cue or .bin: its aircraft join the simulator and the Mission Builder (optional)')
        self.emblems = Field(form, 12, 'Emblems', lambda: filedialog.askdirectory(mustexist=True),
                             'a folder with your own PNG pictures for the aces: "PIXY WING.png", "PIXY FIN.png", "PIXY NOSE.png" (optional)')
        self.elf = Field(form, 14, 'Game ELF', lambda: filedialog.askopenfilename(filetypes=ELF_TYPES),
                         'any ready .elf on your disk (one beside ac3resub.py is filled in); '
                         'Download gets the newest release, or compiles it')
        self.fetch_btn = ttk.Button(form, text='Download', command=self.fetch)
        if launcher:
            self.fetch_btn.grid(row=15, column=2, sticky='e')
        self.out = Field(form, 16, 'Output folder', lambda: filedialog.askdirectory(mustexist=False),
                         'Copy it to the USB stick as mass:/AC3EXT/ (about 1.4 GB plus 30 MB per language; AppenDisc: 200 and 80 to 190 MB more)')
        self.image = tk.BooleanVar(value=False)
        ttk.Checkbutton(form, text='Disc image (.iso)', variable=self.image, style='Panel.TCheckbutton').grid(
            row=18, column=1, sticky='w', padx=8, pady=(6, 0))
        ttk.Label(form, text='Also writes AC3_RESUB.iso beside the output folder: burn to a DVD-R, install for OPL '
                             'on the internal HDD (hdl_dump / HDL Batch Installer), put in DVD/ for OPL on USB / SMB, '
                             'or boot in PCSX2. Needs the game ELF; about 1.5 GB more (too big for a CD).',
                  style='Hint.TLabel', wraplength=720, justify='left').grid(row=19, column=1, sticky='w', padx=8)
        default_elf = os.path.join(REPO, 'build', 'native', 'ac3native.elf')
        if os.path.exists(default_elf):
            self.elf.var.set(default_elf)

        logf = tk.Frame(root, bg=BG)
        logf.pack(fill='both', expand=True, padx=20)
        self.log = tk.Text(logf, height=11, bg=PANEL, fg=FG, insertbackground=FG, borderwidth=0, font=('Courier', 9),
                           state='disabled', wrap='word')
        scroll = ttk.Scrollbar(logf, command=self.log.yview)
        self.log.configure(yscrollcommand=scroll.set)
        scroll.pack(side='right', fill='y')
        self.log.pack(fill='both', expand=True)
        self.log.tag_configure('accent', foreground=ACCENT)
        self.log.tag_configure('error', foreground='#ff5a4a')
        root.update_idletasks()
        root.geometry(f'{root.winfo_reqwidth()}x{min(root.winfo_reqheight(), root.winfo_screenheight() - 90)}')
        root.protocol('WM_DELETE_WINDOW', self.close)
        root.after(100, self.pump)

    def _style(self):
        s = ttk.Style()
        s.theme_use('clam')
        s.configure('.', background=PANEL, foreground=FG, fieldbackground=BG, bordercolor='#2a3038')
        s.configure('Panel.TFrame', background=PANEL)
        s.configure('Label.TLabel', background=PANEL, foreground=FG, font=('Helvetica', 10, 'bold'))
        s.configure('Hint.TLabel', background=PANEL, foreground=DIM, font=('Helvetica', 8))
        s.configure('TEntry', foreground=FG, insertcolor=FG)
        s.configure('TButton', background='#232a32', foreground=FG, padding=(10, 3))
        s.map('TButton', background=[('active', '#2e3640'), ('disabled', PANEL)])
        s.configure('Accent.TButton', background=ACCENT, foreground='#000000', font=('Helvetica', 11, 'bold'),
                    padding=(26, 6))
        s.map('Accent.TButton', background=[('active', '#ffa040'), ('disabled', BAR)])
        s.configure('Vertical.TScrollbar', background='#232a32', troughcolor=PANEL, bordercolor=PANEL, arrowcolor=DIM)
        s.configure('Accent.Horizontal.TProgressbar', troughcolor=PANEL, background=ACCENT, bordercolor=PANEL)
        s.configure('Panel.TCheckbutton', background=PANEL, foreground=FG, font=('Helvetica', 10, 'bold'))
        s.map('Panel.TCheckbutton', background=[('active', PANEL)], indicatorcolor=[('selected', ACCENT), ('!selected', BG)])

    # ---- inputs --------------------------------------------------------------

    def add_folder(self):
        p = filedialog.askdirectory(mustexist=True)
        if p:
            self.patches.insert('end', p)

    def add_file(self):
        for p in filedialog.askopenfilenames(filetypes=[('xdelta patch', '*.xdelta'), ('All files', '*')]):
            self.patches.insert('end', p)

    def remove_patch(self):
        for i in reversed(self.patches.curselection()):
            self.patches.delete(i)

    def pick_music(self):
        if messagebox.askyesno('Soundtrack', 'Is the album a folder of tracks?\n(No = a zip file)'):
            return filedialog.askdirectory(mustexist=True)
        return filedialog.askopenfilename(filetypes=MUSIC_TYPES)

    def pick_appendisc(self):
        if messagebox.askyesno('AppenDisc', 'Does it have a cue sheet?\n(No = the folder with its tracks)'):
            return filedialog.askopenfilename(filetypes=DISC_TYPES)
        return filedialog.askdirectory(mustexist=True)

    # ---- running the builder -------------------------------------------------

    def command(self):
        cmd = [sys.executable, '-u', BUILDER, self.disc1.get(), self.disc2.get(), '-o', self.out.get()]
        patches = list(self.patches.get(0, 'end'))
        if patches:
            cmd += ['--patches'] + patches
        if self.music.get():
            cmd += ['--music', self.music.get()]
        if self.appen.get():
            cmd += ['--appendisc', self.appen.get()]
        if self.ac2.get():
            cmd += ['--ac2', self.ac2.get()]
        if self.emblems.get():
            cmd += ['--emblems', self.emblems.get()]
        if self.elf.get():
            cmd += ['--elf', self.elf.get()]
        if self.image.get():
            cmd += ['--image', self.image_base()]
        return cmd

    def image_base(self):
        out = os.path.abspath(self.out.get())
        return os.path.join(os.path.dirname(out.rstrip('/\\')), 'AC3_RESUB')

    def build(self):
        missing = [n for n, f in (('Disc 1', self.disc1), ('Disc 2', self.disc2), ('Output folder', self.out))
                   if not f.get()]
        if missing:
            messagebox.showwarning('Builder', 'Please choose: ' + ', '.join(missing))
            return
        if self.image.get() and not self.elf.get():
            messagebox.showwarning('Builder', 'The disc image needs the game ELF: choose the .elf file with Browse.')
            return
        for name, f in (('Disc 1', self.disc1), ('Disc 2', self.disc2), ('Soundtrack', self.music),
                        ('AppenDisc', self.appen), ('Ace Combat 2', self.ac2),
                        ('Emblems', self.emblems), ('Game ELF', self.elf)):
            if f.get() and not os.path.exists(f.get()):
                messagebox.showwarning('Builder', f'{name} not found:\n{f.get()}')
                return
        if self.elf.get():
            try:
                with open(self.elf.get(), 'rb') as f:
                    ok = f.read(4) == b'\x7fELF'
            except OSError:
                ok = False
            if not ok:
                messagebox.showwarning('Builder', f'This is no game ELF:\n{self.elf.get()}')
                return
        elif not messagebox.askyesno('Builder', 'No game ELF is chosen. The folder gets the game\'s files, but not the '
                                                'game itself: copy one into it later, as ac3ext.elf.\n\nBuild it like that?'):
            return
        self.start(self.command(), 'Building ...')

    def fetch(self):
        """The newest game, by way of ac3resub.py; what it says goes to the log."""
        self.fetched = ''
        self.start([sys.executable, '-u', self.launcher, '--newest', 'fetch'], 'Getting the game ...')

    def start(self, cmd, status):
        self.build_btn.configure(state='disabled')
        self.fetch_btn.configure(state='disabled')
        self.progress['value'] = 0
        self.log.configure(state='normal')
        self.log.delete('1.0', 'end')
        self.log.configure(state='disabled')
        self.status.set(status)
        try:
            self.proc = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
                                         errors='replace', bufsize=1)
        except OSError as e:
            self.write(f'error: {e}\n', 'error')
            self.finished(1)
            return
        threading.Thread(target=self.reader, daemon=True).start()

    def reader(self):
        buf = ''
        while True:
            ch = self.proc.stdout.read(1)
            if not ch:
                break
            if ch in '\r\n':
                self.lines.put((buf, ch))
                buf = ''
            else:
                buf += ch
        self.lines.put((buf, '\n'))
        self.lines.put((None, self.proc.wait()))

    def pump(self):
        try:
            while True:
                line, end = self.lines.get_nowait()
                if line is None:
                    self.finished(end)
                    break
                self.handle(line, end)
        except queue.Empty:
            pass
        self.root.after(50, self.pump)

    # coarse progress by stage; "comparing: NN%" moves within a language
    STAGES = [(r'^disc 1:', 2, 'Checking disc 1'), (r'^disc 2:', 5, 'Checking disc 2'),
              (r'^joining the discs', 8, 'Joining the discs'), (r'^wrote DISC1', 25, 'Japanese game ready'),
              (r'^patch ', 30, 'Sorting translation patches'), (r'^language ', None, None),
              (r'^\d+ languages', 90, 'Languages ready'), (r'music|remaster', 93, 'Matching the soundtrack'),
              (r'^writing the disc image', 95, 'Writing the disc image'), (r'^done:', 100, 'Done')]

    def handle(self, line, end):
        if self.fetched is not None:
            m = re.match(r'game:\s+(.+\.elf) \(', line, re.I)
            if m:
                self.fetched = m.group(1)
            m = re.match(r'download: \S+ (\d+)%', line)
            if m:
                self.progress['value'] = int(m.group(1))
            if line.strip():
                self.write(line + '\n', 'error' if line.startswith('error') else None)
            return
        m = re.search(r'^image: (\d+)%', line)
        if m:
            self.status.set(f'Writing the disc image: {m.group(1)}%')
            return
        m = re.search(r'comparing:\s*(\d+)%', line)
        if m:
            self.status.set(f'{self.stage}: comparing sectors {m.group(1)}%')
            return
        for rx, pct, text in self.STAGES:
            if re.search(rx, line, re.I):
                if rx == r'^language ':
                    self.stage = line.rstrip(':')
                    self.progress['value'] = max(self.progress['value'], 35)
                    self.status.set(self.stage)
                else:
                    self.progress['value'] = max(self.progress['value'], pct)
                    self.status.set(text)
                break
        if line.strip():
            tag = 'error' if line.startswith('error') else 'accent' if re.match(r'(language |\d+ languages|done)', line) else None
            self.write(line + '\n', tag)

    stage = 'Language'

    def write(self, text, tag=None):
        self.log.configure(state='normal')
        self.log.insert('end', text, tag)
        self.log.see('end')
        self.log.configure(state='disabled')

    def finished(self, code):
        self.build_btn.configure(state='normal')
        self.fetch_btn.configure(state='normal')
        self.proc = None
        if self.fetched is not None:
            path, self.fetched = self.fetched, None
            self.progress['value'] = 0
            if code == 0 and path:
                self.elf.var.set(path)
                self.status.set('The game is in place.')
            else:
                self.status.set('No game could be fetched (see the log): choose a ready .elf with Browse.')
            return
        if code == 0:
            self.progress['value'] = 100
            self.status.set('Done. Copy the output folder to your USB stick as mass:/AC3EXT/' +
                            (', or use AC3_RESUB.iso (DVD-R, OPL, PCSX2).' if self.image.get() else '.'))
        else:
            self.status.set('The build stopped: see the log.')
            messagebox.showerror('Builder', 'The build stopped; the log says why.')

    def close(self):
        if self.proc and messagebox.askyesno('Builder', 'A build is running. Stop it and quit?'):
            self.proc.terminate()
        elif self.proc:
            return
        self.root.destroy()


def main():
    import argparse
    ap = argparse.ArgumentParser(description='Re-Sublimation builder window')
    ap.add_argument('--elf', help='the game ELF to fill in (ac3resub.py passes it)')
    ap.add_argument('--launcher', help='ac3resub.py, for the Download button (it passes itself)')
    a = ap.parse_args()
    root = tk.Tk()
    app = App(root, a.launcher)
    if a.elf:
        app.elf.var.set(a.elf)
    root.mainloop()


if __name__ == '__main__':
    main()
