"""DATA/1 example. A one-byte parameter produces two pages of ZX coordinates."""
from math import sin, tau

SERVICE = dict(id='WAVE', title='WAVE / LISSAJOUS', extensions=['BIN'], kind='TOOL')
VBUS_API = {'version': 1, 'methods': {
    'PATH': {'file': 'PATH.BIN', 'schema': 'XY01', 'input': 1, 'row': 2,
             'limit': 2048, 'origin': 'LOCAL',
             'description': 'Amplitude 0..75 in pixels. Pairs of unsigned ZX x,y coordinates.'}
}}


def run(name, data):
    if name != 'PATH.BIN' or len(data) != 1 or data[0] > 75:
        raise ValueError('USE PATH.BIN AND ONE BYTE FROM 0 TO 75')
    out = bytearray()
    for i in range(2048):
        t = i * tau / 2048
        out.extend((128 + round(110 * sin(3*t + 0.5)), 96 + round(data[0] * sin(4*t))))
    return dict(type='files', entries=[dict(name='XY.BIN', size=len(out))]), bytes(out)
