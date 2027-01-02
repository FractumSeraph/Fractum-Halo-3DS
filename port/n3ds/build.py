"""Build the playable Halo3DS frontend from source. Python 3.10+.

Run --help for dependency paths and diagnostic options. No previous objects,
private build manifests, game assets or desktop platform ports are required.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
from tools.compat import prepare
from tools.shaders import generate, verify_linked

PORT = Path(__file__).resolve().parent
ROOT = PORT.parents[1]
COMMON = ['-march=armv6k', '-mfloat-abi=hard', '-mfpu=vfp', '-marm', '-mno-unaligned-access',
          '-mtp=soft', '-O2', '-g', '-ffunction-sections', '-fdata-sections', '-fno-strict-aliasing', '-fwrapv']
WRAPS = ['free', 'debug_free', 'datum_new', 'data_iterator_new', 'data_verify', 'realloc', 'write',
         # (the socket functions: port/n3ds/src/engine_soc_serial.c's test of the console's one-at-a-time service)
         'socket', 'bind', 'connect', 'listen', 'accept', 'recv', 'recvfrom', 'send', 'sendto', 'poll', 'select',
         'getaddrinfo', 'gethostbyname', 'gethostid', 'setsockopt', 'getsockopt', 'getsockname', 'getpeername', 'shutdown',
         'close']


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def run(command, out, label):
    """Response files handle long link commands and spaces in Windows paths."""
    response = out/(label+'.rsp'); response.parent.mkdir(parents=True, exist_ok=True)
    response.write_text('\n'.join('"'+str(a).replace('\\', '/')+'"' for a in command[1:]), encoding='utf-8')
    result = subprocess.run([str(command[0]), '@'+str(response)], cwd=ROOT, capture_output=True, text=True)
    log = out/(label+'.log'); log.write_text(result.stdout+result.stderr, encoding='utf-8')
    if result.returncode:
        raise RuntimeError(f'{label} failed; see {log}\n{result.stderr[-2500:]}')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path, default=ROOT/'build/n3ds')
    defaults = {'devkitarm': 'C:/devkitPro/devkitARM', 'libctru': ROOT.parent/'libctru/libctru',
                'citro3d': ROOT.parent/'citro3d', 'xdk': ROOT/'xbox/include'}
    for name, default in defaults.items():
        parser.add_argument('--'+name, type=Path, default=Path(os.environ.get('HALO_XDK' if name=='xdk' else name.upper(), str(default))))
    parser.add_argument('--clang', default=os.environ.get('CLANG') or shutil.which('clang') or 'clang')
    parser.add_argument('--picasso', default=os.environ.get('PICASSO') or str(ROOT.parent/'picasso-host/picasso.exe'))
    parser.add_argument('--packer', default=os.environ.get('THREEDSXTOOL') or str(ROOT.parent/'3dsxtool.exe'))
    parser.add_argument('--jobs', type=int, default=2, choices=range(1, 33))
    parser.add_argument('--test-frames', type=int, default=0, help='0 produces the playable release; positive values stop after that many frames')
    parser.add_argument('--diagnostics', action='store_true', help='Enable renderer checks; requires --test-frames')
    parser.add_argument('--original-memory', action='store_true', help='Constrain heap sizes for original-model emulator tests')
    # (Fractum Halo's version, port/n3ds/VERSION, and whether this is a release's
    # build: only a release's looks for a newer one, engine_update.c)
    parser.add_argument('--release', action='store_true', help='A release build: checks GitHub for newer releases')
    parser.add_argument('--version', default=None, help='Override port/n3ds/VERSION (an updater test: an older number)')
    parser.add_argument('--makerom', default=os.environ.get('MAKEROM') or shutil.which('makerom'),
                        help='Project_CTR makerom: also packs Halo3DS.cia, the build the HOME menu installs')
    parser.add_argument('--data-pack', help="the game's files in one pack (port/n3ds/tools/data_pack.py): also packs "
                        'Halo3DS-complete.cia, the same title with that pack in it (engine_data_pack.c)')
    args = parser.parse_args()
    if args.test_frames<0 or (args.diagnostics and not args.test_frames):
        parser.error('diagnostics require a positive frame limit')
    out = args.output.resolve(); out.mkdir(parents=True, exist_ok=True)
    version = args.version or (PORT/'VERSION').read_text().strip()
    for name in defaults:
        setattr(args, name, getattr(args, name).resolve())
    ext = '.exe' if os.name=='nt' else ''
    gcc = args.devkitarm/('bin/arm-none-eabi-gcc'+ext)
    ar = args.devkitarm/('bin/arm-none-eabi-ar'+ext)
    nm = args.devkitarm/('bin/arm-none-eabi-nm'+ext)
    for path in [gcc, ar, args.libctru/'lib/libctru.a', args.citro3d/'lib/libcitro3d.a', args.xdk]:
        if not path.exists(): parser.error(f'Missing dependency: {path}')
    manifest = json.loads((PORT/'sources.json').read_text())
    entries = manifest['objects']+[{'source':s,'compiler':'clang','archive':True} for s in manifest['runtime']]
    sources = [ROOT/e['source'] for e in entries]
    if len(set(sources))!=len(sources): raise RuntimeError('Duplicate source in sources.json')
    for source in sources:
        if not source.resolve().is_relative_to(ROOT) or not source.is_file(): raise RuntimeError(f'Missing source: {source}')
    overlay, semantics = prepare(ROOT, args.xdk, out)
    shaders = generate(PORT, out, args.picasso)
    digest = hashlib.sha256((PORT/'sources.json').read_bytes()+Path(__file__).read_bytes())
    for folder in [ROOT/'source', PORT/'include', PORT/'compat', PORT/'tests', PORT/'vendor', overlay, PORT/'tools',
                   *[ROOT/f for f in manifest.get('after_include_dirs',[])]]:
        for path in sorted(folder.rglob('*')):
            if path.is_file() and path.suffix in ('.h','.inl','.inc','.py'):
                digest.update(path.name.encode()); digest.update(path.read_bytes())
    for source in sources: digest.update(source.read_bytes())
    for shader in shaders.values(): digest.update(Path(shader['binary']).read_bytes())
    build_id = int(digest.hexdigest()[:8],16)
    defines = ['-DHALO_N3DS_CHECKPOINT_FEATURE=1',f'-DHALO_N3DS_MISSION_TICKS={args.test_frames}']
    # (the FractumSeraph/OpenCE fork's ChupathingyCE edition, as its released
    # games are built: the Online Games browser, Bomb, Delta Peer with
    # ChupathingyCE hosts; docs/MULTIPLAYER-PLAN.md)
    defines.append('-DHALO_GAME_BROWSER')
    # (and its Halo PC maps: Custom Edition's, HaloMD's; port/linux/game/ce_*.c)
    defines.append('-DHALO_CUSTOM_EDITION')
    # (the menus' map list of every family, as the fork's Custom Edition builds: tools/linux_build.py)
    defines.append('-DHALO_MAP_LIST')
    # (Halo 2 mode's engine hooks, port/linux/include/halo2_hooks.h: a Halo 2 level plays by Halo 2's rules, as on a computer)
    defines.append('-DHALO_HALO2')
    if args.diagnostics: defines.append('-DHALO_N3DS_RENDERER_TESTS=1')
    if args.original_memory: defines.append('-DHALO_N3DS_LOW_MEMORY_TEST=1')
    native = [str(gcc),*COMMON,'-D__3DS__','-I',str(args.libctru/'include'),'-I',str(args.citro3d/'include')]
    game = [args.clang,'--target=arm-none-eabi','-isystem',str(args.devkitarm/'arm-none-eabi/include'),
            *COMMON,'-std=gnu99','-D__STRICT_ANSI__','-DHALO_N3DS','-fsigned-char','-fshort-wchar',
            '-fms-extensions','-fcommon','-ffp-contract=off','-Werror=implicit-function-declaration',
            '-Werror=incompatible-pointer-types','-Wno-multichar','-Wno-pragma-pack',
            '-Wno-ignored-attributes','-Wno-duplicate-decl-specifier',
            # (the fork's engine passes const pointers on, as its other builds allow)
            '-Wno-error=incompatible-pointer-types-discards-qualifiers']
    for folder in manifest['include_dirs']: game+=['-I',str(ROOT/folder)]
    # (the FractumSeraph/OpenCE fork's port layer, after the system's headers:
    # its C library stand-ins are for its desktop builds, not these)
    for folder in manifest.get('after_include_dirs',[]): game+=['-idirafter',str(ROOT/folder)]
    shared = [*defines,'-I',str(out),'-I',str(PORT/'include'),'-I',str(PORT/'tests/include'),
              f'-ffile-prefix-map={ROOT}=Halo3DS',f'-ffile-prefix-map={out}=build']
    cache_path=out/'compile-cache.json'
    cache=json.loads(cache_path.read_text()) if cache_path.exists() else {}
    commands=[]; objects=[]; archived=[]
    # (a unit is compiled again when its command, its source or a file it
    # includes changed: the files its compiler listed the last time)
    tools=hashlib.sha256()
    for path in [gcc, Path(shutil.which(args.clang) or args.clang)]:
        state=path.resolve().stat(); tools.update(f'{path}:{state.st_size}:{int(state.st_mtime)}'.encode())
    hashes={}
    # (the one that names the checkpoints' build: its define changes with any source)
    checkpoint_units={e['source']:'HALO_N3DS_CHECKPOINT_BUILD' for e in entries
        if e['source'].startswith('port/n3ds/') and 'engine_checkpoint' in (ROOT/e['source']).read_text(encoding='utf-8',errors='replace')}
    def file_hash(path):
        if path not in hashes:
            try: hashes[path]=hashlib.sha256((ROOT/path).read_bytes()).hexdigest()
            except OSError: hashes[path]='missing'
        return hashes[path]
    def dependencies(listing):
        try: text=listing.read_text(encoding='utf-8')
        except OSError: return None
        text=text.replace('\\\n',' ').split(':',1)[-1]
        return [name.replace('\0',' ') for name in text.replace('\\ ','\0').split()]
    def stamp_of(command,listing):
        names=dependencies(listing)
        if names is None: return None
        return hashlib.sha256((tools.hexdigest()+json.dumps(command)+''.join(n+file_hash(n) for n in names)).encode()).hexdigest()

    def compile_entry(entry):
        source=ROOT/entry['source']; obj=out/'objects'/(entry['source']+'.o')
        obj.parent.mkdir(parents=True,exist_ok=True)
        command=list(native if entry['compiler']=='gcc' else game)+shared
        if entry['compiler']=='gcc':
            command+=['-std=gnu++11','-fno-exceptions','-fno-rtti'] if source.suffix=='.cpp' else ['-std=gnu11']
        else:
            sdk=entry.get('sdk',True)
            command+=['-include',str(PORT/'include'/('engine_prefix.h' if sdk else 'platform.h')),'-I',str(PORT/'compat/include')]
            if sdk: command+=['-include',str(semantics),'-idirafter',str(overlay)]
        if entry.get('halo2'): command+=['-include',str(ROOT/'port/linux/game/titles/h2_port.h')]
        if entry.get('halo2') or entry['source'].startswith('source/'):
            # (the FractumSeraph/OpenCE fork's engine, as its other builds take it:
            # its pointer type mismatches are warnings there, same-layout types)
            command+=['-Wno-error=incompatible-pointer-types','-Wno-error=incompatible-function-pointer-types']
        # (a unit's own include folders: a third-party library's, port/n3ds/sources.json)
        for folder in entry.get('include_dirs',[]): command+=['-I',str(ROOT/folder)]
        command+=['-D'+d for d in entry.get('defines',[])]
        if entry['source']=='port/n3ds/src/engine_update.c':
            # (bare, made a string in the unit: the commands go through a shell)
            command+=['-DHALO_N3DS_VERSION_NUMBER=%s'%version]+(['-DHALO_N3DS_RELEASE=1'] if args.release else [])
        if 'HALO_N3DS_CHECKPOINT_BUILD' in checkpoint_units.get(entry['source'],''):
            command.append(f'-DHALO_N3DS_CHECKPOINT_BUILD=0x{build_id:08x}u')
        listing=obj.with_suffix('.d')
        command+=['-MD','-MF',str(obj.with_suffix('.d')),'-c',str(source),'-o',str(obj)]
        stamp=stamp_of(command,listing)
        old=cache.get(entry['source'],{})
        if not stamp or old.get('stamp')!=stamp or not obj.exists() or old.get('sha256')!=sha(obj):
            run(command,out,'compile/'+entry['source'])
            stamp=stamp_of(command,listing)
        return entry,obj,command,{'stamp':stamp,'sha256':sha(obj)}

    # (every unit compiled before the failures are reported, all of them)
    failures=[]
    def compile_or_fail(entry):
        try: return compile_entry(entry)
        except RuntimeError as failure: failures.append(str(failure).split('\n')[0]); return None
    with ThreadPoolExecutor(max_workers=args.jobs) as workers:
        for number,result in enumerate(workers.map(compile_or_fail,entries),1):
            if result:
                entry,obj,command,record=result
                cache[entry['source']]=record; commands.append(command)
                (archived if entry.get('archive') else objects).append(obj)
            if number%40==0 or number==len(entries): print(f'Compiled {number}/{len(entries)}',flush=True)
    cache_path.write_text(json.dumps(cache,indent=2))
    if failures: raise RuntimeError(f'{len(failures)} unit(s) failed:\n'+'\n'.join(failures))
    archive=out/'original-runtime.a'
    if archive.exists(): archive.unlink()  # Only this build's generated archive; no stale members.
    run([str(ar),'rcs',str(archive),*map(str,archived)],out,'archive')
    elf=out/'Halo3DS.elf'; binary=out/'Halo3DS.3dsx'
    link=[str(gcc),*COMMON,'-specs='+str(PORT/'n3ds.specs'),'-Wl,--gc-sections','-Wl,-Map='+str(out/'Halo3DS.map'),
          *['-Wl,--wrap='+name for name in WRAPS],*map(str,objects),str(archive),'-L',str(args.citro3d/'lib'),
          '-lcitro3d','-L',str(args.libctru/'lib'),'-lctru','-lm','-o',str(elf)]
    run(link,out,'link'); commands.append(link)
    undefined=subprocess.check_output([str(nm),'-u',str(elf)],text=True)
    allowed={'__aeabi_unwind_cpp_pr0','__aeabi_unwind_cpp_pr1','__aeabi_unwind_cpp_pr2','__sync_init','__sync_fini',
             '__deregister_frame_info','__register_frame_info','userAppExit','userAppInit'}
    # (Halo 3 mode's, which the engine asks for before it calls them)
    if any(line.split()[-1] not in allowed and not line.split()[-1].startswith('h3_gameplay_') for line in undefined.splitlines()): raise RuntimeError('Unresolved runtime symbols:\n'+undefined)
    # The Homebrew Launcher's title, description, author and icon (the fork's
    # name: Fractum Halo, by FractumSeraph; its icon, port/n3ds/art/icon-48.png,
    # the Fractum Halo logo, port/n3ds/art/logo-512.png, at 48 pixels), made by
    # smdhtool beside 3dsxtool
    smdh=out/'Halo3DS.smdh'
    smdhtool=str(Path(args.packer).with_name('smdhtool'+Path(args.packer).suffix))
    subprocess.run([smdhtool,'--create','Fractum Halo','Halo: Combat Evolved multiplayer for the New 3DS',
                    'FractumSeraph',str(PORT/'art'/'icon-48.png'),str(smdh)],check=True)
    subprocess.run([args.packer,str(elf),str(binary),'--smdh='+str(smdh)],check=True)
    # The same program as a title of its own on the HOME menu (port/n3ds/cia.rsf):
    # on a New 3DS it gets 124 MB. Its version is port/n3ds/VERSION's three numbers
    # (makerom's: 6, 6 and 4 bits).
    cia=out/'Halo3DS.cia'
    if cia.exists(): cia.unlink()
    if args.makerom:
        major,minor,micro=(int(''.join(c for c in part if c.isdigit()) or 0) for part in version.split('.')[:3])
        packed=[(cia,PORT/'cia.rsf')]
        if args.data_pack:
            romfs=out/'romfs'; romfs.mkdir(exist_ok=True)
            if (romfs/'data.fhp').exists(): (romfs/'data.fhp').unlink()
            try: os.link(args.data_pack,romfs/'data.fhp')
            except OSError: shutil.copyfile(args.data_pack,romfs/'data.fhp')
            rsf=out/'complete.rsf'
            rsf.write_text((PORT/'cia.rsf').read_text()+f'\nRomFs:\n  RootPath: "{romfs}"\n')
            packed.append((out/'Halo3DS-complete.cia',rsf))
        made=[subprocess.Popen([args.makerom,'-f','cia','-o',str(one),'-elf',str(elf),'-rsf',str(rsf),'-icon',str(smdh),
                        '-banner',str(PORT/'art'/'banner.bnr'),'-exefslogo','-target','t',
                        '-ver',str(major<<10|minor<<4|min(micro,15))]) for one,rsf in packed]
        if any([one.wait() for one in made]): raise SystemExit('makerom failed')
        for one,_ in packed: print(f'Built {one}\nSHA256 {sha(one)}')
    verify_linked(shaders,elf,[],out/'shader-verification.json')
    report={'binary':str(binary),'sha256':sha(binary),'test_frames':args.test_frames,'diagnostics':args.diagnostics,
            'checkpoint_identity':build_id,'commands':commands,'source_sha256':{e['source']:sha(ROOT/e['source']) for e in entries},
            'linked_inputs':{str(p):sha(p) for p in [*objects,archive]}}
    (out/'boot-build.json').write_text(json.dumps(report,indent=2))
    print(f'Built {binary}\nSHA256 {report["sha256"]}')


if __name__=='__main__':
    main()
