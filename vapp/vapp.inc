; OS V Game API 1 -- sjasmplus. Include AFTER your entry code.
; Use from the foreground with DI, IM 1, bank 0 and ROM 1.
; Writes consume BC bytes at V_DATA. Read calls overwrite the same buffer.
; CF=0 success, A=0, HL=V_DATA, BC=reply length. Treat other registers as volatile.
V_DATA equ $6016
V_MAX  equ 4096
V_GATE equ $5d40
V_PRESENT:
        ld hl,($5d38)
        ld de,$4156
        or a
        sbc hl,de
        ret nz
        ld hl,($5d3a)
        ld de,$5050
        or a
        sbc hl,de
        ret nz
        ld hl,($6000)
        ld de,$4156
        or a
        sbc hl,de
        ret nz
        ld a,($6002)
        cp '1'
        ret
V_GET_USER:
        ld a,1
        jr V_READ
V_LOAD_SAVE:
        ld a,2
        jr V_READ
V_SAVE_GAME:
        ld a,3
        jp V_GATE
V_DAILY:
        ld a,4
        jr V_READ
V_SAVE_SCORE:
        ld a,5
        jp V_GATE
V_LOAD_LEVEL:
V_LOAD_MUSIC:
V_LOAD_ASSET:
        ld a,6
        jp V_GATE
V_GET_IDEA:
        ld a,7
V_READ: ld bc,0
        jp V_GATE
