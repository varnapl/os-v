import operator as op

def need(ok,msg):
    if not ok:raise ValueError(msg)

def make_tap(name,code):
    """Four blocks, autostart at line 10. Standard BASIC numbers and a CODE header."""
    import struct,functools
    need(0<len(code)<=16384,'BUILD FIRST')
    def word(v):return struct.pack('<H',v)
    def block(flag,payload):
        b=bytes([flag])+payload
        return word(len(b)+1)+b+bytes([functools.reduce(op.xor,b,0)])
    def header(kind,size,address,param):
        label=name.split('.')[0][:10].upper().encode('ascii').ljust(10,b' ')
        return block(0,bytes([kind])+label+word(size)+word(address)+word(param))
    def number(n):return str(n).encode()+b'\x0e\x00\x00'+word(n)+b'\0'
    body=b'\xfd '+number(49151)+b':\xef ""\xaf:\xf9 \xc0 '+number(49152)+b'\r'
    basic=b'\x00\x0a'+word(len(body))+body
    return (header(0,len(basic),10,len(basic))+block(255,basic)+
            header(3,len(code),49152,32768)+block(255,code))
