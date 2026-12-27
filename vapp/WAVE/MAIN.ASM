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
        call VB_SEND
        jp c,failed
        ld a,200                ; bounded retries, no interrupts at the gate
        ld (tries),a
poll:   ld hl,first
        call VB_QUERY
        jr nc,received
        cp 6
        jp nz,failed
        ld bc,9000
delay:  dec bc
        ld a,b
        or c
        jr nz,delay
        call space
        ret z
        ld hl,tries
        dec (hl)
        jr nz,poll
        jp failed

received:
        ld de,4096
        ld ix,header0
        call draw_page
        jr c,failed
        ld hl,second
        call VB_QUERY
        jr c,failed
        ld de,32
        ld ix,header1
        call draw_page
        jr c,failed
        ld hl,release
        call VB_QUERY
        jr wait_key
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

; Exact lengths and headers for this fixed-size dataset. V_DATA is
; overwritten on every gate call, so consume each page immediately.
draw_page:
        ld h,b
        ld l,c
        or a
        sbc hl,de
        jr nz,bad
        ld hl,V_DATA
        ld b,16
check:  ld a,(ix+0)
        cp (hl)
        jr nz,bad
        inc hl
        inc ix
        djnz check
        ld bc,(V_DATA+14)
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
tries:  db 0
request:db "SVC.WAVE START PATH",0,75
first:  db "SVC.WAVE POLL",0
second: db "SVC.WAVE PAGE 1",0
release:db "SVC.WAVE CANCEL",0
header0:db "VD1",0,"XY01"
        dw 2,2048,0,2040
header1:db "VD1",1,"XY01"
        dw 2,2048,2040,8
        include "vbus.inc"
        assert $<=$ffff
