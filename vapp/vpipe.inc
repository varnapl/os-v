; DATA/1 batches and pages. Include instead of vdata.inc.
        include "vdata.inc"

; Call immediately after successful VD_WAIT. DE = app scratch, BC = capacity.
; Copy only the validated row payload. CF=0, HL -> scratch, BC = rows.
; CF=1, A=2 on invalid page or destination. Keep the stack and live code
; outside the destination. The next VD_START may now overwrite V_DATA.
VD_STAGE:
        ld a,(VD_LAST)
        cp 1
        jp nz,VD_BAD
        ld hl,(V_DATA+12)
        ld a,h
        or l
        jp nz,VD_BAD
; VD_STAGE_PAGE also accepts one validated page of a larger snapshot.
; Pass DE = destination for THIS page, BC = remaining bytes there.
; Returns HL = start of copy and BC = rows on this page. Reuses VD_BAD.
VD_STAGE_PAGE:
        ld hl,(VD_BYTES)
        or a
        sbc hl,bc
        jr z,.fits
        jp nc,VD_BAD
.fits:  ld hl,$7017
        or a
        sbc hl,de
        jp nc,VD_BAD
        ld hl,(VD_BYTES)
        add hl,de
        jp c,VD_BAD
        ld bc,(VD_BYTES)
        ld a,b
        or c
        push de
        jr z,.empty
        ld hl,V_DATA+16
        ldir
.empty: pop hl
        ld bc,(V_DATA+14)
        or a
        ret
