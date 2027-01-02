; FastLine from speccy/lib/fastline.asm, PermaRender/alien2025 draw_engine.asm.
; SjASMPlus single-segment path. In DE = y0:x0 and HL = y1:x1.
; One shared carry before RRA selects $4000 or $C000 for every octant.
; Install once per back buffer. Caller has already clipped both points.
        MODULE Fastline
        IFDEF FASTLINE_GRID
; Grid-only build for the OS V resident. HL = ULA address at the top
; of a cell, D = height in cells, E = width minus 1. Caller clips first.
; Both axes share the octant renderer's ULA third-crossing path.
grid:
        ; FastLine, specialised for byte-aligned axes. Each horizontal
        ; step covers eight pixels. XOR twice clips all four corner dots.
        call horizontal
.row:   ld b,8
.pixel: ld a,(hl)
        xor $80
        ld (hl),a
        ld a,l
        add a,e
        ld l,a
        ld a,(hl)
        xor 1
        ld (hl),a
        ld a,l
        sub e
        ld l,a
        inc h
        djnz .pixel
        dec d
        jr z,.bottom
        call incrye
        jr .row
.bottom:dec h
horizontal:
        ld b,e
        inc b
        push hl
.byte:  ld a,(hl)
        cpl
        ld (hl),a
        inc hl
        djnz .byte
        pop hl
        ret
        ELSE
set_screen:
        or a
        ld a,$b7                      ; OR A
        jr z,.apply
        ld a,$37                      ; SCF
.apply: ld (scrswe),a
        ret
draw:
                    LD   A,E
                    SUB  L
                    JR   NC,$+5
                    LD   A,L
                    SUB  E
                    EX   DE,HL
                    LD   E,A
                    LD   A,H
                    RRA
                    SCF
                    RRA
scrswe:             OR   A               ; OR A clears carry, SCF sets it for bit 7 of H
                    RRA
                    XOR  H
                    AND  $F8
                    XOR  H
                    EX   AF,AF'
                    LD   A,L
                    RLCA
                    RLCA
                    RLCA
                    LD   C,A
                    XOR  H
                    AND  $C7
                    XOR  H
                    RLCA
                    RLCA
                    LD   L,A
                    LD   A,D
                    SUB  H
                    JP   C,upye
                    LD   D,A
                    SUB  E
                    LD   A,C
                    JP   NC,ydnye

;------------------------------------------------------------------------------
; xdnye  -  X-major, idzie w dół (Y rośnie)
;------------------------------------------------------------------------------
xdnye:              ADD  A,A
                    AND  $70
                    LD   (xdnycyce-1),A
                    EX   AF,AF'
                    LD   H,A
                    CPL
                    AND  7
                    INC  A
                    LD   B,A
                    LD   C,E
                    INC  C
                    LD   A,E
                    RRA
                    JR   $               ; offset patchowany przez LD (xdnycyce-1),A
xdnycyce:           SET  7,(HL)
                    DEC  C
                    RET  Z
                    SUB  D
                    JP   NC,$+11
                    ADD  A,E
                    INC  H
                    DJNZ $+6
                    CALL incrye
                    EX   AF,AF'
                    SET  6,(HL)
                    DEC  C
                    RET  Z
                    SUB  D
                    JP   NC,$+11
                    ADD  A,E
                    INC  H
                    DJNZ $+6
                    CALL incrye
                    EX   AF,AF'
                    SET  5,(HL)
                    DEC  C
                    RET  Z
                    SUB  D
                    JP   NC,$+11
                    ADD  A,E
                    INC  H
                    DJNZ $+6
                    CALL incrye
                    EX   AF,AF'
                    SET  4,(HL)
                    DEC  C
                    RET  Z
                    SUB  D
                    JP   NC,$+11
                    ADD  A,E
                    INC  H
                    DJNZ $+6
                    CALL incrye
                    EX   AF,AF'
                    SET  3,(HL)
                    DEC  C
                    RET  Z
                    SUB  D
                    JP   NC,$+11
                    ADD  A,E
                    INC  H
                    DJNZ $+6
                    CALL incrye
                    EX   AF,AF'
                    SET  2,(HL)
                    DEC  C
                    RET  Z
                    SUB  D
                    JP   NC,$+11
                    ADD  A,E
                    INC  H
                    DJNZ $+6
                    CALL incrye
                    EX   AF,AF'
                    SET  1,(HL)
                    DEC  C
                    RET  Z
                    SUB  D
                    JP   NC,$+11
                    ADD  A,E
                    INC  H
                    DJNZ $+6
                    CALL incrye
                    EX   AF,AF'
                    SET  0,(HL)
                    DEC  C
                    RET  Z
                    SUB  D
                    INC  L
                    JP   NC,xdnycyce
                    ADD  A,E
                    INC  H
                    DJNZ xdnycyce
                    CALL incrye
                    EX   AF,AF'
                    JP   xdnycyce

;------------------------------------------------------------------------------
        ENDIF
; incrye  -  helper: przejście do następnej linii w dół (przy przekroczeniu
; granicy char-row trzeba zaktualizować H i L wg ZX screen layout)
;------------------------------------------------------------------------------
incrye:             EX   AF,AF'
                    LD   B,8
                    LD   A,L
                    ADD  A,32
                    LD   L,A
                    RET  C
                    LD   A,H
                    SUB  B
                    LD   H,A
                    RET

;------------------------------------------------------------------------------
        IFNDEF FASTLINE_GRID
; ydnye  -  Y-major, idzie w dół
;------------------------------------------------------------------------------
ydnye:              ADD  A,A
                    AND  $70
                    LD   (ydnycyce-1),A
                    EX   AF,AF'
                    LD   H,A
                    CPL
                    AND  7
                    INC  A
                    LD   B,A
                    LD   C,D
                    INC  C
                    LD   A,D
                    RRA
                    JR   $
ydnycyce:           SET  7,(HL)
                    DEC  C
                    RET  Z
                    INC  H
                    DJNZ $+6
                    CALL incrye
                    EX   AF,AF'
                    SUB  E
                    JP   NC,$-12
                    ADD  A,D
                    SET  6,(HL)
                    DEC  C
                    RET  Z
                    INC  H
                    DJNZ $+6
                    CALL incrye
                    EX   AF,AF'
                    SUB  E
                    JP   NC,$-12
                    ADD  A,D
                    SET  5,(HL)
                    DEC  C
                    RET  Z
                    INC  H
                    DJNZ $+6
                    CALL incrye
                    EX   AF,AF'
                    SUB  E
                    JP   NC,$-12
                    ADD  A,D
                    SET  4,(HL)
                    DEC  C
                    RET  Z
                    INC  H
                    DJNZ $+6
                    CALL incrye
                    EX   AF,AF'
                    SUB  E
                    JP   NC,$-12
                    ADD  A,D
                    SET  3,(HL)
                    DEC  C
                    RET  Z
                    INC  H
                    DJNZ $+6
                    CALL incrye
                    EX   AF,AF'
                    SUB  E
                    JP   NC,$-12
                    ADD  A,D
                    SET  2,(HL)
                    DEC  C
                    RET  Z
                    INC  H
                    DJNZ $+6
                    CALL incrye
                    EX   AF,AF'
                    SUB  E
                    JP   NC,$-12
                    ADD  A,D
                    SET  1,(HL)
                    DEC  C
                    RET  Z
                    INC  H
                    DJNZ $+6
                    CALL incrye
                    EX   AF,AF'
                    SUB  E
                    JP   NC,$-12
                    ADD  A,D
                    SET  0,(HL)
                    DEC  C
                    RET  Z
                    INC  H
                    DJNZ $+6
                    CALL incrye
                    EX   AF,AF'
                    SUB  E
                    JP   NC,$-12
                    ADD  A,D
                    INC  L
                    JP   ydnycyce

;------------------------------------------------------------------------------
; upye  -  Y maleje (linia w górę). Rozgałęzia się na xupye / yupye.
;------------------------------------------------------------------------------
upye:               NEG
                    LD   D,A
                    SUB  E
                    LD   A,C
                    JP   NC,yupye

;------------------------------------------------------------------------------
; xupye  -  X-major, idzie w górę (Y maleje)
;------------------------------------------------------------------------------
xupye:              ADD  A,A
                    AND  $70
                    LD   (xupycyce-1),A
                    EX   AF,AF'
                    LD   H,A
                    AND  7
                    INC  A
                    LD   B,A
                    LD   C,E
                    INC  C
                    LD   A,E
                    RRA
                    JR   $
xupycyce:           SET  7,(HL)
                    DEC  C
                    RET  Z
                    SUB  D
                    JP   NC,$+11
                    ADD  A,E
                    DEC  H
                    DJNZ $+6
                    CALL decrye
                    EX   AF,AF'
                    SET  6,(HL)
                    DEC  C
                    RET  Z
                    SUB  D
                    JP   NC,$+11
                    ADD  A,E
                    DEC  H
                    DJNZ $+6
                    CALL decrye
                    EX   AF,AF'
                    SET  5,(HL)
                    DEC  C
                    RET  Z
                    SUB  D
                    JP   NC,$+11
                    ADD  A,E
                    DEC  H
                    DJNZ $+6
                    CALL decrye
                    EX   AF,AF'
                    SET  4,(HL)
                    DEC  C
                    RET  Z
                    SUB  D
                    JP   NC,$+11
                    ADD  A,E
                    DEC  H
                    DJNZ $+6
                    CALL decrye
                    EX   AF,AF'
                    SET  3,(HL)
                    DEC  C
                    RET  Z
                    SUB  D
                    JP   NC,$+11
                    ADD  A,E
                    DEC  H
                    DJNZ $+6
                    CALL decrye
                    EX   AF,AF'
                    SET  2,(HL)
                    DEC  C
                    RET  Z
                    SUB  D
                    JP   NC,$+11
                    ADD  A,E
                    DEC  H
                    DJNZ $+6
                    CALL decrye
                    EX   AF,AF'
                    SET  1,(HL)
                    DEC  C
                    RET  Z
                    SUB  D
                    JP   NC,$+11
                    ADD  A,E
                    DEC  H
                    DJNZ $+6
                    CALL decrye
                    EX   AF,AF'
                    SET  0,(HL)
                    DEC  C
                    RET  Z
                    SUB  D
                    INC  L
                    JP   NC,xupycyce
                    ADD  A,E
                    DEC  H
                    DJNZ xupycyce
                    CALL decrye
                    EX   AF,AF'
                    JP   xupycyce

;------------------------------------------------------------------------------
; yupye  -  Y-major, idzie w górę (Y maleje)
;------------------------------------------------------------------------------
yupye:              ADD  A,A
                    AND  $70
                    LD   (yupycyce-1),A
                    EX   AF,AF'
                    LD   H,A
                    AND  7
                    INC  A
                    LD   B,A
                    LD   C,D
                    INC  C
                    LD   A,D
                    RRA
                    JR   $
yupycyce:           SET  7,(HL)
                    DEC  C
                    RET  Z
                    DEC  H
                    DJNZ $+6
                    CALL decrye
                    EX   AF,AF'
                    SUB  E
                    JP   NC,$-12
                    ADD  A,D
                    SET  6,(HL)
                    DEC  C
                    RET  Z
                    DEC  H
                    DJNZ $+6
                    CALL decrye
                    EX   AF,AF'
                    SUB  E
                    JP   NC,$-12
                    ADD  A,D
                    SET  5,(HL)
                    DEC  C
                    RET  Z
                    DEC  H
                    DJNZ $+6
                    CALL decrye
                    EX   AF,AF'
                    SUB  E
                    JP   NC,$-12
                    ADD  A,D
                    SET  4,(HL)
                    DEC  C
                    RET  Z
                    DEC  H
                    DJNZ $+6
                    CALL decrye
                    EX   AF,AF'
                    SUB  E
                    JP   NC,$-12
                    ADD  A,D
                    SET  3,(HL)
                    DEC  C
                    RET  Z
                    DEC  H
                    DJNZ $+6
                    CALL decrye
                    EX   AF,AF'
                    SUB  E
                    JP   NC,$-12
                    ADD  A,D
                    SET  2,(HL)
                    DEC  C
                    RET  Z
                    DEC  H
                    DJNZ $+6
                    CALL decrye
                    EX   AF,AF'
                    SUB  E
                    JP   NC,$-12
                    ADD  A,D
                    SET  1,(HL)
                    DEC  C
                    RET  Z
                    DEC  H
                    DJNZ $+6
                    CALL decrye
                    EX   AF,AF'
                    SUB  E
                    JP   NC,$-12
                    ADD  A,D
                    SET  0,(HL)
                    DEC  C
                    RET  Z
                    DEC  H
                    DJNZ $+6
                    CALL decrye
                    EX   AF,AF'
                    SUB  E
                    JP   NC,$-12
                    ADD  A,D
                    INC  L
                    JP   yupycyce

;------------------------------------------------------------------------------
; decrye  -  helper: przejście do następnej linii w górę
;------------------------------------------------------------------------------
decrye:             EX   AF,AF'
                    LD   B,8
                    LD   A,L
                    SUB  32
                    LD   L,A
                    RET  C
                    LD   A,H
                    ADD  A,B
                    LD   H,A
                    RET

;------------------------------------------------------------------------------
        ENDIF
        ENDMODULE
