; WAVE / OS V DATA/1. Standard 128K, VAPP foreground gate, bank 0.
        org $c000
start:  di
        im 1
        call V_PRESENT
        ret nz
        xor a
        out ($fe),a
        ld hl,$4000
        ld de,$4001
        ld bc,6143
        ld (hl),a
        ldir
        ld hl,$5800
        ld de,$5801
        ld bc,767
        ld (hl),68
        ldir
        ld hl,request
        ld bc,1                 ; one byte AFTER the command terminator
        ld de,shape
        call VD_START
        jr c,failed
        ld hl,first
        ld a,200
        call VD_WAIT
        jr c,abort
        or a
        jr nz,abort             ; 2048 points require exactly two pages
        call draw_page
        jr c,abort
        ld hl,second
        call VD_READ
        jr c,abort
        or a
        jr z,abort
        ld de,(VD_TOTAL)
        ld a,d
        cp 8
        jr nz,abort
        ld a,e
        or a
        jr nz,abort
        call draw_page
        jr c,abort
        ld hl,release
        call VD_CANCEL
        jr wait_key
abort:  push af
        ld hl,release
        call VD_CANCEL
        pop af
        cp 7
        ret z
failed: ld a,2                  ; red border, leave via Space
        out ($fe),a
wait_key:
        call space
        jr nz,wait_key
        xor a
        out ($fe),a
        ret
space:  ld a,$7f
        in a,($fe)
        and 1
        ret

; HL and BC cover only the validated records for the current page.
draw_page:
point:  ld e,(hl)               ; x
        inc hl
        ld a,(hl)               ; y
        inc hl
        cp 192
        jr nc,bad
        push hl
        push bc
        ld b,a
        and $c0
        rrca
        rrca
        rrca
        or $40
        ld h,a
        ld a,b
        and 7
        or h
        ld h,a
        ld a,b
        and $38
        add a,a
        add a,a
        ld l,a
        ld a,e
        and $f8
        rrca
        rrca
        rrca
        or l
        ld l,a
        ld a,e
        and 7
        ld b,a
        ld a,$80
        jr z,plot
shift:  rrca
        djnz shift
plot:   or (hl)
        ld (hl),a
        pop bc
        pop hl
        dec bc
        ld a,b
        or c
        jr nz,point
        ret
bad:    scf
        ret
request:db "SVC.WAVE START PATH",0,75
first:  db "SVC.WAVE POLL",0
second: db "SVC.WAVE PAGE 1",0
release:db "SVC.WAVE CANCEL",0
shape:  db "XY01"
        dw 2,2048
        include "vdata.inc"
        assert $<=$ffff
