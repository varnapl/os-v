"""OS V / VAPP 1. Data-only package reader and V3 launch encoder."""
import binascii
import hashlib
import io
import json
import re
import stat
import struct
import zipfile
import zlib

LIMIT = 2 * 1024 * 1024
CHUNK = 4096
SERVICES = {'profile', 'save', 'daily', 'score', 'assets', 'idea', 'bus'}
MEMBER = re.compile(r'(VAPP\.JSON|GAME\.TAP|COVER\.SCR|MANUAL\.TXT|(?:LEVELS|MUSIC|ASSETS)/[A-Z0-9][A-Z0-9_-]{0,23}\.[A-Z0-9]{1,5})')
SLUG = re.compile(r'[a-z][a-z0-9-]{1,23}(?:\.[a-z][a-z0-9-]{1,23}){1,3}')
PROFILE = re.compile(r'[A-Z0-9][A-Z0-9_-]{0,11}')

def check(ok, reason):
    if not ok:
        raise ValueError(reason)

def once(items):
    result = dict(items)
    check(len(result) == len(items), 'DUPLICATE KEY')
    return result

def unpack(data):
    check(0 < len(data) <= LIMIT, 'MAX 2 MIB')
    files = {}
    total = 0
    try:
        with zipfile.ZipFile(io.BytesIO(data)) as archive:
            check(1 <= len(archive.infolist()) <= 64, 'LIMIT 64 FILES')
            for item in archive.infolist():
                key = item.filename
                check(key == item.orig_filename and MEMBER.fullmatch(key) and key not in files, 'INVALID FILE NAME')
                check(stat.S_IFMT(item.external_attr >> 16) in (0, stat.S_IFREG), 'REGULAR FILES ONLY')
                check(item.compress_type in (0, 8) and not item.flag_bits & 1, 'USE DEFLATE OR STORE')
                total += item.file_size
                check(0 < item.file_size <= LIMIT and total <= 8 * 1024 * 1024, 'SIZE LIMIT')
                with archive.open(item) as f:
                    body = f.read(item.file_size + 1)
                check(len(body) == item.file_size, 'BAD SIZE')
                files[key] = body
    except (zipfile.BadZipFile, UnicodeError, NotImplementedError, RuntimeError, EOFError, zlib.error, OSError, struct.error) as error:
        raise ValueError('INVALID ZIP OR CRC') from error
    return files

def tap_bank(tap):
    """Same BASIC/CODE wrapper as zbuild. Never interpret BASIC on the host."""
    from zbuild import make_tap
    check(90 < len(tap) <= 90 + 16384, 'USE 1..16384 BYTES AT C000')
    label = tap[4:14].decode('ascii').rstrip(' ')
    body = tap[89:-1]
    check(label and label.isprintable() and tap == make_tap(label,body), 'USE OS V C000 APP TAP')
    return body.ljust(16384,b'\0')

class Package:
    def __init__(self, data):
        files = unpack(data)
        check({'VAPP.JSON','GAME.TAP'} <= files.keys(), 'NEED VAPP.JSON AND GAME.TAP')
        check(len(files['VAPP.JSON']) <= 4096, 'MANIFEST TOO LONG')
        try:
            m = json.loads(files['VAPP.JSON'].decode('utf8'), object_pairs_hook=once)
        except (ValueError, RecursionError) as error:
            raise ValueError('INVALID MANIFEST') from error
        check(type(m) is dict and set(m)-{'devices'} == {'format','id','title','version','author','save_format','services'}, 'CHECK MANIFEST KEYS')
        check(m['format'] == 'VAPP/1' and type(m['id']) is str and SLUG.fullmatch(m['id']), 'CHECK FORMAT OR ID')
        check(type(m['save_format']) is int and 1 <= m['save_format'] <= 255, 'BAD SAVE FORMAT')
        check(type(m['version']) is str and re.fullmatch(r'(?:0|[1-9]\d{0,2})(?:\.(?:0|[1-9]\d{0,2})){2}', m['version'], re.ASCII), 'USE VERSION X.Y.Z')
        for field in ('author','title'):
            text = m[field]
            check(type(text) is str and 0 < len(text) <= 28 and text == text.strip() and text.isascii() and text.isprintable(), 'USE SHORT ASCII '+field.upper())
        sv = m['services']
        check(isinstance(sv,list) and all(type(v) is str and v in SERVICES for v in sv) and len(set(sv)) == len(sv), 'UNKNOWN SERVICE')
        check(('bus' in sv)==('devices' in m),'BUS NEEDS DEVICES')
        if 'devices' in m:
            parts=m['devices']
            check(type(parts) is list and 1<=len(parts)<=8 and
                  all(type(k) is str and re.fullmatch(r'(?:CLOCK|GPU|VGPU|VMEM|VGUI|AUDIO|DISK|AI|CAM|LINK|SVC\.[A-Z][A-Z0-9_]{0,11})',k) for k in parts)
                  and len(set(parts))==len(parts) and len(' '.join(parts))<=42, 'CHECK DEVICE LIST')
        check('score' not in sv or 'daily' in sv, 'SCORE NEEDS DAILY')
        check('COVER.SCR' not in files or len(files['COVER.SCR']) == 6912, 'COVER NEEDS 6912 BYTES')
        manual = files.get('MANUAL.TXT', b'NO MANUAL PROVIDED.')
        check(len(manual)<=8192 and all(b in (10,13,9) or 32<=b<=126 for b in manual), 'MANUAL USE ASCII UP TO 8 KIB')
        self.manual = manual.decode('ascii').upper()
        self.cover = files.get('COVER.SCR')
        self.bank = tap_bank(files['GAME.TAP'])
        self.meta = m
        self.id = m['id']
        self.version = tuple(map(int,m['version'].split('.')))
        self.assets = {k:v for k,v in files.items() if '/' in k}
        check(not self.assets or 'assets' in sv, 'DECLARE ASSETS')
        # Zip timestamps, ordering and compression must not affect replay compatibility.
        build = hashlib.sha256()
        for key in sorted(files):
            build.update(key.encode('ascii')+b'\0'+hashlib.sha256(files[key]).digest())
        self.build = build.hexdigest()

    def launch(self, ticket):
        check(len(ticket)==16, 'BAD SESSION')
        header = b'V3'+struct.pack('>H',binascii.crc_hqx(self.bank,0))+b'VA1'+ticket
        return header.ljust(80,b'\0')+self.bank
