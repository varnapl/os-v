"""OS V / Earth 1.0, single-file V-Bus service after building.
Data: USGS earthquake summary, NASA EONET v3, NOAA SWPC GOES XRS.
Natural Earth public domain coastlines, OS V 4x5 font. Facsimile pages EV1.
"""
import base64
import datetime as dt
import json
import math
import struct
import unicodedata
import urllib.request
import zlib

SERVICE = dict(id='EARTH', title='Earth / USGS NASA NOAA', extensions=['BIN'], kind='CONVERT')
VBUS_API = {'version': 1, 'methods': {
    'QUAKES': {'file':'QUAKES.BIN','schema':'EQ01','input':0,'row':20,'limit':12,'origin':'NET',
               'description':'USGS / UTC seconds, lat/lon E6, depth m, magnitude x100, reserved'},
    'STORMS': {'file':'STORMS.BIN','schema':'ST01','input':0,'row':16,'limit':6144,'origin':'NET',
               'description':'EONET / UTC seconds, lat/lon E6, track index, wind kt (65535 if absent)'},
    'VOLCANOES': {'file':'VOLCANO.BIN','schema':'VO01','input':0,'row':32,'limit':12,'origin':'NET',
                  'description':'EONET open events / UTC seconds, lat/lon E6, 20 ASCII bytes'},
    'SOLAR': {'file':'SOLAR.BIN','schema':'XR01','input':0,'row':8,'limit':6000,'origin':'NET',
              'description':'GOES 0.1-0.8 nm / UTC seconds, X-ray flux in nW/m2'}
}}
# These two assets are inserted by build.py. No host paths in the add-on.
FONT = base64.b64decode('AAAAAAAkJCQAJFpaAAAAWv5a/lp2ruRc4poSJEiaRKhEqrYkJAAAACJEREQiSCQkJEgAqkSqAABE7kQAAAAAJEgAAO4AAAAAAAAkEhIkSIhumpqabiRsJCR+7hJuiP7uEm4S7pqa/hIS/ojuEu5miO6abv4SIkREbppumm5umn4SbAAkACQAACQAJEgiRIhEIgD+AP4AiEQiRIjsEiQAJGSavoh2ZJqe+prsmuya7HaIiIh27Jqamuz+iOyI/v6I7IiIdoi6mnaamv6amn4kJCR+chISmmSaqsyqmoiIiIj+mv76mpqc2rqammSamppk7JrsiIhkmpq+duya7KqadohkEux+JCQkJJqamppumpqaamSamvr+mpqaZJqamppkJCT+EiRI/mxISEhsiIhEIhJmIiIiZkSqAAAAAAAAAP5IJAAAAABmlpp+iIjsmuwAdoiIdhISdpp2AGT6jGY2RO5ERAB2mnJsiIjsmpokACQkJBIAEhJsiJiqzLpMRERENgDq/rqaAOyampoAZJqaZADsmuyIAGaadhIAdoiIiAB2xDLsRO5ERDYAmpqadgCamqpEAJqa/moAmmRqkACamnIcAP4kSP42JIgkNiQkJCQkzEQiRMwAVqoMAP7+/v7+')
COASTS = json.loads(zlib.decompress(base64.b64decode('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')))
EONET = 'https://eonet.gsfc.nasa.gov/api/v3/events?category='
URLS = (
    'https://earthquake.usgs.gov/earthquakes/feed/v1.0/summary/2.5_day.geojson',
    EONET+'severeStorms&status=all&days=60&limit=12',
    EONET+'volcanoes&status=open&limit=12',
    'https://services.swpc.noaa.gov/json/goes/primary/xrays-1-day.json',
)
TITLES = ('USGS / QUAKES', 'NASA / STORMS', 'NASA / VOLCANOES', 'NOAA / SOLAR X-RAY')
LIMIT = 12


def fetch(topic):
    req = urllib.request.Request(URLS[topic],headers={'User-Agent':'OSV-Earth/1.0 (spectrumv.pl)'})
    with urllib.request.urlopen(req,timeout=4) as response:
        data = response.read(1500001)
    if len(data)>1500000:
        raise ValueError('FEED TOO LARGE')
    return json.loads(data)


def ascii_label(text):
    text = unicodedata.normalize('NFKD',str(text)).encode('ascii','ignore').decode()
    return ''.join(ch if ' ' <= ch <= '~' else ' ' for ch in text.upper())


def textstrip(text,width=32,scale=1,align='left'):
    raw = bytearray(width*5*scale)
    string = ascii_label(text)[:width*8//(5*scale)]
    x = 0 if align=='left' else width*8-len(string)*scale*5
    for ch in string:
        idx = (ord(ch if ' ' <= ch <= '~' else '?')-32)*5
        for y in range(5*scale):
            for i in range(4*scale):
                if FONT[idx+y//scale] & (128>>(i//scale)):
                    raw[y*width+(x+i)//8] |= 128>>((x+i)&7)
        x += 5*scale
    return raw


def coord(x,letters):
    return f'{abs(x):.2f}'+letters[x<0]


def stamp(t):
    return dt.datetime.fromisoformat(t.replace('Z','+00:00')).astimezone(dt.timezone.utc)


def safe_point(pair):
    x,y = map(float,pair[:2])
    if not -180<=x<=180 or not -90<=y<=90:
        raise ValueError('INVALID LOCATION')
    return x,y


def utc(t):
    return t.strftime('%d %b %Y'),t.strftime('%H:%M UTC')


class Page:
    def __init__(self,topic,title,big,rows,subtitle):
        self.topic=topic
        self.title=title
        self.panel=bytearray(18*60)
        def put(row,txt):
            self.panel[row*60:(row+1)*60]=textstrip(' '+txt,12)
        put(0,subtitle)
        large=textstrip(big,11,2)
        for i in range(10):
            # Z80 writes eight scanlines followed by two in the next cell.
            start=120+i*12+1
            self.panel[start:start+11]=large[i*11:i*11+11]
        for i,(label,value) in enumerate(rows):
            put(5+i*3,label)
            put(6+i*3,value)
        self.lines=[]
        self.dots=[]
        self.path=[]

    def pack(self,index,total):
        # Numeric counters, fixed UI footprint, bounded XY before crossing the wire.
        if not 1<=len(self.path)<=144 or not 1<=len(self.lines)<=598:
            raise ValueError('BAD PLOT')
        if any(not (14<=x<=145 and 23<=y<=152) for x,y in self.path):
            raise ValueError('MARKER OUT OF VIEW')
        if any(not(0<=x<160 and 8<=y<168) for x,y in self.dots+[p for line in self.lines for p in line]):
            raise ValueError('VECTOR OUT OF VIEW')
        self.dots=self.dots[:(2392-len(self.lines)*4)//2]
        header=struct.pack('<3s5BHH4x',b'EV1',self.topic,index,total,len(self.path),0,len(self.lines),len(self.dots))
        mast=(' EARTH   /   '+TITLES[self.topic]).ljust(43)+f'{index+1:02d} / {total:02d}'
        xy=lambda seq: bytes(v for point in seq for v in point)
        data=(header+textstrip(mast)+textstrip(' '+' '.join(str(self.title).split()))+self.panel+
              xy(self.path).ljust(288,bytes(1))+xy(p for line in self.lines for p in line)+xy(self.dots))
        if len(data)>4096:
            raise ValueError('PAGE TOO LARGE')
        return data.ljust(4096,bytes(1))


def reduce_path(points,tol):
    if len(points)<=2:
        return points
    x,y=points[0]
    dx,dy=points[-1][0]-x,points[-1][1]-y
    den=max(1,dx*dx+dy*dy)
    def distance(p):
        a,b=p[0]-x,p[1]-y
        t=max(0,min(1,(a*dx+b*dy)/den))
        return math.hypot(a-t*dx,b-t*dy)
    best,i=max((distance(p),i) for i,p in enumerate(points[1:-1],1))
    if best<=tol:
        return [points[0],points[-1]]
    return reduce_path(points[:i+1],tol)[:-1]+reduce_path(points[i:],tol)


def route(points):
    # These are screen samples, not additional observations.
    seq=[]
    for (x,y),(u,v) in zip(points,points[1:]):
        n=max(abs(u-x),abs(v-y))
        for i in range(n):
            seq.append((round(x+(u-x)*i/n),round(y+(v-y)*i/n)))
    seq.append(points[-1])
    if len(seq)>144:
        seq=[seq[round(i*(len(seq)-1)/143)] for i in range(144)]
    return seq


def globe(page,focus,others=(),track=()):
    lon,lat=focus
    s,c=math.sin(math.radians(lat)),math.cos(math.radians(lat))
    def project(p):
        a=math.radians(p[0]-lon)
        b=math.radians(p[1])
        u,v,w=math.cos(b)*math.sin(a),math.sin(b),math.cos(b)*math.cos(a)
        return u,s*w-c*v,s*v+c*w
    trail=[]
    for p in reversed(track):
        x,y,z=project(p)
        if z<.12:break
        trail.append((x,y))
    trail.reverse()
    scale=1 if not trail else max(1,min(12,.87/max([math.hypot(x,y) for x,y in trail]+[.01])))
    radius=73
    def point(u,v):
        return 80+round(radius*scale*u),88+round(radius*scale*v)
    def on(p):
        u,v,w=project(p)
        if w>=0 and (u*u+v*v)*scale*scale<=1.00001:return point(u,v)
    def linepath(points):
        page.lines.extend((a,b) for a,b in zip(points,points[1:]) if a!=b)
    rim=[(80+round(radius*math.cos(i*math.tau/64)),88+round(radius*math.sin(i*math.tau/64))) for i in range(65)]
    linepath(rim)
    # North-up orthographic projection. Split on the invisible hemisphere.
    paths=[]
    for chain in COASTS:
        run=[]
        for p in chain:
            q=on(p)
            if q is None:
                if len(run)>1:paths.append(run)
                run=[]
            elif not run or run[-1]!=q:run.append(q)
        if len(run)>1:paths.append(run)
    if trail:
        path=[point(x,y) for x,y in trail]
        page.path=route(path)
        linepath(reduce_path(path,.65))
        for x,y in path:
            page.dots.extend([(x,y-1),(x,y+1),(x-1,y),(x+1,y)])
    else:
        page.path=[(80,88)]
    for p in others:
        q=on(p)
        if q and q!=(80,88):
            x,y=q
            page.dots.extend([(x,y),(x-1,y),(x+1,y),(x,y-1),(x,y+1)])
    for i in range(4,9):
        page.dots.extend([(80+i,88),(80-i,88),(80,88+i),(80,88-i)])
    page.dots.append((80,88))
    # Simplify after projection and reserve space for the reticle and grid.
    for tol in (.63,.9,1.3,1.9,3.0,5.0):
        polylines=[reduce_path(p,tol) for p in paths]
        if len(page.lines)+sum(len(p)-1 for p in polylines)<=436:break
    for path in polylines:linepath(path)
    grid=set()
    gap=30 if scale<2 else 10 if scale<5 else 3
    for longitude in range(-180,180,gap):
        for latitude in range(-87,88,3 if scale<2 else 1):
            q=on((longitude,latitude))
            if q:grid.add(q)
    for latitude in range(-90+gap,90,gap):
        for longitude in range(-180,180,4 if scale<2 else 1):
            q=on((longitude,latitude))
            if q:grid.add(q)
    if trail and scale>1.3:
        # Locate a zoomed storm on a small, unzoomed hemisphere. Never
        # place its rim under the animated marker, even on a curling track.
        candidates=[(x,y) for x in (38,122) for y in (46,130)]
        def space_to_track(o):
            return min(math.hypot(o[0]-x,o[1]-y) for x,y in page.path)
        centre=max(candidates,key=space_to_track)
        if space_to_track(centre)>39:
            cx,cy=centre
            def outside(q):return math.hypot(q[0]-cx,q[1]-cy)>25
            page.lines=[(p,q) for p,q in page.lines if outside(p) and outside(q)]
            grid={p for p in grid if outside(p)}
            inset=set()
            for chain in COASTS:
                for p in chain:
                    u,v,w=project(p)
                    if w>0:inset.add((cx+round(u*21),cy+round(v*21)))
            dots=sorted(inset)
            if len(dots)>320:dots=[dots[i*len(dots)//320] for i in range(320)]
            outline=[(cx+round(24*math.cos(i*math.tau/40)),cy+round(24*math.sin(i*math.tau/40))) for i in range(41)]
            linepath(outline)
            for i in range(-3,4):
                page.dots.extend([(cx+i,cy),(cx,cy+i)])
            page.dots.extend(dots)
    grid=sorted(grid)
    space=max(0,(2392-len(page.lines)*4)//2-len(page.dots))
    if len(grid)>space:grid=[grid[i*len(grid)//space] for i in range(space)]
    page.dots.extend(grid)
    return page


def quake_rows(data):
    events=[]
    for f in data['features'][:1024]:
        try:
            p=f['properties']
            if p.get('type')!='earthquake':continue
            lon,lat,depth=f['geometry']['coordinates']
            x,y=safe_point((lon,lat))
            when=dt.datetime.fromtimestamp(p['time']/1000,dt.timezone.utc)
            mag=float(p['mag'])
            if not math.isfinite(mag) or mag<2.5 or not math.isfinite(depth):continue
            events.append((mag,when,x,y,depth,p.get('place') or 'EPICENTRE'))
        except (ValueError,TypeError,KeyError,OverflowError,OSError):continue
    events.sort(key=lambda e:e[:2],reverse=True)
    return events


def earthquakes(data):
    events=quake_rows(data)
    for mag,t,x,y,depth,title in events[:LIMIT]:
        date,hour=utc(t)
        yield globe(Page(0,title,'M '+f'{mag:.1f}',[
            ('DEPTH',f'{depth:.1f} KM'),('EVENT / UTC',date+' '+hour[:5]),
            ('LAT / LON',coord(y,'NS')+' '+coord(x,'EW')),('USGS / 24H',f'{len(events)} AT M2.5+')], 'MAGNITUDE'),
            (x,y),[(e[2],e[3]) for e in events[:32]])


def event_rows(data,topic):
    events=[]
    for event in data['events'][:LIMIT]:
        points=[]
        for g in event.get('geometry',[])[:512]:
            try:
                if g.get('type')!='Point':continue
                points.append((stamp(g['date']),safe_point(g['coordinates']),g))
            except (ValueError,TypeError,KeyError,AttributeError):continue
        points.sort(key=lambda item:item[0])
        if points and (topic==2 or len(points)>1):
            events.append((points,event))
    events.sort(key=lambda item:item[0][-1][0],reverse=True)
    return events


def eonet(data,topic):
    events=event_rows(data,topic)
    for points,event in events:
        t,(x,y),_=points[-1]
        date,hour=utc(t)
        title=event.get('title','NASA EONET')
        if topic==1:
            winds=[float(g['magnitudeValue']) for _,_,g in points if g.get('magnitudeUnit')=='kts'
                   and isinstance(g.get('magnitudeValue'),(int,float)) and 0<=g['magnitudeValue']<=500]
            value=f'{max(winds):.0f} KT' if winds else 'N/A'
            page=Page(1,title,value,[('TRACK START',utc(points[0][0])[0]),('LAST FIX UTC',date+' '+hour[:5]),
                  ('LAST LAT / LON',coord(y,'NS')+' '+coord(x,'EW')),('EONET / 60 DAYS',f'{len(points)} FIXES')],'PEAK WIND')
            yield globe(page,(x,y),track=[p for _,p,_ in points])
        else:
            page=Page(2,title,'OPEN',[('OBSERVATION',date),('LATITUDE',coord(y,'NS')),
                      ('LONGITUDE',coord(x,'EW')),('SOURCE','NASA EONET')],'REPORT STATUS')
            yield globe(page,(x,y),[p[-1][1] for p,e in events])


def sun_rows(data):
    # The long GOES XRS channel, averaged by the provider over a minute.
    # Gaps remain unconnected. Each horizontal bucket preserves the peak.
    samples={}
    for entry in data[:6000]:
        try:
            if entry.get('energy')!='0.1-0.8nm':continue
            t=stamp(entry['time_tag'])
            f=float(entry['flux'])
            if 0<f<1:samples[t]=f
        except (TypeError,ValueError,KeyError,AttributeError):continue
    return samples


def solar(data):
    samples=sun_rows(data)
    if len(samples)<2:return
    end=max(samples)
    for hours in (24,6,1):
        window=hours*3600
        start=end-dt.timedelta(seconds=window)
        pts=[(t,v) for t,v in sorted(samples.items()) if t>=start]
        if len(pts)<2:continue
        peak=max(v for t,v in pts)
        low=min(-1,max(-10,math.floor(math.log10(min(v for t,v in pts))-.04)))
        high=max(low+1,math.ceil(math.log10(peak)+.04))
        def fmt(f):return f'{f:.2E}'
        title='GOES  '+end.strftime('%d %b  %H:%M UTC')+'  /  '+str(hours)+'H  /  PEAK PER BIN'
        p=Page(3,title,str(hours)+' H',[('LATEST W/M2',fmt(pts[-1][1])),('PEAK W/M2',fmt(peak)),
               ('BAND','0.1-0.8 NM'),('Y / LOG W/M2',f'1E{low} TO 1E{high}')],'GOES  /  XRAY')
        for j in range(high-low+1):
            y=round(148-120*j/(high-low))
            p.dots.extend((x,y) for x in range(16,145,4))
            p.lines.append(((10,y),(14,y)))
        for x in range(16,145,32):p.dots.extend((x,y) for y in range(28,149,6))
        vals={}
        for t,v in pts:
            x=16+int((t-start).total_seconds()*128/window)
            if x not in vals:vals[x]=(v,t,t)
            else:vals[x]=(max(vals[x][0],v),vals[x][1],t)
        last=None
        for x,(v,first,final) in sorted(vals.items()):
            y=max(28,min(148,round(148-(math.log10(v)-low)*120/(high-low))))
            if last and (first-until).total_seconds()<=90:p.lines.append((last,(x,y)))
            p.dots.append((x,y))
            p.path.append((x,y))
            last=(x,y)
            until=final
        yield p


def records(topic,feed):
    # The same validated rows as the UI, in fixed point for the Z80.
    def location(t,x,y):
        return int(t.timestamp()),round(y*1e6),round(x*1e6)
    if topic==0:
        for mag,t,x,y,depth,_ in quake_rows(feed)[:LIMIT]:
            yield struct.pack('<IiiihH',*location(t,x,y),round(depth*1000),round(mag*100),0)
    elif topic==3:
        for t,flux in sorted(sun_rows(feed).items()):
            yield struct.pack('<II',int(t.timestamp()),round(flux*1e9))
    else:
        for i,(points,event) in enumerate(event_rows(feed,topic)):
            if topic==1:
                for t,(x,y),g in points:
                    v=g.get('magnitudeValue')
                    wind=round(v) if (g.get('magnitudeUnit')=='kts' and
                                      isinstance(v,(int,float)) and 0<=v<=500) else 65535
                    yield struct.pack('<IiiHH',*location(t,x,y),i,wind)
            else:
                t,(x,y),_=points[-1]
                title=ascii_label(event.get('title','NASA EONET')).encode('ascii')
                yield struct.pack('<Iii20s',*location(t,x,y),title)


def run(name,data):
    if name!='VIEW.BIN':
        files=('QUAKES.BIN','STORMS.BIN','VOLCANO.BIN','SOLAR.BIN')
        if name not in files or data:raise ValueError('EXPECTED DATA FILE WITHOUT INPUT')
        topic=files.index(name)
        blob=b''.join(records(topic,fetch(topic)))
        return dict(type='files',entries=[dict(name=name,size=len(blob))]),blob
    if name!='VIEW.BIN' or len(data)!=1 or data[0]>=4:raise ValueError('USE VIEW.BIN 0..3')
    mode=data[0]
    feed=fetch(mode)
    pages=list(earthquakes(feed) if mode==0 else solar(feed) if mode==3 else eonet(feed,mode))
    if not pages:raise ValueError('NO OBSERVATIONS')
    blob=b''.join(p.pack(i,len(pages)) for i,p in enumerate(pages))
    return dict(type='files',entries=[dict(name='VIEWS.BIN',size=len(blob))]),blob
