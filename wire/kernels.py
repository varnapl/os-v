"""Generate Z80 scan paths. The complete result can also be assembled on its own."""
def kernels():
    rows=[]
    def emit(*values):
        rows.extend(s if s.endswith(':') or s.startswith(';') else '        '+s for s in values)
    emit('; V-Wire / Varna and Abraham. RAM-resident, non-reentrant. IM2 ISR preserves AF.',
         '; DE=y0:x0 HL=y1:x1. Inclusive, either direction. Clip to 256x192 before calling.',
         '; A=0 -> bank 5, A=$80 -> bank 7 (mapped at $C000). Patch once per frame.',
         'wireBank:','and $80')
    for s in ['xr','xl','yr','yl']:emit('ld (w'+s+'bank+1),a')
    emit('ret','draw:','ld a,h','sub d','jr nc,sorted','ex de,hl','neg','sorted:','ld b,a','ld a,l','sub e','jr c,left',
         'ld c,a','cp b','jp c,wyr','jp wxr','left:','neg','ld c,a','cp b','jp c,wyl','jp wxl')
    # One row carry per eight scanlines. The physical screen selector is never in the hot loop.
    emit('yfix:','ex af,af\'','ld b,8','ld a,l','add a,32','ld l,a','jr c,yfixed',
         'ld a,h','sub b','ld h,a','yfixed:',"ex af,af'",'ret')
    for axis in ['x','y']:
        for way in ['r','l']:
            s='w'+axis+way
            hor=axis=='x'
            def bit(i):return 7-i if way=='r' else i
            step='inc l' if way=='r' else 'dec l'
            emit('; '+s+' / normalized delta, entry point and final partial group',s+':')
            if hor:
                # A line entirely in one byte uses the short path directly.
                emit('ld a,l')
                if way=='l':emit('cpl')
                emit('and 7','inc a','ld ('+s+'tail+1),a','ld a,e','xor l','and $f8','jr nz,'+s+'multi',
                     'ld a,c','inc a','ld ('+s+'count+1),a','ld a,e','and 7','add a,a','add a,16','jr '+s+'lookup',
                     s+'multi:','ld a,l','and $f8','ld l,a','ld a,e','and $f8','sub l')
                if way=='r':emit('neg')
                emit('rrca','rrca','rrca','ld ('+s+'count+1),a','ld a,e','and 7','add a,a')
            else:
                emit('ld a,h','and 7','inc a','ld ('+s+'tail+1),a','ld a,d','xor h','and $f8','jr nz,'+s+'multi',
                     'ld a,b','inc a','ld ('+s+'tail+1),a','ld a,e','and 7','add a,a','add a,128','jr '+s+'lookup',
                     s+'multi:','ld a,d','and $f8','ld l,a','ld a,h','and $f8','sub l','rrca','rrca','rrca',
                     'ld ('+s+'count+1),a','ld a,e','add a,a','add a,a','add a,a','xor d','and $f8','xor d','and 63','add a,a')
            emit(s+'lookup:','ld l,a','ld h,high '+s+'table','ld a,(hl)','inc l','ld h,(hl)','ld l,a','ld ('+s+'go+1),hl',
                 'ld h,high xoff','ld l,e','ld a,(hl)','inc h','ld l,d','or (hl)','inc h','ld h,(hl)','ld l,a',
                 'ld a,h',s+'bank:','xor 0','ld h,a')
            if hor:
                emit('cpl','and 7','inc a','ld d,b','ld e,c','ld b,a',s+'count:','ld c,0')
            else:
                emit('ld d,c','ld e,b',s+'count:','ld b,0',s+'tail:','ld c,0')
            emit('ld a,e','srl a',s+'go:','jp 0')
            if hor:
                for i in range(8):
                    emit(s+str(i)+':',f'set {bit(i)},(hl)','sub d',f'jr c,{s}dy{i}')
                emit(s+'again:',step,'dec c','jr nz,'+s+'0',s+'tail:','ld c,0')
                emit('jr '+s+'short0')
                # Out-of-line slope steps, put close enough to use JR.
                for i in range(8):
                    dst=s+(str(i+1) if i<7 else 'again')
                    emit(f'{s}dy{i}:','add a,e','inc h','djnz '+dst,'call yfix','jp '+dst)
                for i in range(8):
                    emit(f'{s}short{i}:',f'set {bit(i)},(hl)','dec c','ret z')
                    if i!=7:emit('sub d',f'jp nc,{s}short{i+1}','add a,e','inc h',f'djnz {s}short{i+1}','call yfix')
            else:
                for i in range(8):
                    emit(f'{s}short{i}:',f'set {bit(i)},(hl)','dec c','ret z','inc h','sub d',f'jp nc,{s}short{i}','add a,e')
                    if i==7:emit(step,'jp '+s+'short0')
                for i in range(8):
                    for j in range(8):
                        emit(f'{s}_{i}_{j}:',f'set {bit(i)},(hl)','inc h','sub d',f'jr c,{s}dx{i}_{j}')
                    emit(f'{s}_{i}_8:',"ex af,af'",'ld a,l','add a,32','ld l,a',f'jr c,{s}fix{i}',
                         'ld a,h','sub 8','ld h,a',f'{s}fix{i}:',"ex af,af'",f'djnz {s}_{i}_0',f'jp {s}short{i}')
                    for j in range(8):
                        emit(f'{s}dx{i}_{j}:','add a,e')
                        if i==7:emit(step)
                        emit(f'jp {s}_{(i+1)%8}_{j+1}')
            emit('align 256,0',s+'table:')
            if hor:emit('dw '+','.join(s+str(bit(7-k)) for k in range(8)))
            else:
                for k in range(8):emit('dw '+','.join(f'{s}_{bit(7-k)}_{j}' for j in range(8)))
            emit('dw '+','.join(s+'short'+str(bit(7-k)) for k in range(8)))
    emit('align 256,0')
    for name,f in [('xoff',lambda x:x>>3),('scanlo',lambda y:(y&56)*4),('scanhi',lambda y:64+(y&7)+((y&192)>>3))]:
        emit(name+':')
        for k in range(0,256,16):emit('db '+','.join(str(f(n)) for n in range(k,k+16)))
    return '\n'.join(rows)+'\n'
if __name__=='__main__':print(kernels())
