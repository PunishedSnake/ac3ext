#!/usr/bin/env python3
"""Ace Combat 3: Electrosphere Re-Sublimation - launcher.

One file, Python 3.9+ and nothing else: it fetches what the builder needs
and starts it. Works on Linux, macOS and Windows.

The window opens without a game: any ready .elf on your disk can be chosen in
it, and one that lies beside this file is filled in. Only its Download button,
and the commands below when they are given none, go and look for one.

    python3 ac3resub.py                  the builder window
    python3 ac3resub.py build DISC1 DISC2 -o OUT [options]
                                         the builder without a window (options as
                                         tools/resub_build.py; --elf is filled in)
    python3 ac3resub.py image FOLDER -o OUT_BASE
                                         a disc image (.iso) of a finished folder
    python3 ac3resub.py fetch            get or update everything, then stop
    python3 ac3resub.py status           what is installed, and where

Options (before the command):
    --source DIR      use this ac3ext source tree (and build the game from it)
    --from-source     build the game from source even when a release exists
    --elf FILE        use this ready game ELF: with the tools that came with
                      this file (ac3resub-tools.zip), nothing is downloaded
                      (build and image take it after their name, too)
    --newest          pass over the game that lies beside this file
    --offline         use only what was fetched before

What it fetches, into one folder of its own (AC3RESUB_HOME overrides;
Linux ~/.local/share/ac3resub, macOS ~/Library/Application Support/AC3Resub,
Windows %LOCALAPPDATA%\\AC3Resub):

  - the game and the builder tools, unless they lie beside this file (the
    complete package, ac3resub-complete.zip, has both): the newest GitHub release of AC3ext
    (betas included) when there is one (ac3native.elf + ac3resub-tools.zip, checked against
    SHA256SUMS); otherwise the source - this file's own checkout, a download
    of the repository when it is public (or private with GITHUB_TOKEN /
    GH_TOKEN / a `gh` login), or a folder you point it to - and the game is
    compiled with the official ps2dev toolchain for your OS (its development
    build, downloaded once, about 250 MB). Compiling needs `make` (macOS:
    `xcode-select --install`; Windows: MSYS2 or WSL). A ready ELF needs none
    of this.
  - Python packages for the soundtrack step: numpy and imageio-ffmpeg (an
    ffmpeg build), in a private virtual environment.

Your discs, patches and soundtrack are never uploaded anywhere; the builder
only reads them, and everything it makes stays on your machine.
"""
import hashlib
import io
import json
import os
import platform
import re
import shutil
import ssl
import subprocess
import sys
import tarfile
import time
import traceback
import urllib.error
import urllib.request
import zipfile

REPO = os.environ.get('AC3RESUB_REPO', 'PunishedSnake/ac3ext')   # (a fork: owner/name)
BRANCH = 'main'
# ps2dev's rolling "Development build": the game needs libsdr, which the
# numbered releases (v2.0.0) predate. Cached once; delete the folder to refresh.
PS2DEV_TAG = os.environ.get('AC3RESUB_PS2DEV_TAG', 'latest')
PY_PACKAGES = ['numpy', 'imageio-ffmpeg']
ELF_ASSET, TOOLS_ASSET, SUMS_ASSET = 'ac3native.elf', 'ac3resub-tools.zip', 'SHA256SUMS'
HERE = os.path.dirname(os.path.abspath(__file__))
API = 'https://api.github.com'


def say(msg=''):
    print(msg, flush=True)


class Stop(SystemExit):
    """The end of the program, unless somebody can go on without."""

    def __init__(self, message):
        super().__init__(1)
        self.message = message


def die(msg):
    print(f'error: {msg}', file=sys.stderr, flush=True)
    raise Stop(msg)


def home():
    if os.environ.get('AC3RESUB_HOME'):
        d = os.environ['AC3RESUB_HOME']
    elif sys.platform == 'win32':
        d = os.path.join(os.environ.get('LOCALAPPDATA', os.path.expanduser('~')), 'AC3Resub')
    elif sys.platform == 'darwin':
        d = os.path.expanduser('~/Library/Application Support/AC3Resub')
    else:
        d = os.path.join(os.environ.get('XDG_DATA_HOME', os.path.expanduser('~/.local/share')), 'ac3resub')
    os.makedirs(d, exist_ok=True)
    return d


class State:
    """home()/state.json: what was fetched, so later runs can skip it."""

    def __init__(self):
        self.path = os.path.join(home(), 'state.json')
        try:
            with open(self.path) as f:
                self.d = json.load(f)
        except (OSError, ValueError):
            self.d = {}

    def get(self, k, default=None):
        return self.d.get(k, default)

    def set(self, k, v):
        self.d[k] = v
        with open(self.path + '.tmp', 'w') as f:
            json.dump(self.d, f, indent=1)
        os.replace(self.path + '.tmp', self.path)


# ---- network -------------------------------------------------------------------

def github_token():
    for k in ('GITHUB_TOKEN', 'GH_TOKEN'):
        if os.environ.get(k):
            return os.environ[k]
    if shutil.which('gh'):
        try:
            r = subprocess.run(['gh', 'auth', 'token'], capture_output=True, text=True, timeout=20)
            if r.returncode == 0 and r.stdout.strip():
                return r.stdout.strip()
        except (OSError, subprocess.SubprocessError):
            pass
    return None


_ctx = None


def ssl_context():
    """The system's certificates; python.org's macOS Python has none until
    "Install Certificates.command" is run, so certifi is used when present."""
    global _ctx
    if _ctx is None:
        _ctx = ssl.create_default_context()
        try:
            import certifi
            _ctx.load_verify_locations(certifi.where())
        except ImportError:
            pass
    return _ctx


class _NoRedirect(urllib.request.HTTPRedirectHandler):
    def redirect_request(self, *a, **k):
        return None


def http(url, token=None, accept=None, dest=None, label=None):
    """GET url: the body as bytes, or written to dest. Redirects are followed
    by hand so the GitHub token never goes to the download host."""
    opener = urllib.request.build_opener(_NoRedirect, urllib.request.HTTPSHandler(context=ssl_context()))
    for _ in range(6):
        req = urllib.request.Request(url, headers={'User-Agent': 'ac3resub'})
        if accept:
            req.add_header('Accept', accept)
        if token and url.startswith(API):
            req.add_header('Authorization', f'Bearer {token}')
        try:
            resp = opener.open(req, timeout=60)
        except urllib.error.HTTPError as e:
            if e.code in (301, 302, 303, 307, 308) and e.headers.get('Location'):
                url = e.headers['Location']
                continue
            raise
        except urllib.error.URLError as e:
            if isinstance(e.reason, ssl.SSLCertVerificationError):
                hint = (' On macOS, run "Install Certificates.command" from your Python folder in Applications.'
                        if sys.platform == 'darwin' else '')
                die(f'cannot verify the HTTPS certificate of {url}.{hint}')
            raise
        if dest is None:
            return resp.read()
        total = int(resp.headers.get('Content-Length') or 0)
        done, last = 0, 0
        with open(dest + '.part', 'wb') as f:
            while True:
                chunk = resp.read(1 << 20)
                if not chunk:
                    break
                f.write(chunk)
                done += len(chunk)
                if label and time.time() - last > 1:
                    last = time.time()
                    pct = f'{100 * done // total}%' if total else f'{done >> 20} MB'
                    say(f'download: {label} {pct}')
        os.replace(dest + '.part', dest)
        if label:
            say(f'download: {label} done ({done >> 20} MB)')
        return dest
    die(f'too many redirects: {url}')


def download(url, dest, label, token=None, accept=None):
    try:
        return http(url, token, accept, dest, label)
    except OSError as e:                # (URLError is one, and so is a connection that breaks off)
        die(f'could not download {label}: {getattr(e, "reason", None) or e}')


def api_json(path, token):
    """(status, json) of a GitHub API call; 404 for missing or private."""
    try:
        return 200, json.loads(http(API + path, token, 'application/vnd.github+json'))
    except urllib.error.HTTPError as e:
        return e.code, None
    except urllib.error.URLError as e:
        die(f'no connection to GitHub ({e.reason}); --offline uses what was fetched before')


def extract(archive, dest):
    """Unpacks a .zip / .tar.gz into dest; returns its single top folder
    (GitHub archives have one) or dest."""
    tmp = dest + '.part'
    shutil.rmtree(tmp, ignore_errors=True)
    os.makedirs(tmp)
    if archive.endswith('.zip'):
        with zipfile.ZipFile(archive) as z:
            for info in z.infolist():
                path = z.extract(info, tmp)
                mode = info.external_attr >> 16
                if mode & 0o111:
                    os.chmod(path, mode & 0o777)
    else:
        if not hasattr(tarfile, 'data_filter'):
            die('tar extraction needs a Python with tarfile.data_filter. Update Python or use an installed PS2DEV.')
        try:
            with tarfile.open(archive) as t:
                t.extractall(tmp, filter='data')
        except (tarfile.TarError, OSError) as exc:
            shutil.rmtree(tmp, ignore_errors=True)
            die(f'cannot extract {archive}: {exc}')
    shutil.rmtree(dest, ignore_errors=True)
    os.replace(tmp, dest)
    top = os.listdir(dest)
    return os.path.join(dest, top[0]) if len(top) == 1 and os.path.isdir(os.path.join(dest, top[0])) else dest


def sha256(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for chunk in iter(lambda: f.read(1 << 20), b''):
            h.update(chunk)
    return h.hexdigest()


# ---- the game and the tools ------------------------------------------------------

def is_source_tree(d):
    return d and os.path.isfile(os.path.join(d, 'tools', 'resub_build.py')) \
        and os.path.isfile(os.path.join(d, 'Makefile.native'))


def verify_release(d):
    required = {ELF_ASSET, TOOLS_ASSET}
    sums = {}
    try:
        with open(os.path.join(d, SUMS_ASSET), encoding='utf-8') as f:
            for line in f:
                if not line.strip():
                    continue
                match = re.fullmatch(r'([0-9a-fA-F]{64})\s+\*?(.+)', line.strip())
                if not match or match[2] in sums:
                    die(f'invalid {SUMS_ASSET} in {d}')
                sums[match[2]] = match[1].lower()
        for name in sorted(required):
            if name not in sums or sums[name] != sha256(os.path.join(d, name)):
                die(f'missing or incorrect checksum for {name} in {d}')
    except (OSError, UnicodeError) as exc:
        die(f'cannot verify release in {d}: {exc}')


def latest_release(token, st):
    """{'tag', 'elf', 'tools'} of the newest release, downloaded; None when
    there is none (or no access)."""
    # the newest published release with the game in it, betas included
    # (releases/latest would skip pre-releases)
    code, rels = api_json(f'/repos/{REPO}/releases?per_page=20', token)
    if code != 200 or not isinstance(rels, list):
        return None
    rel = next((r for r in rels if not r.get('draft')
                and {ELF_ASSET, TOOLS_ASSET} <= {a['name'] for a in r.get('assets', [])}), None)
    if rel is None:
        return None
    tag = rel['tag_name']
    assets = {a['name']: a for a in rel.get('assets', [])}
    d = os.path.join(home(), 'release', tag)
    if SUMS_ASSET not in assets:
        die(f'release {tag} has no {SUMS_ASSET}')
    done = os.path.join(d, '.verified-v1')
    if not os.path.exists(done):
        say(f'AC3ext release {tag}')
        os.makedirs(d, exist_ok=True)
        for name in (SUMS_ASSET, ELF_ASSET, TOOLS_ASSET):
            download(assets[name]['url'], os.path.join(d, name), name, token, 'application/octet-stream')
        verify_release(d)
        extract(os.path.join(d, TOOLS_ASSET), os.path.join(d, 'tools_pkg'))
        open(done, 'w').close()
    else:
        verify_release(d)
    st.set('release', tag)
    tools = os.path.join(d, 'tools_pkg')
    # the zip holds tools/ (and this launcher); find tools/resub_build.py
    for root, dirs, files in os.walk(tools):
        if 'resub_build.py' in files:
            return {'tag': tag, 'elf': os.path.join(d, ELF_ASSET), 'tools': root}
    die(f'{TOOLS_ASSET} of release {tag} has no resub_build.py')


class ReadyElf(Exception):
    """The user picked a ready game ELF instead of a source folder."""


def bundled_tools():
    t = os.path.join(HERE, 'tools')
    return t if os.path.isfile(os.path.join(t, 'resub_build.py')) else None


def is_game(path):
    """An executable for the PS2's EE (32 bits, little-endian, MIPS)."""
    try:
        with open(path, 'rb') as f:
            head = f.read(20)
    except OSError:
        return False
    return len(head) == 20 and head[:6] == b'\x7fELF\x01\x01' and head[18:20] == b'\x08\x00'


def local_game():
    """The game that lies beside this file: ac3native.elf (the complete
    package), else any other that was put there, the newest and rather the
    plain one than a console or debug build; None."""
    found = []
    for name in os.listdir(HERE):
        path = os.path.join(HERE, name)
        if name.lower().endswith('.elf') and is_game(path):
            special = any(w in name.lower() for w in ('console', 'debug'))
            found.append((name == ELF_ASSET, not special, os.path.getmtime(path), path))
    return max(found)[-1] if found else None


def ask_source_dir(elf_ok=False):
    """A source folder, or (elf_ok: the tools came with this file) a ready
    ac3ext.elf; the caller tells them apart by the .elf ending."""
    msg = (f'The AC3ext repository ({REPO}) is private or cannot be reached, and there is no release yet.\n'
           + ('Choose a ready game ELF (ac3ext.elf), or the folder of your AC3ext source code to compile it.'
              if elf_ok else 'Choose the folder of your AC3ext source code (a clone or an unpacked download).'))
    try:
        import tkinter as tk
        from tkinter import filedialog, messagebox
        if has_display():
            root = tk.Tk()
            root.withdraw()
            d = None
            if elf_ok and messagebox.askyesno('AC3ext', msg + '\n\nDo you have a ready ac3ext.elf?'):
                d = filedialog.askopenfilename(title='Game ELF', filetypes=[('PS2 executable', '*.elf *.ELF'),
                                                                            ('All files', '*')])
            elif not elf_ok:
                messagebox.showinfo('AC3ext', msg)
            if not d:
                d = filedialog.askdirectory(title='AC3ext source folder', mustexist=True)
            root.destroy()
            return d or None
    except Exception:
        pass
    if not sys.stdin or not sys.stdin.isatty():
        die(msg.replace('\n', ' ') + (' Pass --elf FILE or --source DIR.' if elf_ok else ' Pass it with --source DIR.'))
    say(msg)
    return input('ELF file or source folder: ' if elf_ok else 'Folder: ').strip().strip('"\'') or None


def get_source(opts, token, st):
    """The source tree to use: --source, this file's checkout, a download,
    or one the user points to."""
    if opts.source:
        if not is_source_tree(opts.source):
            die(f'{opts.source} is not an AC3ext source tree (no tools/resub_build.py, Makefile.native)')
        st.set('source', os.path.abspath(opts.source))
        return os.path.abspath(opts.source), None
    if is_source_tree(HERE):
        return HERE, None
    if opts.offline:
        if is_source_tree(st.get('source')):
            return st.get('source'), st.get('source_sha')
        die('nothing fetched yet: run once without --offline')
    code, info = api_json(f'/repos/{REPO}/commits/{BRANCH}', token)
    if code == 200:
        sha = info['sha']
        d = os.path.join(home(), 'src', sha[:12])
        if not is_source_tree(st.get('source')) or st.get('source_sha') != sha:
            say(f'AC3ext source {sha[:12]} ({BRANCH})')
            arc = os.path.join(home(), 'src', 'ac3ext.zip')
            os.makedirs(os.path.dirname(arc), exist_ok=True)
            download(f'{API}/repos/{REPO}/zipball/{sha}', arc, 'source', token)
            top = extract(arc, d)
            os.remove(arc)
            st.set('source', top)
            st.set('source_sha', sha)
        return st.get('source'), sha
    if is_source_tree(st.get('source')):
        return st.get('source'), st.get('source_sha')
    d = ask_source_dir(bool(bundled_tools()))
    if d and d.lower().endswith('.elf') and os.path.isfile(d):
        raise ReadyElf(d)
    if not is_source_tree(d):
        die(f'{d or "no folder"}: not an AC3ext source tree (no tools/resub_build.py, Makefile.native)')
    st.set('source', os.path.abspath(d))
    return os.path.abspath(d), None


def ps2dev_asset():
    m = platform.machine().lower()
    if sys.platform == 'darwin':
        return 'ps2dev-macos-latest.tar.gz' if m in ('arm64', 'aarch64') else 'ps2dev-macos-15-intel.tar.gz'
    if sys.platform == 'win32':
        return 'ps2dev-windows-latest.tar.gz'
    if m in ('aarch64', 'arm64'):
        return 'ps2dev-ubuntu-24.04-arm.tar.gz'
    if m in ('x86_64', 'amd64'):
        return 'ps2dev-ubuntu-latest.tar.gz'
    die(f'no ps2dev toolchain build for {sys.platform} {m}; use a release, or --elf')


def get_toolchain(opts, st):
    """$PS2DEV: an installed one (PS2DEV in the environment), else the
    official release for this OS, downloaded once."""
    env = os.environ.get('PS2DEV')
    if env and os.path.isdir(os.path.join(env, 'ps2sdk')):
        return env
    asset = ps2dev_asset()
    digest = os.environ.get('AC3RESUB_PS2DEV_SHA256', '').lower()
    d = os.path.join(home(), 'ps2dev', PS2DEV_TAG, asset)
    ok = os.path.join(d, '.sha256')
    if os.path.isfile(ok):
        with open(ok) as f:
            actual = f.read().strip()
        if not re.fullmatch('[0-9a-f]{64}', actual) or (digest and actual != digest):
            die(f'cached ps2dev does not match the requested checksum in {d}')
    if not os.path.exists(ok):
        if opts.offline:
            die('the ps2dev toolchain was not fetched yet: run once without --offline')
        if not digest:
            code, release = api_json(f'/repos/ps2dev/ps2dev/releases/tags/{PS2DEV_TAG}', None)
            if code != 200:
                die(f'cannot verify ps2dev release {PS2DEV_TAG} (HTTP {code})')
            for item in release.get('assets', []):
                value = item.get('digest') or ''
                if value.startswith('sha256:') and item['name'].endswith('.tar.gz'):
                    say(f"ps2dev {item['name']} {value}")
                    if item['name'] == asset:
                        digest = value[7:]
        if not re.fullmatch('[0-9a-f]{64}', digest):
            die(f'no SHA256 for {asset}. Set AC3RESUB_PS2DEV_SHA256 or use an installed PS2DEV.')
        say(f'ps2dev toolchain {PS2DEV_TAG} ({asset}, about 250 MB, once)')
        os.makedirs(os.path.dirname(d), exist_ok=True)
        arc = d + '.tar.gz'
        download(f'https://github.com/ps2dev/ps2dev/releases/download/{PS2DEV_TAG}/{asset}', arc, 'ps2dev')
        if sha256(arc) != digest:
            os.remove(arc)
            die(f'checksum mismatch for {asset}')
        say('unpacking the toolchain ...')
        extract(arc, d)
        os.remove(arc)
        with open(ok, 'w') as f:
            f.write(digest)
    for root, dirs, files in os.walk(d):
        if 'ps2sdk' in dirs and 'ee' in dirs:
            return root
        if root.count(os.sep) - d.count(os.sep) > 2:
            dirs[:] = []
    die(f'the toolchain in {d} has no ps2sdk/ (delete the folder and try again)')


def build_elf(src, src_sha, opts, token, st):
    """Compiles the game (make -f Makefile.native) into build/resub/."""
    make = shutil.which('make') or shutil.which('gmake') or shutil.which('mingw32-make')
    if not make:
        hint = {'darwin': 'install the Xcode command line tools: xcode-select --install',
                'win32': 'MSYS2 (pacman -S make) or WSL has it'}.get(
                    sys.platform, 'install make (apt install make / dnf install make / pacman -S make)')
        die('there is no release to download, and compiling the game needs make. '
            'Use a ready game file instead: choose it in the window, put it beside ac3resub.py, or give it with '
            f'--elf FILE. (To compile: {hint}.)')
    ps2dev = get_toolchain(opts, st)
    env = dict(os.environ)
    env['PS2DEV'] = ps2dev
    env['PS2SDK'] = os.path.join(ps2dev, 'ps2sdk')
    env['GSKIT'] = os.path.join(ps2dev, 'gsKit')
    env['PATH'] = os.pathsep.join([os.path.join(ps2dev, p) for p in ('bin', 'ee/bin', 'iop/bin', 'dvp/bin')]
                                  + [env.get('PATH', '')])
    jobs = str(max(1, min(os.cpu_count() or 2, 16)))
    say(f'compiling the game ({jobs} jobs; a few minutes the first time) ...')
    cmd = [make, '-f', 'Makefile.native', 'BUILD=build/resub', f'-j{jobs}']
    p = subprocess.Popen(cmd, cwd=src, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                         text=True, errors='replace')
    tail = []
    n = 0
    for line in p.stdout:
        tail = (tail + [line.rstrip()])[-60:]
        if ' -c ' in line:
            n += 1
            if n % 25 == 0:
                say(f'compiling: {n} files')
    if p.wait() != 0:
        say('\n'.join(t for t in tail if ' -c ' not in t or 'error' in t.lower()))
        die('the game did not compile (the lines above say why)')
    elf = os.path.join(src, 'build', 'resub', 'ac3native.elf')
    if not os.path.isfile(elf):
        die(f'make finished but {elf} is missing')
    say(f'game: {elf}')
    return elf


def get_game(opts, st, compiling=True):
    """(tools_dir, elf, description). Not `compiling`: elf is None when there is
    no ready one, and with the tools beside this file no network is used."""
    if opts.elf and not os.path.isfile(opts.elf):
        die(f'{opts.elf}: no such file')
    if opts.elf and opts.source:
        return os.path.join(opts.source, 'tools'), os.path.abspath(opts.elf), 'given ELF'
    # the tools that came with this file (a checkout, or ac3resub-tools.zip):
    # with a ready ELF nothing else is needed, no network either
    bundled = os.path.join(HERE, 'tools') if os.path.isfile(os.path.join(HERE, 'tools', 'resub_build.py')) else None
    if opts.elf and bundled and not opts.from_source:
        return bundled, os.path.abspath(opts.elf), 'given ELF'
    # the complete package (tools/package_release.py), or the tools and a game
    # that was put beside this file
    if bundled and not (opts.elf or opts.from_source or opts.source or opts.newest or is_source_tree(HERE)):
        beside = local_game()
        if beside or not compiling:
            return bundled, beside, 'beside this file'
    token = None if opts.offline else github_token()
    if not opts.from_source and not opts.source and not is_source_tree(HERE):
        rel = None
        if opts.offline:
            tag = st.get('release')
            d = tag and os.path.join(home(), 'release', tag)
            if d and os.path.exists(os.path.join(d, '.verified-v1')):
                verify_release(d)
                for root, dirs, files in os.walk(os.path.join(d, 'tools_pkg')):
                    if 'resub_build.py' in files:
                        rel = {'tag': tag, 'elf': os.path.join(d, ELF_ASSET), 'tools': root}
        else:
            rel = latest_release(token, st)
        if rel:
            return rel['tools'], opts.elf or rel['elf'], f"release {rel['tag']}"
    try:
        src, sha = get_source(opts, token, st)
    except ReadyElf as e:
        return bundled, os.path.abspath(str(e)), 'given ELF'
    tools = os.path.join(src, 'tools')
    if opts.elf:
        return tools, os.path.abspath(opts.elf), 'given ELF'
    if not compiling:
        built = [p for p in (os.path.join(src, 'build', d, ELF_ASSET) for d in ('resub', 'native')) if os.path.isfile(p)]
        return tools, max(built, key=os.path.getmtime) if built else None, 'compiled before'
    elf = build_elf(src, sha, opts, token, st)
    return tools, elf, f'built from {src}' + (f' ({sha[:12]})' if sha else '')


# ---- Python packages -----------------------------------------------------------

def venv_python():
    # one per Python version: the venv uses the launching Python's tkinter
    d = os.path.join(home(), f'venv-{sys.version_info[0]}.{sys.version_info[1]}')
    return os.path.join(d, 'Scripts', 'python.exe') if sys.platform == 'win32' else os.path.join(d, 'bin', 'python3')


def get_python(opts, st):
    """(python, extra environment) that has numpy and imageio-ffmpeg: a
    virtual environment, or (no venv module) packages installed into a
    folder on PYTHONPATH; the plain interpreter if neither works (then only
    the soundtrack step is missing)."""
    py = venv_python()
    want = ','.join(PY_PACKAGES)
    if os.path.exists(py) and st.get('venv:' + py) == want:
        return py, {}
    pylib = os.path.join(home(), f'pylib-{sys.version_info[0]}.{sys.version_info[1]}')
    if st.get('pylib') == want and os.path.isdir(pylib):
        return sys.executable, {'PYTHONPATH': pylib}
    if opts.offline:
        say('note: no Python packages fetched; the soundtrack step will not work')
        return sys.executable, {}
    say('Python packages for the soundtrack step (numpy, imageio-ffmpeg), once ...')
    vdir = os.path.dirname(os.path.dirname(py))
    r = subprocess.run([sys.executable, '-m', 'venv', '--clear', vdir], capture_output=True, text=True)
    if r.returncode == 0 and os.path.exists(py):
        r = subprocess.run([py, '-m', 'pip', 'install', '--disable-pip-version-check', '-q', '--timeout', '20', '--retries', '1'] + PY_PACKAGES)
        if r.returncode == 0:
            st.set('venv:' + py, want)
            return py, {}
    shutil.rmtree(vdir, ignore_errors=True)
    r = subprocess.run([sys.executable, '-m', 'pip', 'install', '--disable-pip-version-check', '-q',
                        '--target', pylib] + PY_PACKAGES)
    if r.returncode == 0:
        st.set('pylib', want)
        return sys.executable, {'PYTHONPATH': pylib}
    hint = ' (Debian/Ubuntu: apt install python3-venv)' if sys.platform.startswith('linux') else ''
    say(f'note: could not install numpy / imageio-ffmpeg{hint}; everything but the soundtrack step works')
    return sys.executable, {}


# ---- running -------------------------------------------------------------------

def has_display():
    if sys.platform in ('win32', 'darwin'):
        return True
    return bool(os.environ.get('DISPLAY') or os.environ.get('WAYLAND_DISPLAY'))


def has_tk(py, env):
    r = subprocess.run([py, '-c', 'import tkinter; tkinter.Tcl()'], capture_output=True, env=env)
    return r.returncode == 0


class Opts:
    pass


def parse(argv):
    o = Opts()
    o.source = o.elf = None
    o.from_source = o.offline = o.newest = False
    rest = list(argv)
    while rest and rest[0].startswith('--'):
        a = rest.pop(0)
        if a in ('--source', '--elf'):
            if not rest:
                die(f'{a} needs a path')
            setattr(o, a[2:], rest.pop(0))
        elif a == '--from-source':
            o.from_source = True
        elif a == '--offline':
            o.offline = True
        elif a == '--newest':
            o.newest = True
        elif a in ('--help', '-h'):
            say(__doc__)
            sys.exit(0)
        else:
            die(f'unknown option {a} (see --help)')
    o.command = rest.pop(0) if rest else 'gui'
    o.args = rest
    if o.command not in ('gui', 'build', 'image', 'fetch', 'status'):
        die(f'unknown command {o.command} (gui, build, image, fetch, status)')
    # the builder's own --elf: it has to be known before a game is looked for
    if o.command in ('build', 'image'):
        for i, a in enumerate(o.args):
            if a == '--elf' and i + 1 < len(o.args):
                o.elf = o.args[i + 1]
                del o.args[i:i + 2]
                break
            if a.startswith('--elf='):
                o.elf = a[len('--elf='):]
                del o.args[i]
                break
    return o


def get_what_there_is(o, st):
    """get_game for the command that was given: the window opens without a
    game, and a folder can be built without one."""
    if o.command == 'image' and not o.elf and not o.newest and not is_source_tree(HERE) and not local_game():
        own = [os.path.join(a, 'ac3ext.elf') for a in o.args if os.path.isfile(os.path.join(a, 'ac3ext.elf'))]
        o.elf = own[0] if own else None
    optional = o.command == 'gui' or (o.command == 'build' and '--image' not in o.args)
    try:
        return get_game(o, st, compiling=o.command != 'gui' or bool(o.source or o.from_source or o.newest))
    except Stop:
        tools = os.path.join(o.source, 'tools') if is_source_tree(o.source) else bundled_tools()
        if not optional or not tools or o.elf:
            raise
        say('note: going on without a game; ' + ('choose one in the window' if o.command == 'gui' else
                                                 'copy one into the finished folder as ac3ext.elf'))
        return tools, None, ''


def main(argv=None):
    if sys.version_info < (3, 9):
        die('Python 3.9 or newer is needed')
    for out in (sys.stdout, sys.stderr):
        if hasattr(out, 'reconfigure'):
            out.reconfigure(errors='replace')       # (a folder's name the terminal has no letters for)
    o = parse(sys.argv[1:] if argv is None else argv)
    st = State()
    if o.command == 'status':
        say(f'folder:  {home()}')
        for k, v in sorted(st.d.items()):
            say(f'{k}: {v}')
        return 0
    tools, elf, what = get_what_there_is(o, st)
    py, extra = get_python(o, st)
    env = dict(os.environ)
    if extra.get('PYTHONPATH'):
        env['PYTHONPATH'] = os.pathsep.join(p for p in (extra['PYTHONPATH'], env.get('PYTHONPATH')) if p)
    say(f'game:    {elf} ({what})' if elf else 'game:    none yet')
    say(f'tools:   {tools}')
    if o.command == 'fetch':
        say('everything is in place.')
        return 0
    if o.command == 'image':
        return subprocess.call([py, os.path.join(tools, 'resub_image.py')] + o.args + ['--elf', elf], env=env)
    if o.command == 'build' or not (has_display() and has_tk(py, env)):
        if o.command == 'gui':
            hint = {'darwin': ' (the python.org installer has it; Homebrew: brew install python-tk)',
                    'linux': ' (apt install python3-tk / dnf install python3-tkinter / pacman -S tk)'}.get(
                        'linux' if sys.platform.startswith('linux') else sys.platform, '')
            why = 'no display' if not has_display() else f'this Python has no tkinter{hint}'
            die(f'no window available ({why}); use the command line instead:\n'
                f'  {os.path.basename(sys.executable)} {os.path.basename(__file__)} build DISC1 DISC2 -o OUT '
                '[--elf FILE] [--patches DIR ...] [--music ALBUM] [--appendisc CUE_OR_FOLDER] [--ac2 CUE] [--image OUT_BASE]')
        return subprocess.call([py, '-u', os.path.join(tools, 'resub_build.py')] + o.args + (['--elf', elf] if elf else []), env=env)
    # what the window has to say when it falls over: the terminal of a double click closes with it
    log = os.path.join(home(), 'window.log')
    with open(log, 'w', encoding='utf-8') as f:
        code = subprocess.call([py, os.path.join(tools, 'resub_gui.py'), '--launcher', os.path.abspath(__file__)]
                               + (['--elf', elf] if elf else []), env=env, stderr=f)
    with open(log, encoding='utf-8', errors='replace') as f:
        said = f.read().strip()
    if said:
        print(said, file=sys.stderr, flush=True)
    if code:
        die(f'the window stopped (code {code}); {log} has the details:\n' + '\n'.join(said.splitlines()[-3:]))
    return code


def show(text):
    """An error, for somebody who started this with a double click: his
    terminal closes when the program ends."""
    if not has_display():
        return
    try:
        import tkinter as tk
        from tkinter import messagebox
        root = tk.Tk()
        root.withdraw()
        messagebox.showerror('AC3ext', text)
        root.destroy()
    except Exception:
        if sys.stdin and sys.stdin.isatty():
            input('Press Enter to close. ')


def run():
    clicked = not sys.argv[1:]          # (whoever gives options has a terminal to read)
    try:
        return main()
    except KeyboardInterrupt:
        return 130
    except Stop as e:
        text = e.message
    except Exception as e:
        traceback.print_exc()
        text = f'{type(e).__name__}: {e}'
        try:
            with open(os.path.join(home(), 'ac3resub.log'), 'w', encoding='utf-8') as f:
                traceback.print_exc(file=f)
            text += f'\n\n{f.name} has the details.'
        except OSError:
            pass
    if clicked:
        show(text)
    return 1


if __name__ == '__main__':
    sys.exit(run())
