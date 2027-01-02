; FLOW / DATA/1. Preload motion only. Define FLOW_STREAM to request live
; batches as in dev.13. Both variants run the same renderer in banks 5/7.
        org $c000
        di
        im 1
        ld hl,image
        ld de,$8000
        ld bc,imageEnd-$8000
        ldir
        ld de,$9000
        ld bc,29*256
        ldir
        jp boot
image:
        disp $8000
        ifdef FLOW_STREAM
BATCH   equ $8c00
        else
BATCH   equ $e000                 ; 7:$2000..$2fff, above shadow SCR
        assert BATCH >= $db00 && BATCH+4096 <= $10000
        endif
boot:   ld (restore+1),sp
        ld sp,$bff0
        call V_PRESENT
        jp nz,restore
        xor a
        out ($fe),a
        call start
        jp c,failed
        call setup
poll:   ld hl,query
        ld a,80
        call VD_WAIT
        jp c,abort
        ifdef FLOW_STREAM
        ld de,BATCH
        ld bc,256
        call VD_STAGE
        jp c,invalid
        ld a,c
        cp 64
        jp nz,invalid
        ; Request exactly one future batch. Its result stays on the host.
        ld hl,batchId
        inc (hl)
        ld a,(hl)
        and 15
        ld (hl),a
        call start
        jp c,abort
        else
        ; VD_WAIT validates page zero. The gate requires bank 0, so map
        ; the shadow bank only for the copy, keeping screen 5 on display.
        or a
        jp nz,invalid
        ld hl,(VD_TOTAL)
        ld de,1024
        sbc hl,de
        jp nz,invalid
        ld de,BATCH
        ld bc,4080
        call stage7
        jp c,invalid
        ld hl,second
        call VD_READ
        jp c,abort
        or a
        jp z,invalid
        ld de,BATCH+4080
        ld bc,16
        call stage7
        jp c,invalid
        ld hl,cancel
        call VD_CANCEL
        jp c,failed
        endif
        ld a,$17
        call page
        ld a,$86
        ld i,a
        im 2
        ld ix,BATCH
frame:  call terrain
        ei
vsync:  halt
        di
        ld a,(target)
        xor $80
        ld (target),a
        ld a,$17
        jr nz,.show
        ld a,$1f
.show:  call page
        ld a,$7f
        in a,($fe)
        rra
        jr nc,stop
        ld de,4
        add ix,de
        ifdef FLOW_STREAM
        ld a,ixl
        or a
        jr nz,frame
        ; Even batch length leaves screen 5 visible at the boundary.
        call foreground
        jp poll
        else
        ld a,ixh
        cp high (BATCH+4096)
        jr nz,frame
        ld ix,BATCH
        jr frame
        endif
stop:   call foreground
        ifdef FLOW_STREAM
        ld hl,cancel
        call VD_CANCEL
        endif
        jr restore
invalid:ld a,2
abort:  push af
        ld hl,cancel
        call VD_CANCEL
        pop af
        cp 7
        jr z,restore
failed: ld a,2
        out ($fe),a
.wait:  ld a,$7f
        in a,($fe)
        rra
        jr c,.wait
restore:ld sp,0
        xor a
        out ($fe),a
        ret

        ifndef FLOW_STREAM
stage7: push bc
        ld a,$17
        call page
        pop bc
        call VD_STAGE_PAGE
        push af
        ld a,$10
        call page
        pop af
        ret
        endif
start:  ld hl,request
        ifdef FLOW_STREAM
        ld bc,1
        else
        ld bc,0
        endif
        ld de,spec
        jp VD_START
foreground:
        di
        im 1
        ld a,$3f
        ld i,a
        ld a,$10
page:   ld bc,$7ffd
        out (c),a
        ret

; The first erase on each bank addresses a harmless blank byte.
setup:  ld hl,$ad00
        ld de,$ad01
        ld bc,1080-1
        ld (hl),$48
        ldir
        ld hl,$b200
        ld de,$b201
        ld bc,1080-1
        ld (hl),$c8
        ldir
        ld hl,$8600
        ld de,$8601
        ld bc,256
        ld (hl),$87
        ldir
        ld a,$c9
        ld ($8787),a
        ld hl,$4000
        ld de,$4001
        ld bc,6143
        ld (hl),0
        ldir
        ld hl,$a700
        ld de,$4000
.strip: ld bc,64
        ldir
        push de
        ld a,d
        add a,16
        ld d,a
        ld e,192
        ld bc,64
        ldir
        pop de
        inc d
        ld e,0
        ld a,d
        cp $48
        jr nz,.strip
        ld hl,colours
        ld de,$5800
.row:   ld b,32
        ld a,(hl)
.fill:  ld (de),a
        inc de
        djnz .fill
        inc hl
        ld a,d
        cp $5b
        jr nz,.row
        ld a,$17
        call page
        ld hl,$4000
        ld de,$c000
        ld bc,6912
        ldir
        jp foreground

target: db $80
colours:db 71,69,65,65,65,69,69,69,69,69,69,71
        db 71,71,69,69,69,69,69,65,65,65,69,71
        ifdef FLOW_STREAM
request:db "SVC.WAVE START SURF",0
batchId:db 0
rows    equ 64
        else
request:db "SVC.WAVE START LOOP",0
second: db "SVC.WAVE PAGE 1",0
rows    equ 1024
        endif
query:  db "SVC.WAVE POLL",0
cancel: db "SVC.WAVE CANCEL",0
spec:   db "SF01"
        dw 4,rows
        include "vpipe.inc"
        assert $ < $8600
        ds $8800-$

; One list of 540 addresses for each screen. Erase the previous sample
; set, then reuse the same stack area in reverse. No interrupts or CALLs
; until SP is restored. The two tables map Y to primary and shadow RAM.
terrain:
        ld (.back+1),sp
        ld a,(target)
        or a
        jr nz,.shadow
        ld sp,$ad00
        ld a,$90
        jr .patch
.shadow:ld sp,$b200
        ld a,$92
.patch: dup 30,k
        ld (.first+1+k*(.columnEnd-.row)),a
        edup
        xor a
        ld b,18
.erase: dup 30
        pop hl
        ld (hl),a
        edup
        djnz .erase
        ; Two phase accumulators in the alternate registers. Start at
        ; half a step for round-to-nearest even on negative slopes.
        exx
        ld de,$8080
        ld h,$ab
        ld l,(ix+2)
        ld a,(hl)
        ld (.base1+1),a
        ld a,l
        add a,a
        add a,a
        add a,a
        add a,a
        add a,a
        ld b,a
        inc h
        ld l,(ix+3)
        ld a,(hl)
        ld (.base2+1),a
        ld a,l
        add a,a
        add a,a
        add a,a
        add a,a
        add a,a
        ld c,a
        exx
        ld b,$95
        ld d,$94
        ld c,(ix+0)
        ld e,(ix+1)
.row:
        ; One bit pair per cell. All hits in a cell use the same mask,
        ; even when wave crests coincide. Y stays within 25..175.
        dup 30,k
        ld a,(bc)
        ld l,a
        ld a,(de)
        add a,l
        ld l,a
        if k==0
.first:
        endif
        ld h,$90
        ld a,(hl)
        add a,k+1
        inc h
        ld h,(hl)
        ld l,a
        ld (hl),$18
        push hl
        inc c
        inc e
        if k==0
.columnEnd:
        endif
        edup
        exx
        ld a,d
        add a,b
        ld d,a
        exx
        ld a,c
        jr nc,.base1
        add a,205
.base1: add a,0
        ld c,a
        exx
        ld a,e
        add a,c
        ld e,a
        exx
        ld a,e
        jr nc,.base2
        add a,197
.base2: add a,0
        ld e,a
        inc b
        ld a,b
        cp $a7
        jp nz,.row
.back:  ld sp,0
        ret
imageEnd:
        assert $ <= BATCH
        ent
        incbin "FLOW.DAT"
        assert $ <= $ffff
