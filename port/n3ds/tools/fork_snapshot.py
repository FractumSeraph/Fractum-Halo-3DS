"""port/n3ds/tools/fork_snapshot.py <fork repo> <commit>...:
following the FractumSeraph/OpenCE fork (docs/MULTIPLAYER-PLAN.md): each commit's
engine and port layer (what this port takes, with LF line endings) recorded as one
commit of this repository's branch `fork-snapshot`. The branch is then merged as any
other (git merge fork-snapshot), so git follows the files the fork moves and the next
merge starts where this one ended. Replaces fork_update.py, which went file by file."""
import subprocess, sys

SCOPES = ['source', 'port/common', 'port/include', 'port/linux/include', 'port/linux/game', 'port/linux/src',
          'port/third_party/jsmn', 'port/third_party/kcp', 'port/third_party/mbedtls', 'port/third_party/monocypher',
          'port/third_party/qrcodegen', 'port/third_party/stb', 'port/third_party/tomlc17', 'port/third_party/zlib']
# (Halo: Reach's mode: 64-bit desktops alone)
LEFT_OUT = ('port/linux/game/reach/',)
BRANCH = 'refs/heads/fork-snapshot'


def halo3_source(path):
    '''Halo 3's mode is not on the 3DS; the engine's files read its headers.'''
    return path.startswith('port/linux/game/halo3/') and not path.endswith('.h')


def git(repo, *a, data=None):
    return subprocess.run(['git', *(['-C', repo] if repo else []), *a], input=data, capture_output=True, check=True).stdout


def main():
    repo, commits = sys.argv[1], sys.argv[2:]
    parent = subprocess.run(['git', 'rev-parse', '-q', '--verify', BRANCH], capture_output=True).stdout.strip()
    for commit in commits:
        full = git(repo, 'rev-parse', commit + '^{commit}').decode().strip()
        entries = []
        for row in git(repo, 'ls-tree', '-r', '-z', full, '--', *SCOPES).split(b'\0'):
            if not row: continue
            meta, path = row.split(b'\t', 1); mode, kind, blob = meta.split()
            if kind == b'blob' and not path.decode().startswith(LEFT_OUT) and not halo3_source(path.decode()): entries.append((mode, blob, path))
        blobs = git(repo, 'cat-file', '--batch', data=b'\n'.join(b for _, b, _ in entries) + b'\n')
        out = bytearray(b'commit ' + BRANCH.encode() + b'\ncommitter FractumSeraph <FractumSeraph@users.noreply.github.com> '
                        + git(repo, 'show', '-s', '--format=%ct', full).strip() + b' +0000\n')
        message = f'Fork snapshot {full[:9]}'.encode()
        out += b'data %d\n%s\n' % (len(message), message)
        if parent: out += b'from ' + parent + b'\n'
        out += b'deleteall\n'; at = 0
        for mode, _, path in entries:
            end = blobs.index(b'\n', at); size = int(blobs[at:end].split()[2])
            body = blobs[end + 1:end + 1 + size]; at = end + 2 + size
            if b'\0' not in body: body = body.replace(b'\r\n', b'\n')
            quoted = b'"' + path.replace(b'\\', b'\\\\').replace(b'"', b'\\"') + b'"'
            out += b'M ' + mode + b' inline ' + quoted + b'\ndata %d\n' % len(body) + body + b'\n'
        git(None, 'fast-import', '--quiet', '--force', data=bytes(out))
        parent = git(None, 'rev-parse', BRANCH).strip()
        print(full[:9], len(entries), 'files ->', parent.decode()[:9])


main()
