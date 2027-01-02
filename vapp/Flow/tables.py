"""Generate the SDK's ZX-ready wave tables and the two static instrument strips."""
from pathlib import Path
from math import sin,tau

def make(font):
    assert len(font)==480
    low=bytes((y&56)*4 for y in range(256))
    high=bytes(64+(y&7)+(y>>6)*8 for y in range(256))
    # ULA Y addresses for the primary and shadow screens.
    raw=bytearray(low+high+low+bytes(h+128 for h in high))
    raw.extend(round(10*sin(13*tau*i/256))&255 for i in range(256))
    for row in range(18):
        raw.extend(round(54+row*4.85+(19+row*.55)*sin(tau*5*i/256)) for i in range(256))
    assert len(raw)==23*256
    strip=bytearray(1024)
    def line(y,x,text):
        for c in text:
            at=5*(ord(c)-32)
            for i,b in enumerate(font[at:at+5]):
                for bit in range(4):
                    if b & (128>>bit):
                        p=x+bit
                        strip[32*(y+i)+(p>>3)] |= 128>>(p&7)
            x+=5
    line(2,9,'OS V  /  FLOW')
    line(2,172,'V-BUS   DATA/1')
    line(25,9,'Z80   /   540 POINTS')
    line(25,186,'SPACE   EXIT')
    for x in range(1,31):
        strip[12*32+x]=strip[19*32+x]=0xff if x<5 else 0x88
    # Native ULA order for two scanline groups at the top and bottom.
    for y in range(8):
        for j in (0,8,16,24):
            raw.extend(strip[32*(y+j):32*(y+j+1)])
    # Signed Q5.3 whole phase step, adjusted for the 30 column loop.
    for scale in (205,197):
        raw.extend((((i if i<128 else i-256)//8)*scale-30)&255 for i in range(256))
    return bytes(raw)

if __name__=='__main__':
    Path('FLOW.DAT').write_bytes(make(Path('GLYPHS.BIN').read_bytes()))
