; OS V DATA/1 for sjasmplus. Include after code in a foreground VAPP.
; One active request. Keep the command and descriptor outside V_DATA.
        include "vbus.inc"

; HL -> START string + zero + input. BC = input bytes.
; DE -> four schema characters, dw row_size, max_rows.
; Both words are positive. Choose max_rows * row_size <= 2 MiB.
VD_START:
        ld (VD_SPEC),de
        xor a
        ld (VD_LAST),a
        ld (VD_CMD),hl
        ld hl,0
        ld (VD_NEXT),hl
        ld (VD_TOTAL),hl
        ld hl,(VD_CMD)
        call VB_SEND
        ret c
        ld a,b
        or c
        ret z
VD_BAD: ld a,2
        scf
        ret

; HL -> POLL command. A = maximum number of attempts (1..255).
; CF on failure. A = 6 on timeout or 7 on local Space cancellation.
; The caller should still send CANCEL after a successful START.
VD_WAIT:
        or a
        jr z,VD_BAD
        ld (VD_TRIES),a
        ld (VD_CMD),hl
.poll:  ld hl,(VD_CMD)
        call VD_READ
        ret nc
        cp 6
        jr nz,.error
        ld hl,VD_TRIES
        dec (hl)
        jr z,.error
        ld bc,9000
.pause: dec bc
        ld a,b
        or c
        jr nz,.pause
        ld a,$7f
        in a,($fe)
        and 1
        jr nz,.poll
        ld a,7
.error: scf
        ret

; HL -> POLL or PAGE n. Read pages in order. Never retry START on busy.
; Success returns HL at the first row, BC = rows here, A = 1 on final page.
; Consume the rows before calling the gate again.
VD_READ:
        ld a,(VD_LAST)
        or a
        jr nz,VD_BAD
        call VB_QUERY
        ret c
VD_VALIDATE:
        ld h,b
        ld l,c
        ld de,16
        or a
        sbc hl,de
        jr c,VD_BAD
        ld (VD_BYTES),hl
        ld de,4080
        ex de,hl
        sbc hl,de
        jr c,VD_BAD
        ld (VD_ROOM),hl
        ld hl,(V_DATA)
        ld de,$4456
        or a
        sbc hl,de
        jr nz,VD_BAD
        ld a,(V_DATA+2)
        cp '1'
        jp nz,VD_BAD
        ld de,(VD_SPEC)
        ld hl,V_DATA+4
        ld b,6
.match: ld a,(de)
        cp (hl)
        jp nz,VD_BAD
        inc hl
        inc de
        djnz .match
        ld a,(de)
        ld l,a
        inc de
        ld a,(de)
        ld h,a
        ld de,(V_DATA+10)
        or a
        sbc hl,de
        jp c,VD_BAD
        ld hl,(VD_NEXT)
        ld bc,(V_DATA+12)
        or a
        sbc hl,bc
        jp nz,VD_BAD
        ld a,b
        or c
        jr z,.first
        ld hl,(VD_TOTAL)
        sbc hl,de
        jp nz,VD_BAD
.first: ld hl,(V_DATA+14)
        ld a,h
        or l
        jr nz,.present
        ld a,d
        or e
        jp nz,VD_BAD
.present:
        add hl,bc
        jp c,VD_BAD
        sbc hl,de
        ld a,(V_DATA+3)
        jr z,.final
        jp nc,VD_BAD
        or a
        jp nz,VD_BAD
        ; A non-final page must be too full for one more complete row.
        ld hl,(VD_ROOM)
        ld bc,(V_DATA+8)
        sbc hl,bc
        jp nc,VD_BAD
        jr .length
.final: cp 1
        jp nz,VD_BAD
.length:
        ld hl,4080
        ld bc,(V_DATA+8)
        or a
        sbc hl,bc
        jp c,VD_BAD
        ld a,b
        or c
        jp z,VD_BAD
        ; Check row_count * width in at most 16 steps, even on bad input.
        ld de,(V_DATA+14)
        ld hl,0
        ld a,16
.mul:   add hl,hl
        jp c,VD_BAD
        sla e
        rl d
        jr nc,.skip
        add hl,bc
        jp c,VD_BAD
.skip:  dec a
        jr nz,.mul
        ld de,(VD_BYTES)
        or a
        sbc hl,de
        jp nz,VD_BAD
        ld hl,(V_DATA+10)
        ld (VD_TOTAL),hl
        ld hl,(VD_NEXT)
        ld bc,(V_DATA+14)
        add hl,bc
        ld (VD_NEXT),hl
        ld hl,V_DATA+16
        ld a,(V_DATA+3)
        ld (VD_LAST),a
        or a
        ret

; HL -> CANCEL command. Status follows VB_QUERY.
VD_CANCEL equ VB_QUERY
VD_NEXT:  dw 0
VD_TOTAL: dw 0
VD_LAST:  db 0
VD_TRIES: db 0
VD_CMD:   dw 0
VD_SPEC:  dw 0
VD_BYTES: dw 0
VD_ROOM:  dw 0
