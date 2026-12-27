"""V-Bus DATA/1. Standard library only, shared with the public SDK."""
import ast
import re
import struct

HEADER = struct.Struct('<3sB4sHHHH')
LIMIT = 2*1024*1024
FIELDS = {'file','schema','input','row','limit','origin','description'}


def validate(api, extensions):
    if (type(api) is not dict or set(api)!={'version','methods'}
            or type(api['version']) is not int or api['version']!=1
            or type(api['methods']) is not dict or not 1<=len(api['methods'])<=16):
        raise ValueError('EXPECTED VBUS_API VERSION 1 AND 1..16 METHODS')
    for key, m in api['methods'].items():
        if not (isinstance(key,str) and re.fullmatch('[A-Z][A-Z0-9_]{0,11}',key)
                and isinstance(m,dict) and set(m)==FIELDS
                and all(type(m[f]) is int for f in ('input','row','limit'))
                and all(type(m[f]) is str for f in ('file','schema','origin','description'))
                and re.fullmatch(r'[A-Z0-9][A-Z0-9_-]{0,30}\.[A-Z0-9]{1,5}',m['file'])
                and (not extensions or m['file'].split('.')[1] in extensions)
                and re.fullmatch('[A-Z][A-Z0-9]{3}',m['schema'])
                and 0<=m['input']<=4015 and 1<=m['row']<=4080 and 1<=m['limit']<=65535
                and m['row']*m['limit']<=LIMIT and m['origin'] in ('LOCAL','NET')
                and 1<=len(m['description'])<=96
                and m['description'].isascii() and m['description'].isprintable()):
            raise ValueError('INVALID DATA/1 METHOD')
    if len({m['file'] for m in api['methods'].values()})!=len(api['methods']):
        raise ValueError('USE A DISTINCT FILE FOR EACH METHOD')
    return api['methods']


def methods(tree, extensions):
    """Read an optional literal assignment. Never import an inspected plugin."""
    nodes=[n for n in tree.body if isinstance(n,ast.Assign) and
           any(isinstance(t,ast.Name) and t.id=='VBUS_API' for t in n.targets)]
    if not nodes:return {}
    if len(nodes)!=1 or len(nodes[0].targets)!=1:
        raise ValueError('DECLARE VBUS_API ONCE')
    try:
        for node in ast.walk(nodes[0].value):
            if isinstance(node,ast.Dict) and len(node.keys)!=len(ast.literal_eval(node)):
                raise ValueError('DUPLICATE KEY')
        api=ast.literal_eval(nodes[0].value)
    except (ValueError,TypeError,SyntaxError,RecursionError):
        raise ValueError('VBUS_API MUST BE A LITERAL') from None
    return validate(api,extensions)


def info(key, table):
    lines=['VD1 '+key+' READ']
    for name,m in sorted(table.items()):
        lines.append('{0} {schema} {input} {row} {limit} {origin} {description}'.format(name,**m))
    return '\n'.join(lines).encode('ascii')


def page(method, data, index):
    size=method['row']
    per=(4096-HEADER.size)//size
    if not isinstance(data,bytes) or len(data)%size or len(data)>method['limit']*size:
        raise ValueError('BAD DATA/1 RESPONSE')
    total=len(data)//size
    start=per*index
    if index<0 or (index and start>=total):
        raise IndexError('BAD PAGE')
    end=min(total,start+per)
    return HEADER.pack(b'VD1',int(end==total),method['schema'].encode('ascii'),
                       size,total,start,end-start)+data[start*size:end*size]


def unpack(packet, schema, size):
    """Reference receiver. Check schema, flags and bounds before using rows."""
    if not HEADER.size<=len(packet)<=4096:
        raise ValueError('BAD DATA/1 LENGTH')
    magic,last,tag,width,total,start,n=HEADER.unpack_from(packet)
    if (magic!=b'VD1' or tag!=schema.encode('ascii') or width!=size or not 1<=width<=4080
            or total*width>LIMIT or start+n>total or (not n and total)
            or start%((4096-HEADER.size)//width) or n!=min(total-start,(4096-HEADER.size)//width)
            or last!=int(start+n==total) or len(packet)!=HEADER.size+n*width):
        raise ValueError('BAD DATA/1 PAGE')
    return (start,total,last,packet[HEADER.size:])
