; OS V BUS / VAPP 1. Include after your program, instead of vapp.inc.
        include "vapp.inc"
; HL = pointer to ASCII command with a final zero. No binary body.
VB_QUERY:
        ld bc,0
; HL = pointer to COMMAND,0,bytes. BC = byte count AFTER the zero.
; Source must not overlap V_DATA. Gate clobbers registers. CF means error.
VB_SEND:
        push hl
        ld de,81
.count: ld a,(hl)
        inc hl
        dec e
        or a
        jr z,.found
        ld a,e
        or a
        jr nz,.count
        pop hl
        jr VB_INVALID
.found: ld a,81
        sub e
        pop hl
        add a,c
        ld c,a
        ld a,b
        adc a,0
        jr c,VB_INVALID
        ld b,a
        cp 16
        jr c,.copy
        jr nz,VB_INVALID
        ld a,c
        or a
        jr nz,VB_INVALID
.copy:  ld de,V_DATA
        push bc
        ldir
        pop bc
; Raw zero-copy entry. Build V_DATA first, BC = total length including zero.
VB_CALL:
        ld a,8
        jp V_GATE
VB_INVALID:
        ld a,2
        scf
        ret
