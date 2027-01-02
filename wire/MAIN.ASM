; V-Wire / OS V. Varna and Abraham. ZX Spectrum 128K, bank 0 on entry.
; Relocate out of the way of bank 7. No API in the render loop.
        org $c000
        di
        ld hl,image
        ld de,$8000
copySize: ld bc,imageEnd-$8000
        ldir
        jp boot
image:
        disp $8000
tape:   db 0
cadence: db 1
speed:  db 1
ink:    db 68
angle:  db 0
screen: db $80
ticks:  db 0
late:   db 0
frames: dw 0
hold:   db 0
keys:   db 0
boot:   ld (restore+1),sp
        ld sp,$bb00
        ld a,$17
        call page
        xor a
        out ($fe),a
        ld hl,$4000
        call blank
        ld hl,$c000
        call blank
        ld hl,$bb00
        ld de,$bb01
        ld bc,256
        ld (hl),$bc
        ldir
        ld a,$c3
        ld ($bcbc),a
        ld hl,interrupt
        ld ($bcbd),hl
        ld a,$bb
        ld i,a
        im 2
        ei
        halt
loop:   xor a
        ld (ticks),a
        call render
        ld hl,frames
        inc (hl)
        jr nz,.input
        inc hl
        inc (hl)
.input: ld a,$7f
        in a,($fe)
        bit 0,a
        jp z,leave
        call zoomKeys
        ld a,$df
        in a,($fe)
        cpl
        and 7                  ; P pause, O reverse, I single-step
        ld b,a
        ld a,(keys)
        xor b
        and b
        ld c,a
        ld a,b
        ld (keys),a
        bit 1,c
        jr z,.pause
        ld a,(speed)
        neg
        ld (speed),a
.pause: ld a,(hold)
        ld b,a
        ld a,c
        and 1
        xor b
        ld (hold),a
        jr z,.step
        bit 2,c
        jr z,.sync
.step:  ld a,(speed)
        ld hl,angle
        add a,(hl)
        ld (hl),a
        ld a,(autoZoom)
        or a
        jr z,.sync
        ld a,(cadence)
        ld hl,zoomPhase
        add a,(hl)
        ld (hl),a
.sync:  ld a,(cadence)
        ld b,a
        ld a,(ticks)
        cp b
        jr c,.wait
        ld hl,late             ; missed deadline -> always wait for a fresh blank
        inc (hl)
.wait:  halt
        ld a,(ticks)
        cp b
        jr c,.wait
        ld a,(screen)
        xor $80
        ld (screen),a
        rlca
        rlca
        rlca
        rlca
        and 8
        xor $1f
        call page
        jp loop
interrupt:
        push af
        ld a,(ticks)
        inc a
        ld (ticks),a
        pop af
        ei
        reti
page:   ld bc,$7ffd
        out (c),a
        ret
blank:  ld d,h
        ld e,1
        ld bc,6143
        ld (hl),0
        ldir
        ex de,hl
        ld a,(ink)
        ld (hl),a
        ld d,h
        ld e,1
        ld bc,767
        ldir
        ret
leave:  di
        im 1
        ld a,$3f
        ld i,a
        ld a,$10
        call page
        ld a,(tape)
        or a
        jr z,restore
        ld iy,$5c3a
        ld a,7
        ld (ink),a
        ld hl,$4000
        call blank
        ld sp,(restore+1)
        ei
        ret
restore: ld sp,0
        ret

; Clear a square in character rows. Host sets right edge/extent, PUSH count
; and number of rows for the bounding sphere. No addresses past the screen.
render: ld a,(screen)
        call wireBank
        di
        ld (stack+1),sp
        ld hl,(topRight)
        xor h
        ld h,a
        ld de,0
        ld a,(rows)
        ld c,a
        ld b,8
eraseBlock:
        ; Eight scanlines of PUSHes, specialised by V-Bus for this mesh.
        ; V-Bus packs the eight rows and branches over the remaining space.
        dup 8
        ld sp,hl
        dup 9
        push de
        edup
        inc h
        edup
eraseAdvance:
        ld a,l
        add a,32
        ld l,a
        jr c,.stripe
        ld a,h
        sub b
        ld h,a
.stripe: dec c
        jr nz,eraseBlock
stack:  ld sp,0
        ei
afterErase:
        ld a,(angle)
        ld l,a
        ld h,0
        add hl,hl
        ld d,h
        ld e,l
        add hl,hl
        add hl,de
        ld de,matrix
        add hl,de
        ld de,axis
        ld bc,6
        ldir
        call scaleAxis
        call transform
afterProject: jp raster

; Reference path for hand-written clients.
reference: ld ix,vertices
        ld iy,xy
        ld a,(points)
        ld (remaining),a
        ld h,high sqLo

; For each point, two dot products from three real coordinates.
; floor((a+b)^2/4)-floor((a-b)^2/4) is exact even when both arguments are odd.
; H moves between the low/high pages. DE is the running Q6 total.
        macro product dim,k
        ld a,(axis+k)
        ld b,a
        ld c,(ix+dim)
        add a,c
        ld l,a
        ld a,(hl)
        add a,e
        ld e,a
        inc h
        ld a,(hl)
        adc a,d
        ld d,a
        ld a,b
        sub c
        ld l,a
        dec h
        ld a,e
        sub (hl)
        ld e,a
        inc h
        ld a,d
        sbc a,(hl)
        ld d,a
        dec h
        endm
        macro project offset,center
        ld de,center*64+32
        product 0,offset
        product 1,offset+1
        product 2,offset+2
        sla e
        rl d
        sla e
        rl d
        ld (iy+offset/3),d
        endm
vertex: project 0,128
        project 3,96
        ld bc,3
        add ix,bc
        dec bc
        add iy,bc
        ld a,(remaining)
        dec a
        ld (remaining),a
        jp nz,vertex
        ret
refEdges:
        ld ix,edges
        ld a,(lines)
        ld iyl,a
edge:   ld h,high xy
        ld l,(ix+0)
        ld e,(hl)
        inc l
        ld d,(hl)
        ld l,(ix+1)
        ld a,(hl)
        inc l
        ld h,(hl)
        ld l,a
        call draw
        inc ix
        inc ix
        dec iyl
        jr nz,edge
        ret
remaining: db 0
axis:   ds 6,0
; Z toggles the cosine zoom independently of the direction of rotation.
; Holding A/S takes manual control, clamped to 0..128. H switches faces.
options:
zoomPhase: db 128
autoZoom: db 0
hidden: db 0
maskPtr: dw 0
toggles: db 0
scale: db 64
zoomKeys:
        ld a,$fe
        in a,($fe)
        cpl
        and 2
        ld b,a
        ld a,$bf
        in a,($fe)
        cpl
        and 16
        or b
        ld b,a
        ld a,(toggles)
        xor b
        and b
        ld c,a
        ld a,b
        ld (toggles),a
        bit 4,c
        jr z,.z
        ld hl,(maskPtr)
        ld a,h
        or l
        jr z,.z
        ld a,(hidden)
        xor 1
        ld (hidden),a
.z:     bit 1,c
        jr z,.manual
        ld a,(autoZoom)
        xor 1
        ld (autoZoom),a
.manual:
        ld a,$fd
        in a,($fe)
        cpl
        and 3
        ret z
        cp 3
        ret z
        ld b,a
        xor a
        ld (autoZoom),a
        ld a,(cadence)
        add a,a
        ld c,a
        ld a,(zoomPhase)
        cp 129
        jr c,.folded
        neg
.folded:
        bit 0,b
        jr z,.grow
        sub c
        jr nc,.store
        xor a
        jr .store
.grow:  add a,c
        cp 129
        jr c,.store
        ld a,128
.store: ld (zoomPhase),a
        ret

; Six Q6 coefficients rather than two multiplies per vertex.
; Square difference gives the signed product, rounded by +32 before /64.
scaleAxis:
        ld a,(zoomPhase)
        cp 129
        jr c,.fold
        neg
.fold:  ld hl,easing
        ld e,a
        ld d,0
        add hl,de
        ld a,(hl)
        ld (scale),a
        cp 64
        ret z
        ld c,a
        ld de,axis
        ld b,6
.mul:   ld h,high sqLo
        ld a,(de)
        add a,c
        ld l,a
        ld a,(hl)
        inc h
        ld h,(hl)
        ld l,a
        push bc
        ld b,h
        ld a,(de)
        sub c
        ld c,l
        ld h,high sqLo
        ld l,a
        ld a,(hl)
        inc h
        ld h,(hl)
        ld l,a
        ld a,c
        sub l
        ld l,a
        ld a,b
        sbc a,h
        ld h,a
        ld bc,32
        add hl,bc
        pop bc
        add hl,hl
        add hl,hl
        ld a,h
        ld (de),a
        inc de
        djnz .mul
        ret

; IX addresses the per-angle visibility mask. A zero radius is blank.
selectMask:
        ld a,(scale)
        or a
        ret z
        ld ix,allEdges
        ld a,(hidden)
        or a
        jr z,.ready
        ld a,(angle)
        ld l,a
        ld h,0
        add hl,hl
        ld de,(maskPtr)
        add hl,de
        ld e,(hl)
        inc hl
        ld d,(hl)
        push de
        pop ix
.ready: ld a,1
        or a
        ret
allEdges: ds 12,$ff

; Each partial segment stores two indices and a pair of fractions, 0..64.
; Interpolate on the projected edge so that its ends follow manual zoom.
parts:  ld a,(hidden)
        or a
        ret z
        add ix,bc
        ld a,(ix+0)
        or a
        ret z
.more:  push af
        ld b,(ix+3)
        call endpoint
        push hl
        ld b,(ix+4)
        call endpoint
        pop de
        call draw
        ld bc,4
        add ix,bc
        pop af
        dec a
        jr nz,.more
        ret
endpoint:
        ld l,(ix+1)
        ld h,high xy
        ld e,(hl)
        inc l
        ld d,(hl)
        ld l,(ix+2)
        ld a,(hl)
        inc l
        ld h,(hl)
        ld l,a
        ld a,b
        cp 64
        ret z
        or a
        jr nz,.mix
        ex de,hl
        ret
.mix:   ld a,l
        push hl
        call mixCoord
        pop hl
        push af
        ld e,d
        ld a,h
        call mixCoord
        ld h,a
        pop af
        ld l,a
        ret
; A=end, E=start, B=amount. Signed delta fits a byte in this viewport.
mixCoord:
        sub e
        ld l,a
        add a,a
        sbc a,a
        ld h,a
        ld a,b
        add a,a
        add a,a
        push de
        ld d,h
        ld e,l
        ld hl,0
        dup 6
        add hl,hl
        add a,a
        jr nc,$+3
        add hl,de
        edup
        ld de,32
        add hl,de
        pop de
        add hl,hl
        add hl,hl
        ld a,h
        add a,e
        ret
easing: ds 129,0
optionsEnd:
        align 256,0
        include "wire.inc"
sqLo:   include "squares.inc"
        assert low sqLo=0
xy:     ds 128,0
        assert low xy=0
; WIRE data ABI. All fields below are filled by the mesh compiler.
topRight: dw $4079
rows:   db 18
widthJump: db 0
points: db 0
lines:  db 0
vertices: ds 64*3,0
edges:  ds 96*2,0
matrix: ds 256*6,0
; Geometry compiler inserts straight-line code here. Stock template uses
; the data-driven reference above. Never change the live stack in projection.
raster: jp refEdges
transform: jp reference
imageEnd:
        assert imageEnd<=$b800
        ent
