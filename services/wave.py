"""DATA/1 example. PATH supplies points. SURF and LOOP share motion parameters."""
from math import sin, tau

SERVICE = dict(id='WAVE', title='WAVE / LISSAJOUS', extensions=['BIN'], kind='TOOL')
VBUS_API = {'version': 1, 'methods': {
    'LOOP': {'file':'LOOP.BIN', 'schema':'SF01', 'input':0, 'row':4, 'limit':1024,
             'origin':'LOCAL', 'description':'Full 1024-frame motion cycle, four bytes per frame.'},
    'SURF': {'file':'SURF.BIN', 'schema':'SF01', 'input':1, 'row':4, 'limit':64,
             'origin':'LOCAL', 'description':'Batch 0..15. Two phases and two signed Q5.3 steps per frame.'},
    'PATH': {'file': 'PATH.BIN', 'schema': 'XY01', 'input': 1, 'row': 2,
             'limit': 2048, 'origin': 'LOCAL',
             'description': 'Amplitude 0..75 in pixels. Pairs of unsigned ZX x,y coordinates.'}
}}


def run(name, data):
    if name in ('SURF.BIN','LOOP.BIN'):
        if name == 'SURF.BIN':
            if len(data)!=1 or data[0]>=16:
                raise ValueError('USE SURF.BIN AND ONE BYTE FROM 0 TO 15')
            frames=range(data[0]*64,(data[0]+1)*64)
        else:
            if data:
                raise ValueError('LOOP.BIN REQUIRES EMPTY INPUT')
            frames=range(1024)
        out=bytearray()
        for i in frames:
            t=tau*i/1024
            # 205 and 197 map a one-step phase change to the 5x and 13x
            # lookup tables used on the ZX. Signed steps use eighths
            # so the back of the surface moves smoothly as the slope turns.
            phases=(205*round(3*i + 45*sin(4*t)), 197*round(-3*i + 57*sin(3*t)),
                    round(8*(7 + 8*sin(2*t))), round(8*(-6 + 9*sin(3*t))))
            out.extend(p & 255 for p in phases)
        return dict(type='files', entries=[dict(name=name, size=len(out))]), bytes(out)
    if name != 'PATH.BIN' or len(data) != 1 or data[0] > 75:
        raise ValueError('USE PATH.BIN AND ONE BYTE FROM 0 TO 75')
    out = bytearray()
    for i in range(2048):
        t = i * tau / 2048
        out.extend((128 + round(110 * sin(3*t + 0.5)), 96 + round(data[0] * sin(4*t))))
    return dict(type='files', entries=[dict(name='XY.BIN', size=len(out))]), bytes(out)
