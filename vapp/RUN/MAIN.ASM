; Vector Run. Assemble from the VAPP SDK root. VAPP entry in bank 0.
; Gate calls happen before the first race and between runs only.
        org $c000
        di
        im 1
        ld hl,image
        ld de,$8100
        ld bc,finish-$8100
        ldir
        jp boot
image:
        disp $8100
boot:   ld (restore+1),sp
        ld sp,$bff0
        call V_PRESENT
        jp nz,restore
        xor a
        out ($fe),a
        ld hl,$bd00
        ld de,$bd01
        ld bc,256
        ld (hl),$be
        ldir
        ld a,$c9
        ld ($bebe),a
        ; Asset is small and independently editable. Reject corrupt slots.
        ld hl,asset
        ld de,V_DATA
        ld bc,assetEnd-asset
        ldir
        ld bc,assetEnd-asset
        call V_LOAD_ASSET
        jp c,failed
        ld a,b
        or a
        jp nz,failed
        ld a,c
        cp 14
        jp nz,failed
        ld de,limits
        ld b,14
.check: ld a,(de)
        cp (hl)
        jp c,failed
        inc hl
        inc de
        djnz .check
        ld hl,V_DATA
        ld de,course
        ld bc,14
        ldir
        ; All five headings share the same camera. Keep the compact wire
        ; format both locally and in VMEM, including on replay.
        ld a,(craft)
        ld hl,cameras
        ld c,headings
        call VG_BATCH
        jp c,failed
        call keepPoses
        ld hl,cacheName
        ld de,poses
        call VM_PUT
        jp c,failed
        ; Request exactly two rows with the form. Save the bitmap parts
        ; directly, without flashing the scratch form on the live screen.
        ld a,(goal)
        add a,'1'
        ld (hintRow),a
        ld hl,form
        ld bc,endLayout-layout
        call VB_SEND
        jp c,failed
        ld hl,4+2*289
        or a
        sbc hl,bc
        jp nz,failed
        ld a,(V_DATA+3)
        cp 2
        jp nz,failed
        ld a,(V_DATA+4)
        or a
        jp nz,failed
        ld a,(V_DATA+4+289)
        dec a
        ld hl,goal
        cp (hl)
        jp nz,failed
        ld hl,V_DATA+5
        ld de,mast
        ld bc,256
        ldir
        ld hl,V_DATA+5+289
        ld de,hint
        ld bc,256
        ldir
        jr restart

replay: call mainPage
        ld hl,cacheName
        call VM_GET
        jp c,failed
        ld a,headings
        call VG_CHECK_BATCH
        jp c,failed
        call keepPoses
restart:
        xor a
        ld (front),a
        ld (step),a
        ld (phase),a
        ld (tilt),a
        ld (flash),a
        ld a,(laps)
        inc a
        add a,a
        add a,a
        add a,a
        ld (total),a
        ld a,3
        ld (hull),a
        ld a,128
        ld (shipX),a
        ld a,(ink)
        ld hl,colours
        call lookup
        ld (tint),a
        ld a,(width)
        ld hl,gap
        call lookup
        ld (radius),a
        ld a,(speed)
        add a,2
        ld (pace),a
        ld a,$17
        call page
        ld a,$40
        call decorate
        ld a,$c0
        call decorate
        ; Gate no longer used. Interrupt handler is a private RET.
frame:  call controls
        call advance
        ld a,(front)
        xor $80
        ld (front),a
        call Fastline.set_screen
        call erase
        call drawTrack
        call drawShip
        call indicators
        call sync
        ld a,(front)
        rlca
        rlca
        rlca
        rlca
        or $17
        call page
        ld a,(hull)
        or a
        jr z,lost
        ld a,(total)
        ld b,a
        ld a,(step)
        cp b
        jr c,frame
        ld a,'3'
        jr result
lost:   ld a,'4'
result: ld (resultRow),a
        ld a,(front)
        or a
        jr z,.primary
        ld hl,$c000
        ld de,$4000
        ld bc,6912
        ldir
.primary:
        call mainPage
        xor a
        out ($fe),a
        ; A single packed VGUI line. Draw at the centre, not at the
        ; row in the scratch form. This avoids a second result banner.
        ld hl,resultCmd
        call VB_QUERY
        jp c,failed
        ld hl,4+1+288
        or a
        sbc hl,bc
        jp nz,failed
        ld hl,V_DATA+5
        ld de,$4860
        call putrow
        ld hl,$5960
        ld b,32
.attr:  ld (hl),96
        inc hl
        djnz .attr
.wait:  call space
        ld a,$7f
        in a,($fe)
        bit 2,a
        jp z,replay
        ld a,$ef
        in a,($fe)
        bit 0,a
        jp z,replay
        in a,($1f)
        cp 32
        jr nc,.wait
        bit 4,a
        jr z,.wait
        jp replay

failed: ld a,2
        out ($fe),a
.wait:  call space
        jr .wait
space:  ld a,$7f
        in a,($fe)
        rra
        ret c
quit:   xor a
        out ($fe),a
        call mainPage
restore:ld sp,0
        ret

mainPage:
        di
        im 1
        ld a,$3f
        ld i,a
        ld a,$10
page:   ld bc,$7ffd
        out (c),a
        ret
sync:   ld a,$bd
        ld i,a
        im 2
        ei
        halt
        di
        ret
lookup: ld e,a
        ld d,0
        add hl,de
        ld a,(hl)
        ret
controls:
        call space
        ld a,$df
        in a,($fe)
        cpl
        and 3
        ld b,a
        ld a,$ef
        in a,($fe)
        cpl
        rrca
        rrca
        rrca
        and 3
        or b
        ld b,a
        in a,($1f)
        cp 32
        jr nc,.keys
        and 3
        or b
        ld b,a
.keys:  ld a,b
        cp 1
        jr z,.right
        cp 2
        jr z,.left
        xor a
        ld (tilt),a
        ret
.right: ld a,(tilt)
        cp 1
        ld a,1
        jr nz,.bank
        inc a
.bank:  ld (tilt),a
        ld a,(shipX)
        cp 221
        ret nc
        add a,4
        ld (shipX),a
        ret
.left:  ld a,(tilt)
        cp -1
        ld a,-1
        jr nz,.turn
        dec a
.turn:  ld (tilt),a
        ld a,(shipX)
        cp 36
        ret c
        sub 4
        ld (shipX),a
        ret

advance:
        ld a,(flash)
        or a
        jr z,.next
        dec a
        ld (flash),a
        jr nz,.next
        out ($fe),a
.next:  ld a,(step)
        and 7
        ld hl,route
        call lookup
        sub 2
        ld (lane),a
        ld hl,phase
        ld a,(pace)
        add a,(hl)
        ld (hl),a
        cp 128
        ret c
        ; Use the precise gate position at the plane of the pilot.
        ld a,127
        ld (hl),a
        ld a,40
        call centre
        ld b,a
        ld a,(shipX)
        sub b
        jr nc,.abs
        neg
.abs:   ld b,a
        ld a,(radius)
        cp b
        ld a,0
        jr c,.outside
        inc a
.outside:
        ld hl,goal
        xor (hl)
        jr nz,.passed
        ld hl,hull
        dec (hl)
        ld a,5
        ld (flash),a
        ld a,2
        out ($fe),a
.passed:
        ld hl,step
        inc (hl)
        xor a
        ld (phase),a
        ld a,(step)
        and 7
        ld hl,route
        call lookup
        sub 2
        ld (lane),a
        ret

; lane in -2..2. A is the perspective scale, result x=128+lane*A.
centre: ld b,a
        ld a,(lane)
        or a
        ld a,128
        ret z
        ld a,(lane)
        bit 7,a
        jr z,.pos
        neg
        ld c,a
        ld a,b
        neg
        ld b,a
        ld a,c
.pos:   dec a
        ld a,b
        jr z,.once
        add a,a
.once:  add a,128
        ret

; Draw inside rows 2..21 only. The first and last text bands stay put.
decorate:
        ld (base),a
        ld h,a
        ld l,0
        ld d,a
        ld e,1
        ld bc,6143
        ld (hl),0
        ldir
        ld a,(base)
        add a,24
        ld h,a
        ld l,0
        ld d,a
        ld e,1
        ld (hl),5
        ld bc,767
        ldir
        ld a,(base)
        ld d,a
        ld e,$40
        ld hl,sky
        call putrow
        ld a,(base)
        ld d,a
        ld e,$60
        ld hl,sky+256
        call putrow
        ld a,(base)
        ld d,a
        ld e,0
        ld hl,mast
        call putrow
        ld a,(base)
        add a,16
        ld d,a
        ld e,$e0
        ld hl,hint
        call putrow
        ld a,(base)
        add a,24
        ld h,a
        ld l,0
        ld b,32
.top:   ld (hl),71
        inc hl
        djnz .top
        ld b,32
.hud:   ld (hl),68
        inc hl
        djnz .hud
        ld l,33
        ld (hl),67
        inc l
        ld (hl),67
        inc l
        ld (hl),67
        ld l,58
        ld b,5
.next:  ld (hl),70
        inc l
        djnz .next
        ld l,64
        ld b,64
.sky:   ld (hl),65
        inc l
        djnz .sky
        inc h
        inc h
        ld l,64
        ld b,128
.player:ld a,(tint)
        ld (hl),a
        inc hl
        djnz .player
        ld l,$e0
        ld b,32
.foot:  ld (hl),68
        inc hl
        djnz .foot
        ret
; HL = V_DATA, BC = checked packet size. The race needs visible
; built-in poses only. Build five pointers once, preserve BC for VM_PUT.
keepPoses:
        ld hl,headings*(1+4*24)
        or a
        sbc hl,bc
        jp c,failed
        push bc
        ld hl,V_DATA
        ld de,poses
        ldir
        ld hl,poses
        ld de,poseTable
        ld b,headings
.next:  ld a,(hl)
        dec a
        cp 24
        jp nc,failed
        ld a,l
        ld (de),a
        inc de
        ld a,h
        ld (de),a
        inc de
        ld a,(hl)
        add a,a
        add a,a
        inc a
        add a,l
        ld l,a
        jr nc,.same
        inc h
.same:  djnz .next
        pop bc
        ret

putrow: ld b,8
.next:  push bc
        push de
        ld bc,32
        ldir
        pop de
        inc d
        pop bc
        djnz .next
        ret
; Clear playfield by PUSH burst under DI. 18 rows x 8 scanlines.
erase:  ld (.restore+1),sp
        ld a,(front)
        add a,$40
        ld (base),a
        ld h,a
        ld l,0
        ld de,0
        ld b,8
.first: inc h
        ld sp,hl
        dup 64
        push de
        edup
        dec b
        jp nz,.first
        ld b,8
.second:inc h
        ld sp,hl
        dup 128
        push de
        edup
        dec b
        jp nz,.second
        ld b,8
        ld l,$c0
.last:  ld sp,hl
        dup 96
        push de
        edup
        inc h
        dec b
        jp nz,.last
.restore: ld sp,0
        ret
; Four vanishing lines and transverse road sleepers. Coordinates are
; clipped by construction. A gate is an opening, a barrier is closed.
drawTrack:
        ld de,$206f
        ld hl,$ae03
        call Fastline.draw
        ld de,$2091
        ld hl,$aefd
        call Fastline.draw
        ld de,$2070
        ld hl,$ae18
        call Fastline.draw
        ld de,$2090
        ld hl,$aee8
        call Fastline.draw
        ld de,$200c
        ld hl,$20f3
        call horizontal
        ld a,(phase)
        and 31
        ld (sleepPos),a
        ld b,4
.rungs: push bc
        ld a,(sleepPos)
        ld hl,perspective
        call lookup
        ld d,a
        sub 32
        ld b,a
        srl a
        srl a
        ld c,a
        ld a,b
        sub c
        add a,17
        ld l,a
        neg
        add a,128
        ld e,a
        ld a,128
        add a,l
        ld l,a
        call horizontal
        ld hl,sleepPos
        ld a,(hl)
        add a,32
        ld (hl),a
        pop bc
        djnz .rungs
        ld a,(phase)
        ld hl,perspective
        call lookup
        ld (bottom),a
        ld a,(phase)
        rrca
        rrca
        and 31
        add a,9
        call centre
        ld c,a
        ld a,(phase)
        ld e,a
        ld d,0
        ld hl,halfWidth
        ld a,(width)
        or a
        jr z,.scaled
        ld a,128
        add a,l
        ld l,a
        jr nc,.scaled1
        inc h
.scaled1:
        ld a,(width)
        cp 2
        jr nz,.scaled
        ld a,128
        add a,l
        ld l,a
        jr nc,.scaled
        inc h
.scaled:add hl,de
        ld a,(hl)
        ld b,a

        ld a,c
        sub b
        ld (west),a
        ld a,c
        add a,b
        ld (east),a
        ld a,(phase)
        srl a
        srl a
        add a,6
        ld b,a
        ld a,(bottom)
        sub b
        cp 33
        jr nc,.inside
        ld a,33
.inside:
        ld (topY),a
        call recolour
        ld a,(west)
        ld b,a
        call upright
        ld a,(east)
        ld b,a
        call upright
        ld a,(topY)
        call beam
        ld a,(topY)
        inc a
        call beam
        ld a,(goal)
        or a
        ret z
        ld a,(bottom)
        call beam
        ld a,(bottom)
        ld h,a
        ld a,(topY)
        ld d,a
        ld a,(west)
        ld l,a
        ld a,(east)
        ld e,a
        call Fastline.draw
        ld a,(bottom)
        ld h,a
        ld a,(topY)
        ld d,a
        ld a,(west)
        ld e,a
        ld a,(east)
        ld l,a
        jp Fastline.draw
beam:   ld d,a
        ld a,(east)
        ld l,a
        ld a,(west)
        ld e,a
; D = y, E = left, L = right. Span is at least 12 pixels wide.
; Preserve end pixels for any vertical already drawn on the same row.
horizontal:
        ld c,l
        ld a,e
        and 7
        ld hl,leftMasks
        add a,l
        ld l,a
        jr nc,.ls
        inc h
.ls:    ld b,(hl)
        ld a,c
        and 7
        ld hl,rightMasks
        add a,l
        ld l,a
        jr nc,.rs
        inc h
.rs:    ld a,(hl)
        ex af,af'
        ld a,d
        and $c0
        rrca
        rrca
        rrca
        ld h,a
        ld a,d
        and 7
        or h
        ld h,a
        ld a,(base)
        or h
        ld h,a
        ld a,d
        and $38
        add a,a
        add a,a
        ld l,a
        ld a,e
        rrca
        rrca
        rrca
        and 31
        ld e,a
        or l
        ld l,a
        ld a,(hl)
        or b
        ld (hl),a
        inc hl
        ld a,c
        rrca
        rrca
        rrca
        and 31
        sub e
        dec a
        jr z,.end
        ld b,a
.mid:   ld (hl),255
        inc hl
        djnz .mid
.end:   ex af,af'
        or (hl)
        ld (hl),a
        ret
leftMasks: db 255,127,63,31,15,7,3,1
rightMasks: db 128,192,224,240,248,252,254,255
upright:
        ld a,(bottom)
        ld h,a
        ld a,(topY)
        ld d,a
        ld e,b
        ld l,b
        jp Fastline.draw

; Remember the exact attribute rectangle independently for each bank.
recolour:
        ld ix,lastMain
        ld a,(front)
        or a
        jr z,.which
        ld ix,lastAlt
.which: ld a,(ix+2)
        or a
        jr z,.new
        ld l,(ix+0)
        ld h,(ix+1)
        ld c,(ix+2)
        ld b,(ix+3)
        ld a,5
        call paint
.new:   ld a,(west)
        srl a
        srl a
        srl a
        ld e,a
        ld a,(east)
        srl a
        srl a
        srl a
        sub e
        inc a
        ld c,a
        ld a,(topY)
        and $f8
        ld l,a
        ld h,0
        add hl,hl
        add hl,hl
        ld d,0
        add hl,de
        ld a,(base)
        add a,24
        add a,h
        ld h,a
        ld a,(topY)
        and $f8
        ld d,a
        ld a,(bottom)
        cp 144
        jr c,.range
        ld a,143
.range: sub d
        srl a
        srl a
        srl a
        inc a
        ld b,a
        ld (ix+0),l
        ld (ix+1),h
        ld (ix+2),c
        ld (ix+3),b
        ld a,(goal)
        or a
        ld a,69
        jr z,paint
        ld a,66
paint:  ld de,32
.row:   push hl
        push bc
        ld b,c
.fill:  ld (hl),a
        inc hl
        djnz .fill
        pop bc
        pop hl
        add hl,de
        djnz .row
        ret

drawShip:
        ld a,(tilt)
        add a,a
        add a,4
        ld l,a
        ld h,high poseTable
        ld a,(hl)
        inc l
        ld h,(hl)
        ld l,a
        ld b,(hl)
        inc hl
        ld a,(shipX)
        sub 128
        ld c,a
.loop:  ld a,(hl)
        add a,c
        ld e,a
        inc hl
        ld d,(hl)
        inc hl
        ld a,(hl)
        add a,c
        inc hl
        push bc
        push hl
        ld h,(hl)
        ld l,a
        call Fastline.draw
        pop hl
        pop bc
        inc hl
        djnz .loop
        ret

indicators:
        ; Three hull LEDs, current lap strip and a five-lane look-ahead.
        ld a,(base)
        add a,3
        ld h,a
        ld l,33
        ld a,(hull)
        ld c,a
        ld b,3
.life:  ld a,c
        or a
        jr z,.empty
        dec c
        ld (hl),$7e
        jr .next
.empty: ld (hl),$42
.next:  inc hl
        djnz .life
        ld a,(step)
        and 7
        ld c,a
        ld b,8
        ld l,46
.prog:  ld a,c
        or a
        jr z,.dot
        dec c
        ld (hl),$7e
        jr .iter
.dot:   ld (hl),$18
.iter:  inc hl
        djnz .prog
        ld a,(step)
        inc a
        and 7
        push hl
        ld hl,route
        call lookup
        pop hl
        ld c,a
        ld b,5
        ld l,58
.peek:  ld (hl),$18
        ld a,c
        or a
        jr nz,.more
        ld (hl),$ff
.more:  dec c
        inc hl
        djnz .peek
        ret

asset:  dd 0
        db "ASSETS/COURSE.BIN"
assetEnd:
limits: db 2,2,1,2,3,3,4,4,4,4,4,4,4,4
course:
craft:  db 0
speed:  db 0
goal:   db 0
width:  db 0
ink:    db 0
laps:   db 0
route:  ds 8
headings equ 5
cameras:
        dup headings,n
        db 15,0,8*n-16,128,152,15
        edup
cacheName: db "POSES",0
form:   db "VGUI FORM G 0 "
hintRow: db "1",0
layout: db "TITLE 1 0 0 32  HULL      VECTOR RUN  /  GATES         NEXT",10
        db "LABEL 2 1 0 32 O/P STEER     PASS CYAN GATES     SPACE EXIT",10
        db "LABEL 3 2 0 32 O/P STEER     DODGE RED X         SPACE EXIT",10
        db "TITLE 4 3 0 32 COURSE CLEAR      M REPLAY       SPACE EXIT",10
        db "TITLE 5 4 0 32 HULL LOST         M REPLAY       SPACE EXIT"
endLayout:
resultCmd: db "VGUI ROWS "
resultRow: db "3 1",0
colours: db 69,68,70,71
gap:    db 13,20,26
front:  db 0
base:   db 0
flash:  db 0
tint:   db 0
pace:   db 0
radius: db 0
shipX:  db 0
tilt:   db 0
phase:  db 0
total:  db 0
step:   db 0
lane:   db 0
hull:   db 0
west:   db 0
east:   db 0
topY:   db 0
bottom: db 0
sleepPos: db 0
lastMain: ds 4
lastAlt: ds 4
perspective:
        dup 128,n
        db 36+116*n*n/16129
        edup
halfWidth:
        dup 128,n
        db 6+7*n/127
        edup
        dup 128,n
        db 6+14*n/127
        edup
        dup 128,n
        db 6+20*n/127
        edup
; 16 lines of skyline, copied once into each ULA.
sky:
        db $00,$00,$00,$00,$00,$00,$04,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00
        db $00,$00,$00,$00,$00,$00,$00,$00,$18,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$10
        db $04,$00,$00,$00,$00,$10,$00,$00,$30,$00,$00,$00,$00,$04,$00,$00,$00,$00,$00,$00,$80,$00,$00,$00,$00,$00,$10,$00,$00,$00,$00,$00
        db $00,$00,$00,$00,$00,$10,$00,$00,$60,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$10,$00,$00,$00,$00,$00,$00
        db $00,$10,$00,$00,$00,$7e,$10,$00,$60,$00,$00,$00,$00,$00,$00,$00,$00,$00,$04,$00,$00,$00,$00,$00,$00,$10,$00,$00,$80,$00,$10,$00
        db $00,$10,$00,$00,$00,$fe,$10,$00,$63,$00,$00,$02,$00,$00,$00,$00,$00,$00,$00,$00,$00,$10,$00,$00,$00,$7e,$00,$00,$00,$10,$10,$00
        db $00,$7e,$00,$00,$00,$b6,$7e,$00,$3e,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$10,$00,$00,$00,$b6,$00,$00,$00,$10,$7e,$00
        db $00,$fe,$00,$10,$00,$fe,$fe,$00,$1c,$00,$00,$00,$08,$00,$00,$00,$00,$00,$00,$00,$00,$7e,$00,$00,$00,$fe,$00,$00,$00,$7e,$fe,$00
        db $00,$fe,$00,$00,$7e,$fe,$fe,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$fe,$7e,$00,$7e,$fe,$00,$00,$00,$fe,$fe,$00
        db $7e,$b6,$00,$00,$b6,$b6,$b6,$00,$00,$00,$7e,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$b6,$b6,$00,$b6,$b6,$00,$00,$00,$b6,$b6,$00
        db $fe,$fe,$00,$00,$fe,$fe,$fe,$00,$00,$00,$fe,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$fe,$fe,$00,$fe,$fe,$00,$00,$7e,$fe,$fe,$00
        db $fe,$fe,$7e,$00,$fe,$fe,$fe,$00,$00,$00,$fe,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$fe,$fe,$7e,$fe,$fe,$00,$7e,$fe,$fe,$fe,$7e
        db $b6,$b6,$b6,$7e,$b6,$b6,$b6,$7e,$00,$7e,$b6,$7e,$00,$00,$00,$00,$00,$00,$7e,$00,$7e,$b6,$b6,$b6,$b6,$b6,$7e,$b6,$b6,$b6,$b6,$b6
        db $fe,$fe,$fe,$fe,$fe,$fe,$fe,$fe,$00,$fe,$fe,$fe,$7e,$00,$00,$00,$00,$00,$fe,$7e,$fe,$fe,$fe,$fe,$fe,$fe,$fe,$fe,$fe,$fe,$fe,$fe
        db $fe,$fe,$fe,$fe,$fe,$fe,$fe,$fe,$7e,$fe,$fe,$fe,$fe,$7e,$00,$00,$00,$7e,$fe,$fe,$fe,$fe,$fe,$fe,$fe,$fe,$fe,$fe,$fe,$fe,$fe,$fe
        db $ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff
        include "vbus.inc"
        include "vgpu.inc"
        include "vmem.inc"
        include "fastline.inc"
finish:
        assert finish < $a000
poseTable equ $a000
poses   equ poseTable+2*headings
mast    equ $a200
hint    equ $a300
        assert low poseTable == 0
        assert poses+headings*(1+4*24) <= mast
        ent
