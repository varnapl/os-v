"""Pack a VAPP directory without running any code it contains."""
import argparse
import io
from pathlib import Path
import sys
import zipfile

HERE=Path(__file__).resolve().parent
if (HERE.parent/'release/vapp.py').exists():
    sys.path[:0]=[str(HERE.parent/'release'),str(HERE.parent)]
from vapp import Package, MEMBER, LIMIT
from zbuild import make_tap

def encode(files):
    out=io.BytesIO()
    with zipfile.ZipFile(out,'w') as archive:
        for name,body in sorted(files.items()):
            info=zipfile.ZipInfo(name)
            info.external_attr=0o100644<<16
            archive.writestr(info,body,compress_type=zipfile.ZIP_DEFLATED)
    data=out.getvalue()
    Package(data)
    return data

def pack(folder,code=None):
    if not folder.is_dir():raise ValueError('Expected package directory')
    files={}
    for path in folder.rglob('*'):
        key=path.relative_to(folder).as_posix()
        if path.is_symlink():raise ValueError('No symlinks')
        if not path.is_file() or not MEMBER.fullmatch(key):continue
        if path.stat().st_size>LIMIT:raise ValueError('Member too large')
        files[key]=path.read_bytes()
    if code is not None:
        if 'GAME.TAP' in files:raise ValueError('Choose GAME.TAP or --bin')
        files['GAME.TAP']=make_tap('VAPP',code)
    return encode(files)

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source',type=Path,help='directory, or .vapp for validation')
    parser.add_argument('output',type=Path,nargs='?',help='new .vapp')
    parser.add_argument('--bin',type=Path,help='raw C000 binary instead of GAME.TAP')
    opts=parser.parse_args()
    try:
        if opts.output:
            import re
            if not re.fullmatch(r'[A-Z0-9][A-Z0-9_-]{0,23}\.VAPP',opts.output.name.upper(),re.ASCII):
                parser.error('Use a short ASCII name with .VAPP extension')
            data=pack(opts.source,opts.bin.read_bytes() if opts.bin else None)
            with opts.output.open('xb') as f:f.write(data)
        else:
            if opts.bin:parser.error('Provide an output file')
            data=opts.source.read_bytes()
        pkg=Package(data)
        print('VAPP/1 OK',pkg.id,pkg.meta['version'],len(data),'bytes',pkg.build[:12])
    except (ValueError,OSError) as exc:parser.error(str(exc))
