; OS V VGUI/1, sjasmplus. Include AFTER vbus.inc. See VGUI.md.
; All registers volatile. CF = error, A = status on error.
VUI_NONE     equ 0
VUI_MOVE     equ 1
VUI_CHANGE   equ 2
VUI_ACTIVATE equ 3
VUI_CANCEL   equ 4
VUI_LEFT     equ 8
VUI_RIGHT    equ 9
VUI_DOWN     equ 10
VUI_UP       equ 11
VUI_ERASE    equ 12
VUI_ENTER    equ 13
VUI_ESCAPE   equ 27

; HL -> "VGUI FORM",0,layout. BC = length of layout only.
; Read the initial focus and paint the primary screen.
VUI_FORM:
        call VB_SEND
        ret c
        ld a,b
        or a
        jp nz,VB_INVALID
        ld a,c
        cp 4
        jp nz,VB_INVALID
        ld a,(V_DATA)
        or a
        jp nz,VB_INVALID
        call VUI_APPLY
        ret c

; Redraw the full 6912-byte screen, keeping the previous event.
VUI_DRAW:
        ld hl,VUI_FIRST
        call VB_QUERY
        ret c
        ld a,b
        cp 16
        jp nz,VB_INVALID
        ld a,c
        or a
        jp nz,VB_INVALID
        ld de,$4000
        ldir
        ld hl,VUI_SECOND
        call VB_QUERY
        ret c
        ld a,b
        cp 11
        jp nz,VB_INVALID
        ld a,c
        or a
        jp nz,VB_INVALID
        ld de,$5000
        ldir
        ret

; A = key code. The returned event is in A and VUI_EVENT.
VUI_KEY:
        ld (VUI_CODE),a
        ld hl,VUI_COMMAND
        ld bc,1
; HL -> command,0,body (SET, KEY or FORM with initial rows). BC = body length.
VUI_SEND:
        call VB_SEND
        ret c
        jr VUI_APPLY

; HL -> command,0 (FOCUS, ROWS or named KEY). Use VB_QUERY for GET.
VUI_QUERY:
        call VB_QUERY
        ret c

; BC = size at V_DATA. Validate every destination before painting any row.
VUI_APPLY:
        ld a,b
        or a
        jr nz,.header
        ld a,c
        cp 4
        jp c,VB_INVALID
.header:
        ld a,(V_DATA)
        cp 5
        jp nc,VB_INVALID
        ld a,(V_DATA+3)
        cp 15
        jp nc,VB_INVALID
        ld hl,4
        ld de,289
        push bc
        ld b,a
        or a
        jr z,.length
.size:  add hl,de
        djnz .size
.length:
        pop bc
        or a
        sbc hl,bc
        jp nz,VB_INVALID
        ld a,(V_DATA+3)
        or a
        jr z,.accept
        ld hl,V_DATA+4
        ld b,a
        ld c,0
.check: ld a,(hl)
        cp 24
        jp nc,VB_INVALID
        cp c
        jp c,VB_INVALID
        inc a
        ld c,a
        add hl,de
        djnz .check
.accept:
        ld hl,V_DATA
        ld de,VUI_EVENT
        ld bc,4
        ldir
        ld a,(VUI_COUNT)
        or a
        jr z,.done
        ld b,a
.row:   push bc
        ld a,(hl)
        inc hl
        push af
        and 7
        rrca
        rrca
        rrca
        ld e,a                  ; column zero of this character row
        pop af
        push af
        and 24
        add a,$40
        ld d,a                  ; bitmap third $40, $48 or $50
        ld a,8
.line:  push de
        ld bc,32
        ldir
        pop de
        inc d
        dec a
        jr nz,.line
        pop af
        rrca
        rrca
        rrca
        and 3
        add a,$58
        ld d,a                  ; attribute page $58, $59 or $5A
        ld bc,32
        ldir
        pop bc
        djnz .row
.done:  ld a,(VUI_EVENT)
        or a
        ret

VUI_EVENT:   db 0
VUI_ID:      db 0
VUI_VALUE:   db 0
VUI_COUNT:   db 0
VUI_FIRST:   db "VGUI READ 0",0
VUI_SECOND:  db "VGUI READ 1",0
VUI_COMMAND: db "VGUI KEY",0
VUI_CODE:    db 0
