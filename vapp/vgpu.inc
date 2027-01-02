; V-GPU, sjasmplus. Include after vbus.inc in writable RAM.
; Foreground only, DI, IM 1, bank 0, ROM 1. CF = error, A = status.
; HL input may start at V_DATA or reside entirely outside V_DATA.
VG_SHIP    equ 0
VG_CRYSTAL equ 1
VG_CUBE    equ 2
VG_MAX     equ 192
VG_CURRENT equ 255
VG_POSES   equ 32

; Select a built-in model, A = 0..2.
VG_MODEL:
        cp 3
        jp nc,VB_INVALID
        add a,'0'
        ld (VG_ID),a
        ld hl,VG_SELECT
        call VB_QUERY
        jr VG_ACK

; Upload a mesh. HL -> binary body, BC = its size in bytes.
VG_LOAD:
        ld a,b
        or c
        jp z,VB_INVALID
        ld de,1058             ; 2 + 3*64 + 9*96
        ex de,hl
        or a
        sbc hl,bc
        ex de,hl
        jp c,VB_INVALID
        ld de,VG_UPLOAD
        jr VG_SET

; HL -> x, y, distance, focal, near.
VG_CAMERA:
        ld de,VG_VIEW
        ld bc,5
        jr VG_SET

; HL -> dx, dy, dz, ambient.
VG_LIGHT:
        ld de,VG_LAMP
        ld bc,4
VG_SET: call VG_SEND
VG_ACK: ret c
        ld a,b
        or c
        ret z
        jp VB_INVALID

; HL -> rx, ry, rz, cx, cy, radius. Returns HL = V_DATA, BC = lines.
; VG_FRAME gives four bytes per line. VG_LIT appends a fifth, brightness.
VG_FRAME:
        ld de,VG_WIRE
        ld bc,6
        call VG_SEND
        ret c
        ld e,4
        jr VG_COUNT
VG_LIT:
        ld de,VG_SHADE
        ld bc,6
        call VG_SEND
        ret c
        ld e,5
VG_COUNT:
        ld d,0
.loop:  ld a,b
        or c
        jr z,.done
        ld a,c
        sub e
        ld c,a
        ld a,b
        sbc a,0
        jp c,VB_INVALID
        ld b,a
        inc d
        ld a,d
        cp VG_MAX+1
        jp nc,VB_INVALID
        inc hl                 ; Validate both Y bytes before a fast ZX draw.
        ld a,(hl)
        cp 192
        jp nc,VB_INVALID
        inc hl
        inc hl
        ld a,(hl)
        cp 192
        jp nc,VB_INVALID
        inc hl
        bit 0,e
        jr z,.loop
        inc hl
        jr .loop
.done:  ld c,d
        ld hl,V_DATA
        ret

; A = VG_CURRENT or preset 0..2, C = pose count, HL -> consecutive poses.
; Reply: HL = V_DATA, BC = total bytes. Each pose has a one-byte line
; count followed by that many four-byte FRAME records. Zero is valid.
VG_BATCH:
        ld de,VG_LIST
        cp VG_CURRENT
        jr z,.model
        cp 3
        jp nc,VB_INVALID
        add a,'0'
        ld (VG_PRESET_ID),a
        ld de,VG_PRESET
.model: ld a,c
        dec a
        cp VG_POSES
        jp nc,VB_INVALID
        inc a
        push af
        add a,a
        add a,c
        add a,a
        ld c,a
        ld b,0
        call VG_SEND
        jr nc,.sent
        pop de
        ret
.sent:  pop af

; A = expected poses, BC = bytes at V_DATA. Also usable after VM_GET.
; Require exact size and check both Y coordinates before any FastLine call.
VG_CHECK_BATCH:
        dec a
        cp VG_POSES
        jp nc,VB_INVALID
        inc a
        ld d,a
        ld hl,V_MAX
        or a
        sbc hl,bc
        jp c,VB_INVALID
        ld hl,V_DATA
        push bc
.pose:  ld a,b
        or c
        jr z,.bad
        dec bc
        ld a,(hl)
        inc hl
        cp VG_MAX+1
        jr nc,.bad
        or a
        jr z,.next
        ld e,a
.line:  ld a,c
        sub 4
        ld c,a
        ld a,b
        sbc a,0
        jr c,.bad
        ld b,a
        inc hl
        ld a,(hl)
        cp 192
        jr nc,.bad
        inc hl
        inc hl
        ld a,(hl)
        cp 192
        jr nc,.bad
        inc hl
        dec e
        jr nz,.line
.next:  dec d
        jr nz,.pose
        ld a,b
        or c
        jr nz,.bad
        pop bc
        ld hl,V_DATA
        ret
.bad:   pop bc
        jp VB_INVALID

; DE -> header size, command and zero. BC > 0. Copy the body backwards
; before the header so V_LOAD_ASSET output at V_DATA can be sent in place.
VG_SEND:
        ld a,(de)
        inc de
        push de
        add hl,bc
        dec hl
        ex de,hl
        ld l,a
        ld h,0
        add hl,bc
        push hl
        push bc
        ld bc,V_DATA-1
        add hl,bc
        pop bc
        ex de,hl
        lddr
        pop de
        pop hl
        push de
        ld c,a
        ld de,V_DATA
        ldir
        pop bc
        jp VB_CALL

VG_SELECT: db "VGPU MODEL "
VG_ID:     db "0",0
VG_UPLOAD: db .end-$-1,"VGPU LOAD",0
.end:
VG_VIEW:   db .end-$-1,"VGPU CAMERA",0
.end:
VG_LAMP:   db .end-$-1,"VGPU LIGHT",0
.end:
VG_WIRE:   db .end-$-1,"VGPU FRAME",0
.end:
VG_SHADE:  db .end-$-1,"VGPU LIT",0
.end:
VG_LIST:   db .end-$-1,"VGPU BATCH",0
.end:
VG_PRESET: db VG_PRESET_ID+2-$-1,"VGPU BATCH "
VG_PRESET_ID: db "0",0
