; VMEM for sjasmplus. Include AFTER vbus.inc (or vdata.inc / vpipe.inc).
; Foreground only. Keep names and write sources outside V_DATA.
; CF clear = A=0, HL=V_DATA, BC=reply bytes. Other registers volatile.
VM_BANKS        equ 64
VM_BANK_SIZE    equ 16384
VM_PAGE_SIZE    equ 2048
VM_PAGES        equ VM_BANK_SIZE / VM_PAGE_SIZE
VM_NAME_SIZE    equ 32

; A = bank, C = page. Returns exactly VM_PAGE_SIZE bytes in V_DATA.
VM_PAGE:
        ld hl,VM_PAGE_TEXT
        call VM_ADDRESS
        ret c
        call VM_CALL
        ret c
        ld a,b
        cp high VM_PAGE_SIZE
        jp nz,VB_INVALID
        ld a,c
        or a
        jp nz,VB_INVALID
        ret

; A = bank, C = page, HL -> VM_PAGE_SIZE bytes of app memory.
VM_SETPAGE:
        push hl
        ld hl,VM_SETPAGE_TEXT
        call VM_ADDRESS
        pop hl
        ret c
        ld bc,VM_PAGE_SIZE
        jr VM_BODY

; HL -> resource name with a final zero, DE -> data, BC = byte count.
VM_PUT:
        push bc
        push de
        ld de,VM_PUT_TEXT
        call VM_NAMED
        pop hl
        pop bc
        ret c
        jr VM_BODY

; HL -> resource name with a final zero. Full resource must fit V_DATA.
VM_GET:
        ld de,VM_GET_TEXT
        call VM_NAMED
        ret c
        jr VM_CALL

; DE -> command prefix. Reject spaces to keep GET a single-name query.
VM_NAMED:
        push hl
        ex de,hl
        call VM_PREFIX
        pop hl
        ld b,VM_NAME_SIZE+1
.name:  ld a,(hl)
        cp ' '
        jp z,VB_INVALID
        ld (de),a
        inc hl
        inc de
        or a
        ret z
        djnz .name
        jp VB_INVALID

; DE -> first byte after the command and zero. Check the combined size
; before LDIR, including the zero-count case (65536 copies on a Z80).
VM_BODY:
        ld a,b
        or c
        jp z,VB_INVALID
        push hl
        ld hl,V_DATA+V_MAX
        or a
        sbc hl,de
        sbc hl,bc
        pop hl
        jp c,VB_INVALID
        ldir
VM_CALL:
        ex de,hl
        ld de,V_DATA
        or a
        sbc hl,de
        ld b,h
        ld c,l
        jp VB_CALL

; Append a two-digit bank and one-digit page to the prefix at HL.
VM_ADDRESS:
        cp VM_BANKS
        jp nc,VB_INVALID
        ld b,a
        ld a,c
        cp VM_PAGES
        jp nc,VB_INVALID
        call VM_PREFIX
        ld a,b
        ld b,'0'
.ten:   cp 10
        jr c,.digits
        sub 10
        inc b
        jr .ten
.digits:
        add a,'0'
        ld h,a
        ld a,b
        ld (de),a
        inc de
        ld a,h
        ld (de),a
        inc de
        ld a,' '
        ld (de),a
        inc de
        ld a,c
        add a,'0'
        ld (de),a
        inc de
        xor a
        ld (de),a
        inc de
        ret

VM_PREFIX:
        ld de,V_DATA
.copy:  ld a,(hl)
        inc hl
        or a
        ret z
        ld (de),a
        inc de
        jr .copy

VM_PAGE_TEXT:    db "VMEM PAGE ",0
VM_SETPAGE_TEXT: db "VMEM SETPAGE ",0
VM_PUT_TEXT:     db "VMEM PUT ",0
VM_GET_TEXT:     db "VMEM GET ",0
