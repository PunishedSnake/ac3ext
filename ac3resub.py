#!/usr/bin/env python3
"""Ace Combat 3: Electrosphere Re-Sublimation - launcher.

One file, Python 3.9+ and nothing else: it fetches what the builder needs
and starts it. Works on Linux, macOS and Windows.

    python3 ac3resub.py                  the builder window
    python3 ac3resub.py build DISC1 DISC2 -o OUT [options]
                                         the builder without a window (options as
                                         tools/resub_build.py; --elf is filled in)
    python3 ac3resub.py image FOLDER -o OUT_BASE
                                         a disc image (.bin/.cue) of a finished folder
    python3 ac3resub.py fetch            get or update everything, then stop
    python3 ac3resub.py status           what is installed, and where

Options (before the command):
    --source DIR      use this ac3ext source tree (and build the game from it)
    --from-source     build the game from source even when a release exists
    --elf FILE        use this game ELF (nothing is built or downloaded for it)
    --offline         use only what was fetched before

What it fetches, into one folder of its own (AC3RESUB_HOME overrides;
Linux ~/.local/share/ac3resub, macOS ~/Library/Application Support/AC3Resub,
Windows %LOCALAPPDATA%\\AC3Resub):

  - the game and the builder tools: the newest GitHub release of AC3ext
    (betas included) when there is one (ac3native.elf + ac3resub-tools.zip, checked against
    SHA256SUMS); otherwise the source - this file's own checkout, a download
    of the repository when it is public (or private with GITHUB_TOKEN /
    GH_TOKEN / a `gh` login), or a folder you point it to - and the game is
    compiled with the official ps2dev toolchain for your OS (its development
    build, downloaded once, about 250 MB) and the psxrecomp headers. Compiling needs `make` (macOS:
    `xcode-select --install`; Windows: MSYS2 or WSL, or use a release).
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
import shutil
import ssl
import subprocess
import sys
import tarfile
import time
import urllib.error
import urllib.request
import zipfile

REPO = os.environ.get('AC3RESUB_REPO', 'PunishedSnake/ac3ext')   # (a fork: owner/name)
BRANCH = 'main'
PSXRECOMP_REPO = 'mstan/psxrecomp'
# ps2dev's rolling "Development build": the game needs libsdr, which the
# numbered releases (v2.0.0) predate. Cached once; delete the folder to refresh.
PS2DEV_TAG = os.environ.get('AC3RESUB_PS2DEV_TAG', 'latest')
PY_PACKAGES = ['numpy', 'imageio-ffmpeg']
ELF_ASSET, TOOLS_ASSET, SUMS_ASSET = 'ac3native.elf', 'ac3resub-tools.zip', 'SHA256SUMS'
HERE = os.path.dirname(os.path.abspath(__file__))
API = 'https://api.github.com'


def say(msg=''):
    print(msg, flush=True)


def die(msg):
    print(f'error: {msg}', file=sys.stderr, flush=True)
    sys.exit(1)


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
                z.extract(info, tmp)
                mode = info.external_attr >> 16
                if mode & 0o111:
                    os.chmod(os.path.join(tmp, info.filename), mode & 0o777)
    else:
        with tarfile.open(archive) as t:
            if hasattr(tarfile, 'data_filter'):
                t.extractall(tmp, filter='tar')
            else:
                t.extractall(tmp)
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
    done = os.path.join(d, '.complete')
    if not os.path.exists(done):
        say(f'AC3ext release {tag}')
        os.makedirs(d, exist_ok=True)
        files = {}
        for name in (ELF_ASSET, TOOLS_ASSET, SUMS_ASSET):
            if name in assets:
                files[name] = http(assets[name]['url'], token, 'application/octet-stream',
                                   os.path.join(d, name), name)
        if SUMS_ASSET in files:
            with open(files[SUMS_ASSET]) as f:
                sums = dict(reversed(line.split()[:2]) for line in f if line.strip())
            for name in (ELF_ASSET, TOOLS_ASSET):
                if sums.get(name) and sums[name] != sha256(files[name]):
                    shutil.rmtree(d, ignore_errors=True)
                    die(f'{name} of release {tag} does not match SHA256SUMS; try again later')
        extract(files[TOOLS_ASSET], os.path.join(d, 'tools_pkg'))
        open(done, 'w').close()
    st.set('release', tag)
    tools = os.path.join(d, 'tools_pkg')
    # the zip holds tools/ (and this launcher); find tools/resub_build.py
    for root, dirs, files in os.walk(tools):
        if 'resub_build.py' in files:
            return {'tag': tag, 'elf': os.path.join(d, ELF_ASSET), 'tools': root}
    die(f'{TOOLS_ASSET} of release {tag} has no resub_build.py')


def ask_source_dir():
    msg = (f'The AC3ext repository ({REPO}) is private or cannot be reached, and there is no release yet.\n'
           'Choose the folder of your AC3ext source code (a clone or an unpacked download).')
    try:
        import tkinter as tk
        from tkinter import filedialog, messagebox
        if has_display():
            root = tk.Tk()
            root.withdraw()
            messagebox.showinfo('AC3ext', msg)
            d = filedialog.askdirectory(title='AC3ext source folder', mustexist=True)
            root.destroy()
            return d or None
    except Exception:
        pass
    if not sys.stdin or not sys.stdin.isatty():
        die(msg.replace('\n', ' ') + ' Pass it with --source DIR.')
    say(msg)
    return input('Folder: ').strip().strip('"\'') or None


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
            http(f'{API}/repos/{REPO}/zipball/{sha}', token, dest=arc, label='source')
            top = extract(arc, d)
            os.remove(arc)
            st.set('source', top)
            st.set('source_sha', sha)
        return st.get('source'), sha
    if is_source_tree(st.get('source')):
        return st.get('source'), st.get('source_sha')
    d = ask_source_dir()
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
    d = os.path.join(home(), 'ps2dev', PS2DEV_TAG)
    ok = os.path.join(d, '.complete')
    if not os.path.exists(ok):
        if opts.offline:
            die('the ps2dev toolchain was not fetched yet: run once without --offline')
        asset = ps2dev_asset()
        say(f'ps2dev toolchain {PS2DEV_TAG} ({asset}, about 250 MB, once)')
        os.makedirs(os.path.dirname(d), exist_ok=True)
        arc = d + '.tar.gz'
        http(f'https://github.com/ps2dev/ps2dev/releases/download/{PS2DEV_TAG}/{asset}', dest=arc, label='ps2dev')
        say('unpacking the toolchain ...')
        extract(arc, d)
        os.remove(arc)
        open(ok, 'w').close()
    for root, dirs, files in os.walk(d):
        if 'ps2sdk' in dirs and 'ee' in dirs:
            return root
        if root.count(os.sep) - d.count(os.sep) > 2:
            dirs[:] = []
    die(f'the toolchain in {d} has no ps2sdk/ (delete the folder and try again)')


def submodule_sha(src, src_sha, token):
    """The psxrecomp commit the source pins, if it can be told."""
    if src_sha:
        code, info = api_json(f'/repos/{REPO}/contents/third_party/psxrecomp?ref={src_sha}', token)
        if code == 200 and isinstance(info, dict) and info.get('sha'):
            return info['sha']
    if shutil.which('git') and os.path.isdir(os.path.join(src, '.git')):
        r = subprocess.run(['git', '-C', src, 'ls-tree', 'HEAD', 'third_party/psxrecomp'],
                           capture_output=True, text=True)
        if r.returncode == 0 and r.stdout.split()[1:2] == ['commit']:
            return r.stdout.split()[2]
    return None


def get_psxrecomp(src, src_sha, opts, token, st):
    """The psxrecomp tree for its runtime headers: the source's submodule
    when checked out, else a download of the pinned commit."""
    local = os.path.join(src, 'third_party', 'psxrecomp')
    if os.path.isdir(os.path.join(local, 'runtime', 'include')):
        return local
    sha = None if opts.offline else submodule_sha(src, src_sha, token)
    key = sha or 'latest'
    d = os.path.join(home(), 'psxrecomp', key[:12])
    if not os.path.exists(os.path.join(d, '.complete')):
        if opts.offline:
            die('psxrecomp was not fetched yet: run once without --offline')
        if not sha:
            say('psxrecomp: the pinned commit is unknown; using its latest')
        arc = d + '.zip'
        os.makedirs(os.path.dirname(d), exist_ok=True)
        try:
            http(f'https://codeload.github.com/{PSXRECOMP_REPO}/zip/{sha or "HEAD"}', dest=arc, label='psxrecomp')
            top = extract(arc, d)
            os.remove(arc)
        except (urllib.error.HTTPError, urllib.error.URLError) as e:
            if not shutil.which('git'):
                die(f'psxrecomp download failed ({e})')
            say(f'psxrecomp: archive download failed ({e}); trying git')
            shutil.rmtree(d, ignore_errors=True)
            url = f'https://github.com/{PSXRECOMP_REPO}'
            steps = [['git', 'init', '-q', d], ['git', '-C', d, 'fetch', '-q', '--depth', '1', url, sha or 'HEAD'],
                     ['git', '-C', d, 'checkout', '-q', 'FETCH_HEAD']]
            for step in steps:
                if subprocess.run(step).returncode != 0:
                    die(f'psxrecomp could not be fetched: {" ".join(step)}')
            top = d
        with open(os.path.join(d, '.complete'), 'w') as f:
            f.write(top)
    with open(os.path.join(d, '.complete')) as f:
        return f.read().strip()


def build_elf(src, src_sha, opts, token, st):
    """Compiles the game (make -f Makefile.native) into build/resub/."""
    make = shutil.which('make') or shutil.which('gmake') or shutil.which('mingw32-make')
    if not make:
        hint = {'darwin': 'install the Xcode command line tools: xcode-select --install',
                'win32': 'use MSYS2 (pacman -S make) or WSL, or wait for a release'}.get(
                    sys.platform, 'install make (apt install make / dnf install make / pacman -S make)')
        die(f'compiling the game needs make: {hint}')
    ps2dev = get_toolchain(opts, st)
    psxrecomp = get_psxrecomp(src, src_sha, opts, token, st)
    env = dict(os.environ)
    env['PS2DEV'] = ps2dev
    env['PS2SDK'] = os.path.join(ps2dev, 'ps2sdk')
    env['GSKIT'] = os.path.join(ps2dev, 'gsKit')
    env['PATH'] = os.pathsep.join([os.path.join(ps2dev, p) for p in ('bin', 'ee/bin', 'iop/bin', 'dvp/bin')]
                                  + [env.get('PATH', '')])
    jobs = str(max(1, min(os.cpu_count() or 2, 16)))
    say(f'compiling the game ({jobs} jobs; a few minutes the first time) ...')
    cmd = [make, '-f', 'Makefile.native', f'PSXRECOMP={psxrecomp}', 'BUILD=build/resub', f'-j{jobs}']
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


def get_game(opts, st):
    """(tools_dir, elf, description)."""
    token = None if opts.offline else github_token()
    if opts.elf and opts.source:
        return os.path.join(opts.source, 'tools'), os.path.abspath(opts.elf), 'given ELF'
    if not opts.from_source and not opts.source and not is_source_tree(HERE):
        rel = None
        if opts.offline:
            tag = st.get('release')
            d = tag and os.path.join(home(), 'release', tag)
            if d and os.path.exists(os.path.join(d, '.complete')):
                for root, dirs, files in os.walk(os.path.join(d, 'tools_pkg')):
                    if 'resub_build.py' in files:
                        rel = {'tag': tag, 'elf': os.path.join(d, ELF_ASSET), 'tools': root}
        else:
            rel = latest_release(token, st)
        if rel:
            return rel['tools'], opts.elf or rel['elf'], f"release {rel['tag']}"
    src, sha = get_source(opts, token, st)
    tools = os.path.join(src, 'tools')
    if opts.elf:
        return tools, os.path.abspath(opts.elf), 'given ELF'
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
        r = subprocess.run([py, '-m', 'pip', 'install', '--disable-pip-version-check', '-q'] + PY_PACKAGES)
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
    o.from_source = o.offline = False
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
        elif a in ('--help', '-h'):
            say(__doc__)
            sys.exit(0)
        else:
            die(f'unknown option {a} (see --help)')
    o.command = rest.pop(0) if rest else 'gui'
    o.args = rest
    if o.command not in ('gui', 'build', 'image', 'fetch', 'status'):
        die(f'unknown command {o.command} (gui, build, image, fetch, status)')
    return o


def main(argv=None):
    if sys.version_info < (3, 9):
        die('Python 3.9 or newer is needed')
    o = parse(sys.argv[1:] if argv is None else argv)
    st = State()
    if o.command == 'status':
        say(f'folder:  {home()}')
        for k, v in sorted(st.d.items()):
            say(f'{k}: {v}')
        return 0
    tools, elf, what = get_game(o, st)
    py, extra = get_python(o, st)
    env = dict(os.environ)
    if extra.get('PYTHONPATH'):
        env['PYTHONPATH'] = os.pathsep.join(p for p in (extra['PYTHONPATH'], env.get('PYTHONPATH')) if p)
    say(f'game:    {elf} ({what})')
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
            say(f'no window available ({why}); use the command line instead:\n'
                f'  {os.path.basename(sys.executable)} {os.path.basename(__file__)} build DISC1 DISC2 -o OUT '
                '[--patches DIR ...] [--music ALBUM] [--image OUT_BASE]')
            return 1
        args = o.args if '--elf' in o.args else o.args + ['--elf', elf]
        return subprocess.call([py, '-u', os.path.join(tools, 'resub_build.py')] + args, env=env)
    return subprocess.call([py, os.path.join(tools, 'resub_gui.py'), '--elf', elf], env=env)


if __name__ == '__main__':
    try:
        sys.exit(main())
    except KeyboardInterrupt:
        sys.exit(130)
