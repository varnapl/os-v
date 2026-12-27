; Assemble in the SDK root: sjasmplus --raw=ORBIT.BIN ORBIT/MAIN.ASM
        org $c000
        di
        im 1
        call V_PRESENT
        ret nz
        ld hl,$5800
        ld de,$5801
        ld bc,767
        ld (hl),0
        ldir
        ld hl,$4000
        ld de,$4001
        ld bc,6143
        ld (hl),0
        ldir
        ld hl,$5900
        ld de,$5901
        ld bc,255
        ld (hl),68
        ldir
        call released
next:   ld hl,request
        call VB_QUERY
        ret c
        ld a,b
        cp 8
        ret nz
        ld a,c
        or a
        ret nz
        ld de,$4800
        ldir
wait:   ld a,$7f
        in a,($fe)
        bit 0,a
        ret z
        ld a,$bf
        in a,($fe)
        bit 0,a
        jr nz,wait
        call released
        ld hl,phase
        inc (hl)
        ld a,(hl)
        cp '4'
        jr nz,next
        ld (hl),'0'
        jr next
released:
        ld a,$3f
        in a,($fe)
        bit 0,a
        jr z,released
        ret
request: db "GPU ORBIT "
phase:  db "00",0
        include "vbus.inc"
