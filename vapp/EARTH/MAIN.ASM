; EARTH 1.0 / VAPP for OS V 128K, V-Bus SVC.EARTH. Foreground only.
; EV1 pages. Static layers via V-Wire. Local reticle follows a projected path.
        org $c000
start:  di
        im 1
        ld hl,image
        ld de,$8000
        ld bc,finish-$8000
        ldir
        jp boot
image:
        disp $8000
front:  db 0
topic:  db 0
idx:    db 0
total:  db 0
tick:   db 0
step:   db 0
motion: db 0
held:   db 0
request:db "SVC.EARTH RUN VIEW.BIN",0
mode:   db 0
reads:  include "read.inc"

boot:   ld (restore+1),sp
        ld sp,$bdf0
        call V_PRESENT
        jp nz,restore
        xor a
        out ($fe),a
        call clear
        ld hl,$be00
        ld de,$be01
        ld (hl),$bf
        ld bc,256
        ldir
        ld a,$c9
        ld ($bfbf),a
        xor a
select: ld (topic),a
refresh:xor a
        ld (idx),a
        ld (total),a
        call loading
        ld a,(topic)
        ld (mode),a
        ld hl,request
        ld bc,1
        call VB_SEND
        jp received

; Pages live in the host session. Browsing never refetches an API.
browse: ld (idx),a
        call loading
        ld a,(idx)
        add a,a
        ld e,a
        ld d,0
        ld hl,reads
        add hl,de
        ld a,(hl)
        inc hl
        ld h,(hl)
        ld l,a
        call VB_QUERY
received:
        jp c,err
        call validate
        jp c,bad
        ld a,(V_DATA+5)
        ld (total),a
        call map7
        ld a,(front)
        xor $80
        ld (front),a
        call wireBank
        call render
        call map7
        xor a
        ld (tick),a
        ld (step),a
        ld (motion),a
        ld a,$be
        ld i,a
        im 2
        call marker
sync:   ei
vsync:  halt
        di
        call marker            ; undo last XOR
        call keyboard
        or a
        jp nz,key
        ld hl,tick
        inc (hl)
        ld hl,motion
        inc (hl)
        ld a,(hl)
        cp 4
        jr c,paint
        xor a
        ld (hl),a
        ld hl,step
        inc (hl)
        ld a,(V_DATA+6)
        cp (hl)
        jr nz,paint
        ld (hl),0
paint:  call marker
        jr sync
key:    cp 8
        jp z,quit
        cp 7
        jp z,refresh
        cp 5
        jr nc,nav
        dec a
        jp select
nav:    ld b,a
        ld a,(total)
        or a
        jp z,errwait
        ld c,a
        ld a,b
        cp 5
        ld a,(idx)
        jr nz,.next
        or a
        jr nz,.prev
        ld a,c
.prev:  dec a
        jp browse
.next:  inc a
        cp c
        jp c,browse
        xor a
        jp browse

; A=1..4 layer, 5/6 O/P, 7 refresh, 8 close. Ignore held keys.
keyboard:
        ld a,$7f
        in a,($fe)
        rra
        ld a,8
        jr nc,.debounce
        ld a,$f7
        in a,($fe)
        ld b,a
        ld a,1
        bit 0,b
        jr z,.debounce
        inc a
        bit 1,b
        jr z,.debounce
        inc a
        bit 2,b
        jr z,.debounce
        inc a
        bit 3,b
        jr z,.debounce
        ld a,$df
        in a,($fe)
        ld b,a
        ld a,5
        bit 1,b
        jr z,.debounce
        inc a
        bit 0,b
        jr z,.debounce
        ld a,$fb
        in a,($fe)
        bit 3,a
        ld a,7
        jr z,.debounce
        xor a
.debounce:
        ld hl,held
        cp (hl)
        jr nz,.change
        xor a
        ret
.change:ld (hl),a
        ret

bad:    ld a,2
err:    cp 4
        ld hl,ui+480
        jr nz,.msg
        ld hl,ui+640
.msg:   xor a
        ld (total),a
        ld a,23
        call banner
        ld hl,ui
        ld a,22
        call row
        ld hl,ui+160
        ld a,23
        call row
errwait:call keyboard
        or a
        jp z,errwait
        jp key

; Leave the old scene visible while waiting. Bank 0 and ROM 1 for API calls.
loading:
        im 1
        ld a,$3f
        ld i,a
        ld hl,ui+320
        ld a,96
        call banner
        ld a,(front)
        rrca
        rrca
        rrca
        rrca
        or $10
        jp page
banner: push hl
        ld e,a
        call map7
        ld a,(front)
        add a,$58
        ld h,a
        ld l,0
        ld b,32
.attr:  ld (hl),e
        inc l
        djnz .attr
        pop hl
        xor a
        jp row
quit:   di
        im 1
        ld a,$3f
        ld i,a
        ld a,$10
        call page
restore:ld sp,0
        ret
map7:   ld a,(front)
        rrca
        rrca
        rrca
        rrca
        or $17
page:   ld bc,$7ffd
        out (c),a
        ret

; Refuse malformed API data before setting SP or drawing to VRAM.
validate:
        ld a,b
        cp 16
        jp nz,.bad
        ld a,c
        or a
        jp nz,.bad
        ld hl,(V_DATA)
        ld de,$5645
        sbc hl,de
        jp nz,.bad
        ld a,(V_DATA+2)
        cp '1'
        jp nz,.bad
        ld hl,V_DATA+3
        ld a,(topic)
        cp (hl)
        jp nz,.bad
        inc hl
        ld a,(idx)
        cp (hl)
        jp nz,.bad
        inc hl
        cp (hl)
        jp nc,.bad
        ld a,(hl)
        cp 13
        jp nc,.bad
        ld a,(V_DATA+6)
        dec a
        cp 144
        jr nc,.bad
        inc a
        ld b,a
        ld hl,V_DATA+1416
.path:  ld a,(hl)
        sub 14
        cp 132
        jr nc,.bad
        inc hl
        ld a,(hl)
        sub 23
        cp 130
        jr nc,.bad
        inc hl
        djnz .path
        ld hl,(V_DATA+8)
        ld a,h
        or l
        jr z,.bad
        ld a,h
        cp 3
        jr nc,.bad
        add hl,hl
        ld de,(V_DATA+10)
        add hl,de
        jr c,.bad
        ld b,h
        ld c,l
        ld de,1197
        or a
        sbc hl,de
        jr nc,.bad
        ld hl,V_DATA+1704
.xy:    ld a,(hl)
        cp 160
        jr nc,.bad
        inc hl
        ld a,(hl)
        sub 8
        cp 160
        jr nc,.bad
        inc hl
        dec bc
        ld a,c
        or b
        jr nz,.xy
        ret
.bad:   scf
        ret

clear:  ld a,(front)
        add a,$58
        ld h,a
        ld l,0
        ld (.back+1),sp
        ld sp,hl
        ld b,192
        ld de,0
.clear: dup 16
        push de
        edup
        djnz .clear
.back:  ld sp,0
        ex de,hl
        ld hl,attrs
        ld bc,768
        ldir
        ret

render: call clear
        ld hl,V_DATA+16
        xor a
        call row
        ld a,21
        call row
        ld a,2
.next:  push af
        call address
        ld a,e
        add a,20
        ld e,a
        pop af
        push af
        cp 4
        jr z,.large1
        cp 5
        jr z,.large2
        ld a,5
        jr .glyph
.large1:dec d
        ld a,8
        jr .glyph
.large2:dec d
        ld a,2
.glyph: ld b,12
        call strip
        pop af
        inc a
        cp 20
        jr nz,.next
        ld hl,ui
        ld a,22
        call row
        ld a,23
        call row
        ld hl,(V_DATA+8)
        ld b,h
        ld c,l
        ld hl,V_DATA+1704
.lines: ld e,(hl)
        inc hl
        ld d,(hl)
        inc hl
        ld a,(hl)
        inc hl
        push bc
        push hl
        ld h,(hl)
        ld l,a
        call draw
        pop hl
        pop bc
        inc hl
        dec bc
        ld a,b
        or c
        jr nz,.lines
        ld bc,(V_DATA+10)
.nextdot:
        ld a,b
        or c
        ret z
        ld e,(hl)
        inc hl
        ld d,(hl)
        inc hl
        push hl
        call pixel
        ld a,(de)
        or (hl)
        ld (de),a
        pop hl
        dec bc
        jr .nextdot

; A=row, HL strip. 4x5 glyphs, scanlines 1..5 in a Spectrum cell.
address:push af
        and 7
        rrca
        rrca
        rrca
        ld e,a
        pop af
        and 24
        add a,$41
        ld d,a
        ld a,(front)
        or d
        ld d,a
        ret
row:    call address
        ld b,32
        ld a,5
strip:  push af
        push bc
        push de
        ld c,b
        ld b,0
        ldir
        pop de
        pop bc
        pop af
        inc d
        dec a
        jr nz,strip
        ret

; 50 Hz local overlay. Bounded offsets around the selected sample, no I/O.
marker: ld a,(step)
        ld l,a
        ld h,0
        add hl,hl
        ld de,V_DATA+1416
        add hl,de
        ld a,(hl)
        ld (xbase+1),a
        inc hl
        ld a,(hl)
        ld (ybase+1),a
        ld a,(tick)
        and 63
        ld h,0
        ld l,a
        add hl,hl
        add hl,hl
        add hl,hl
        add hl,hl
        add hl,hl
        add hl,hl
        ld de,rings
        add hl,de
        ld b,(hl)
        inc hl
ringDot:ld a,(hl)
xbase:  add a,0
        ld e,a
        inc hl
        ld a,(hl)
ybase:  add a,0
        ld d,a
        inc hl
        push hl
        call pixel
        ld a,(de)
        xor (hl)
        ld (de),a
        pop hl
        djnz ringDot
        ret
; DE=y:x -> DE screen address, HL mask byte. Preserve BC.
pixel:  ld l,d
        ld h,high table
        ld a,(hl)
        inc h
        ld d,(hl)
        ld l,e
        inc h
        or (hl)
        ld e,a
        inc h
        ld a,(front)
        or d
        ld d,a
        ret

        include "draw.inc"
        include "vbus.inc"
attrs:  incbin "attrs.bin"
ui:     incbin "ui.bin"
        align 256
table:  incbin "plot.bin"
rings:  incbin "rings.bin"
finish: assert finish < $bd00
        ent
