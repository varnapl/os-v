; V-Wire / Varna and Abraham. RAM-resident, non-reentrant. IM2 ISR preserves AF.
; DE=y0:x0 HL=y1:x1. Inclusive, either direction. Clip to 256x192 before calling.
; A=0 -> bank 5, A=$80 -> bank 7 (mapped at $C000). Patch once per frame.
wireBank:
        and $80
        ld (wxrbank+1),a
        ld (wxlbank+1),a
        ld (wyrbank+1),a
        ld (wylbank+1),a
        ret
draw:
        ld a,h
        sub d
        jr nc,sorted
        ex de,hl
        neg
sorted:
        ld b,a
        ld a,l
        sub e
        jr c,left
        ld c,a
        cp b
        jp c,wyr
        jp wxr
left:
        neg
        ld c,a
        cp b
        jp c,wyl
        jp wxl
yfix:
        ex af,af'
        ld b,8
        ld a,l
        add a,32
        ld l,a
        jr c,yfixed
        ld a,h
        sub b
        ld h,a
yfixed:
        ex af,af'
        ret
; wxr / normalized delta, entry point and final partial group
wxr:
        ld a,l
        and 7
        inc a
        ld (wxrtail+1),a
        ld a,e
        xor l
        and $f8
        jr nz,wxrmulti
        ld a,c
        inc a
        ld (wxrcount+1),a
        ld a,e
        and 7
        add a,a
        add a,16
        jr wxrlookup
wxrmulti:
        ld a,l
        and $f8
        ld l,a
        ld a,e
        and $f8
        sub l
        neg
        rrca
        rrca
        rrca
        ld (wxrcount+1),a
        ld a,e
        and 7
        add a,a
wxrlookup:
        ld l,a
        ld h,high wxrtable
        ld a,(hl)
        inc l
        ld h,(hl)
        ld l,a
        ld (wxrgo+1),hl
        ld h,high xoff
        ld l,e
        ld a,(hl)
        inc h
        ld l,d
        or (hl)
        inc h
        ld h,(hl)
        ld l,a
        ld a,h
wxrbank:
        xor 0
        ld h,a
        cpl
        and 7
        inc a
        ld d,b
        ld e,c
        ld b,a
wxrcount:
        ld c,0
        ld a,e
        srl a
wxrgo:
        jp 0
wxr0:
        set 7,(hl)
        sub d
        jr c,wxrdy0
wxr1:
        set 6,(hl)
        sub d
        jr c,wxrdy1
wxr2:
        set 5,(hl)
        sub d
        jr c,wxrdy2
wxr3:
        set 4,(hl)
        sub d
        jr c,wxrdy3
wxr4:
        set 3,(hl)
        sub d
        jr c,wxrdy4
wxr5:
        set 2,(hl)
        sub d
        jr c,wxrdy5
wxr6:
        set 1,(hl)
        sub d
        jr c,wxrdy6
wxr7:
        set 0,(hl)
        sub d
        jr c,wxrdy7
wxragain:
        inc l
        dec c
        jr nz,wxr0
wxrtail:
        ld c,0
        jr wxrshort0
wxrdy0:
        add a,e
        inc h
        djnz wxr1
        call yfix
        jp wxr1
wxrdy1:
        add a,e
        inc h
        djnz wxr2
        call yfix
        jp wxr2
wxrdy2:
        add a,e
        inc h
        djnz wxr3
        call yfix
        jp wxr3
wxrdy3:
        add a,e
        inc h
        djnz wxr4
        call yfix
        jp wxr4
wxrdy4:
        add a,e
        inc h
        djnz wxr5
        call yfix
        jp wxr5
wxrdy5:
        add a,e
        inc h
        djnz wxr6
        call yfix
        jp wxr6
wxrdy6:
        add a,e
        inc h
        djnz wxr7
        call yfix
        jp wxr7
wxrdy7:
        add a,e
        inc h
        djnz wxragain
        call yfix
        jp wxragain
wxrshort0:
        set 7,(hl)
        dec c
        ret z
        sub d
        jp nc,wxrshort1
        add a,e
        inc h
        djnz wxrshort1
        call yfix
wxrshort1:
        set 6,(hl)
        dec c
        ret z
        sub d
        jp nc,wxrshort2
        add a,e
        inc h
        djnz wxrshort2
        call yfix
wxrshort2:
        set 5,(hl)
        dec c
        ret z
        sub d
        jp nc,wxrshort3
        add a,e
        inc h
        djnz wxrshort3
        call yfix
wxrshort3:
        set 4,(hl)
        dec c
        ret z
        sub d
        jp nc,wxrshort4
        add a,e
        inc h
        djnz wxrshort4
        call yfix
wxrshort4:
        set 3,(hl)
        dec c
        ret z
        sub d
        jp nc,wxrshort5
        add a,e
        inc h
        djnz wxrshort5
        call yfix
wxrshort5:
        set 2,(hl)
        dec c
        ret z
        sub d
        jp nc,wxrshort6
        add a,e
        inc h
        djnz wxrshort6
        call yfix
wxrshort6:
        set 1,(hl)
        dec c
        ret z
        sub d
        jp nc,wxrshort7
        add a,e
        inc h
        djnz wxrshort7
        call yfix
wxrshort7:
        set 0,(hl)
        dec c
        ret z
        align 256,0
wxrtable:
        dw wxr0,wxr1,wxr2,wxr3,wxr4,wxr5,wxr6,wxr7
        dw wxrshort0,wxrshort1,wxrshort2,wxrshort3,wxrshort4,wxrshort5,wxrshort6,wxrshort7
; wxl / normalized delta, entry point and final partial group
wxl:
        ld a,l
        cpl
        and 7
        inc a
        ld (wxltail+1),a
        ld a,e
        xor l
        and $f8
        jr nz,wxlmulti
        ld a,c
        inc a
        ld (wxlcount+1),a
        ld a,e
        and 7
        add a,a
        add a,16
        jr wxllookup
wxlmulti:
        ld a,l
        and $f8
        ld l,a
        ld a,e
        and $f8
        sub l
        rrca
        rrca
        rrca
        ld (wxlcount+1),a
        ld a,e
        and 7
        add a,a
wxllookup:
        ld l,a
        ld h,high wxltable
        ld a,(hl)
        inc l
        ld h,(hl)
        ld l,a
        ld (wxlgo+1),hl
        ld h,high xoff
        ld l,e
        ld a,(hl)
        inc h
        ld l,d
        or (hl)
        inc h
        ld h,(hl)
        ld l,a
        ld a,h
wxlbank:
        xor 0
        ld h,a
        cpl
        and 7
        inc a
        ld d,b
        ld e,c
        ld b,a
wxlcount:
        ld c,0
        ld a,e
        srl a
wxlgo:
        jp 0
wxl0:
        set 0,(hl)
        sub d
        jr c,wxldy0
wxl1:
        set 1,(hl)
        sub d
        jr c,wxldy1
wxl2:
        set 2,(hl)
        sub d
        jr c,wxldy2
wxl3:
        set 3,(hl)
        sub d
        jr c,wxldy3
wxl4:
        set 4,(hl)
        sub d
        jr c,wxldy4
wxl5:
        set 5,(hl)
        sub d
        jr c,wxldy5
wxl6:
        set 6,(hl)
        sub d
        jr c,wxldy6
wxl7:
        set 7,(hl)
        sub d
        jr c,wxldy7
wxlagain:
        dec l
        dec c
        jr nz,wxl0
wxltail:
        ld c,0
        jr wxlshort0
wxldy0:
        add a,e
        inc h
        djnz wxl1
        call yfix
        jp wxl1
wxldy1:
        add a,e
        inc h
        djnz wxl2
        call yfix
        jp wxl2
wxldy2:
        add a,e
        inc h
        djnz wxl3
        call yfix
        jp wxl3
wxldy3:
        add a,e
        inc h
        djnz wxl4
        call yfix
        jp wxl4
wxldy4:
        add a,e
        inc h
        djnz wxl5
        call yfix
        jp wxl5
wxldy5:
        add a,e
        inc h
        djnz wxl6
        call yfix
        jp wxl6
wxldy6:
        add a,e
        inc h
        djnz wxl7
        call yfix
        jp wxl7
wxldy7:
        add a,e
        inc h
        djnz wxlagain
        call yfix
        jp wxlagain
wxlshort0:
        set 0,(hl)
        dec c
        ret z
        sub d
        jp nc,wxlshort1
        add a,e
        inc h
        djnz wxlshort1
        call yfix
wxlshort1:
        set 1,(hl)
        dec c
        ret z
        sub d
        jp nc,wxlshort2
        add a,e
        inc h
        djnz wxlshort2
        call yfix
wxlshort2:
        set 2,(hl)
        dec c
        ret z
        sub d
        jp nc,wxlshort3
        add a,e
        inc h
        djnz wxlshort3
        call yfix
wxlshort3:
        set 3,(hl)
        dec c
        ret z
        sub d
        jp nc,wxlshort4
        add a,e
        inc h
        djnz wxlshort4
        call yfix
wxlshort4:
        set 4,(hl)
        dec c
        ret z
        sub d
        jp nc,wxlshort5
        add a,e
        inc h
        djnz wxlshort5
        call yfix
wxlshort5:
        set 5,(hl)
        dec c
        ret z
        sub d
        jp nc,wxlshort6
        add a,e
        inc h
        djnz wxlshort6
        call yfix
wxlshort6:
        set 6,(hl)
        dec c
        ret z
        sub d
        jp nc,wxlshort7
        add a,e
        inc h
        djnz wxlshort7
        call yfix
wxlshort7:
        set 7,(hl)
        dec c
        ret z
        align 256,0
wxltable:
        dw wxl7,wxl6,wxl5,wxl4,wxl3,wxl2,wxl1,wxl0
        dw wxlshort7,wxlshort6,wxlshort5,wxlshort4,wxlshort3,wxlshort2,wxlshort1,wxlshort0
; wyr / normalized delta, entry point and final partial group
wyr:
        ld a,h
        and 7
        inc a
        ld (wyrtail+1),a
        ld a,d
        xor h
        and $f8
        jr nz,wyrmulti
        ld a,b
        inc a
        ld (wyrtail+1),a
        ld a,e
        and 7
        add a,a
        add a,128
        jr wyrlookup
wyrmulti:
        ld a,d
        and $f8
        ld l,a
        ld a,h
        and $f8
        sub l
        rrca
        rrca
        rrca
        ld (wyrcount+1),a
        ld a,e
        add a,a
        add a,a
        add a,a
        xor d
        and $f8
        xor d
        and 63
        add a,a
wyrlookup:
        ld l,a
        ld h,high wyrtable
        ld a,(hl)
        inc l
        ld h,(hl)
        ld l,a
        ld (wyrgo+1),hl
        ld h,high xoff
        ld l,e
        ld a,(hl)
        inc h
        ld l,d
        or (hl)
        inc h
        ld h,(hl)
        ld l,a
        ld a,h
wyrbank:
        xor 0
        ld h,a
        ld d,c
        ld e,b
wyrcount:
        ld b,0
wyrtail:
        ld c,0
        ld a,e
        srl a
wyrgo:
        jp 0
wyrshort0:
        set 7,(hl)
        dec c
        ret z
        inc h
        sub d
        jp nc,wyrshort0
        add a,e
wyrshort1:
        set 6,(hl)
        dec c
        ret z
        inc h
        sub d
        jp nc,wyrshort1
        add a,e
wyrshort2:
        set 5,(hl)
        dec c
        ret z
        inc h
        sub d
        jp nc,wyrshort2
        add a,e
wyrshort3:
        set 4,(hl)
        dec c
        ret z
        inc h
        sub d
        jp nc,wyrshort3
        add a,e
wyrshort4:
        set 3,(hl)
        dec c
        ret z
        inc h
        sub d
        jp nc,wyrshort4
        add a,e
wyrshort5:
        set 2,(hl)
        dec c
        ret z
        inc h
        sub d
        jp nc,wyrshort5
        add a,e
wyrshort6:
        set 1,(hl)
        dec c
        ret z
        inc h
        sub d
        jp nc,wyrshort6
        add a,e
wyrshort7:
        set 0,(hl)
        dec c
        ret z
        inc h
        sub d
        jp nc,wyrshort7
        add a,e
        inc l
        jp wyrshort0
wyr_0_0:
        set 7,(hl)
        inc h
        sub d
        jr c,wyrdx0_0
wyr_0_1:
        set 7,(hl)
        inc h
        sub d
        jr c,wyrdx0_1
wyr_0_2:
        set 7,(hl)
        inc h
        sub d
        jr c,wyrdx0_2
wyr_0_3:
        set 7,(hl)
        inc h
        sub d
        jr c,wyrdx0_3
wyr_0_4:
        set 7,(hl)
        inc h
        sub d
        jr c,wyrdx0_4
wyr_0_5:
        set 7,(hl)
        inc h
        sub d
        jr c,wyrdx0_5
wyr_0_6:
        set 7,(hl)
        inc h
        sub d
        jr c,wyrdx0_6
wyr_0_7:
        set 7,(hl)
        inc h
        sub d
        jr c,wyrdx0_7
wyr_0_8:
        ex af,af'
        ld a,l
        add a,32
        ld l,a
        jr c,wyrfix0
        ld a,h
        sub 8
        ld h,a
wyrfix0:
        ex af,af'
        djnz wyr_0_0
        jp wyrshort0
wyrdx0_0:
        add a,e
        jp wyr_1_1
wyrdx0_1:
        add a,e
        jp wyr_1_2
wyrdx0_2:
        add a,e
        jp wyr_1_3
wyrdx0_3:
        add a,e
        jp wyr_1_4
wyrdx0_4:
        add a,e
        jp wyr_1_5
wyrdx0_5:
        add a,e
        jp wyr_1_6
wyrdx0_6:
        add a,e
        jp wyr_1_7
wyrdx0_7:
        add a,e
        jp wyr_1_8
wyr_1_0:
        set 6,(hl)
        inc h
        sub d
        jr c,wyrdx1_0
wyr_1_1:
        set 6,(hl)
        inc h
        sub d
        jr c,wyrdx1_1
wyr_1_2:
        set 6,(hl)
        inc h
        sub d
        jr c,wyrdx1_2
wyr_1_3:
        set 6,(hl)
        inc h
        sub d
        jr c,wyrdx1_3
wyr_1_4:
        set 6,(hl)
        inc h
        sub d
        jr c,wyrdx1_4
wyr_1_5:
        set 6,(hl)
        inc h
        sub d
        jr c,wyrdx1_5
wyr_1_6:
        set 6,(hl)
        inc h
        sub d
        jr c,wyrdx1_6
wyr_1_7:
        set 6,(hl)
        inc h
        sub d
        jr c,wyrdx1_7
wyr_1_8:
        ex af,af'
        ld a,l
        add a,32
        ld l,a
        jr c,wyrfix1
        ld a,h
        sub 8
        ld h,a
wyrfix1:
        ex af,af'
        djnz wyr_1_0
        jp wyrshort1
wyrdx1_0:
        add a,e
        jp wyr_2_1
wyrdx1_1:
        add a,e
        jp wyr_2_2
wyrdx1_2:
        add a,e
        jp wyr_2_3
wyrdx1_3:
        add a,e
        jp wyr_2_4
wyrdx1_4:
        add a,e
        jp wyr_2_5
wyrdx1_5:
        add a,e
        jp wyr_2_6
wyrdx1_6:
        add a,e
        jp wyr_2_7
wyrdx1_7:
        add a,e
        jp wyr_2_8
wyr_2_0:
        set 5,(hl)
        inc h
        sub d
        jr c,wyrdx2_0
wyr_2_1:
        set 5,(hl)
        inc h
        sub d
        jr c,wyrdx2_1
wyr_2_2:
        set 5,(hl)
        inc h
        sub d
        jr c,wyrdx2_2
wyr_2_3:
        set 5,(hl)
        inc h
        sub d
        jr c,wyrdx2_3
wyr_2_4:
        set 5,(hl)
        inc h
        sub d
        jr c,wyrdx2_4
wyr_2_5:
        set 5,(hl)
        inc h
        sub d
        jr c,wyrdx2_5
wyr_2_6:
        set 5,(hl)
        inc h
        sub d
        jr c,wyrdx2_6
wyr_2_7:
        set 5,(hl)
        inc h
        sub d
        jr c,wyrdx2_7
wyr_2_8:
        ex af,af'
        ld a,l
        add a,32
        ld l,a
        jr c,wyrfix2
        ld a,h
        sub 8
        ld h,a
wyrfix2:
        ex af,af'
        djnz wyr_2_0
        jp wyrshort2
wyrdx2_0:
        add a,e
        jp wyr_3_1
wyrdx2_1:
        add a,e
        jp wyr_3_2
wyrdx2_2:
        add a,e
        jp wyr_3_3
wyrdx2_3:
        add a,e
        jp wyr_3_4
wyrdx2_4:
        add a,e
        jp wyr_3_5
wyrdx2_5:
        add a,e
        jp wyr_3_6
wyrdx2_6:
        add a,e
        jp wyr_3_7
wyrdx2_7:
        add a,e
        jp wyr_3_8
wyr_3_0:
        set 4,(hl)
        inc h
        sub d
        jr c,wyrdx3_0
wyr_3_1:
        set 4,(hl)
        inc h
        sub d
        jr c,wyrdx3_1
wyr_3_2:
        set 4,(hl)
        inc h
        sub d
        jr c,wyrdx3_2
wyr_3_3:
        set 4,(hl)
        inc h
        sub d
        jr c,wyrdx3_3
wyr_3_4:
        set 4,(hl)
        inc h
        sub d
        jr c,wyrdx3_4
wyr_3_5:
        set 4,(hl)
        inc h
        sub d
        jr c,wyrdx3_5
wyr_3_6:
        set 4,(hl)
        inc h
        sub d
        jr c,wyrdx3_6
wyr_3_7:
        set 4,(hl)
        inc h
        sub d
        jr c,wyrdx3_7
wyr_3_8:
        ex af,af'
        ld a,l
        add a,32
        ld l,a
        jr c,wyrfix3
        ld a,h
        sub 8
        ld h,a
wyrfix3:
        ex af,af'
        djnz wyr_3_0
        jp wyrshort3
wyrdx3_0:
        add a,e
        jp wyr_4_1
wyrdx3_1:
        add a,e
        jp wyr_4_2
wyrdx3_2:
        add a,e
        jp wyr_4_3
wyrdx3_3:
        add a,e
        jp wyr_4_4
wyrdx3_4:
        add a,e
        jp wyr_4_5
wyrdx3_5:
        add a,e
        jp wyr_4_6
wyrdx3_6:
        add a,e
        jp wyr_4_7
wyrdx3_7:
        add a,e
        jp wyr_4_8
wyr_4_0:
        set 3,(hl)
        inc h
        sub d
        jr c,wyrdx4_0
wyr_4_1:
        set 3,(hl)
        inc h
        sub d
        jr c,wyrdx4_1
wyr_4_2:
        set 3,(hl)
        inc h
        sub d
        jr c,wyrdx4_2
wyr_4_3:
        set 3,(hl)
        inc h
        sub d
        jr c,wyrdx4_3
wyr_4_4:
        set 3,(hl)
        inc h
        sub d
        jr c,wyrdx4_4
wyr_4_5:
        set 3,(hl)
        inc h
        sub d
        jr c,wyrdx4_5
wyr_4_6:
        set 3,(hl)
        inc h
        sub d
        jr c,wyrdx4_6
wyr_4_7:
        set 3,(hl)
        inc h
        sub d
        jr c,wyrdx4_7
wyr_4_8:
        ex af,af'
        ld a,l
        add a,32
        ld l,a
        jr c,wyrfix4
        ld a,h
        sub 8
        ld h,a
wyrfix4:
        ex af,af'
        djnz wyr_4_0
        jp wyrshort4
wyrdx4_0:
        add a,e
        jp wyr_5_1
wyrdx4_1:
        add a,e
        jp wyr_5_2
wyrdx4_2:
        add a,e
        jp wyr_5_3
wyrdx4_3:
        add a,e
        jp wyr_5_4
wyrdx4_4:
        add a,e
        jp wyr_5_5
wyrdx4_5:
        add a,e
        jp wyr_5_6
wyrdx4_6:
        add a,e
        jp wyr_5_7
wyrdx4_7:
        add a,e
        jp wyr_5_8
wyr_5_0:
        set 2,(hl)
        inc h
        sub d
        jr c,wyrdx5_0
wyr_5_1:
        set 2,(hl)
        inc h
        sub d
        jr c,wyrdx5_1
wyr_5_2:
        set 2,(hl)
        inc h
        sub d
        jr c,wyrdx5_2
wyr_5_3:
        set 2,(hl)
        inc h
        sub d
        jr c,wyrdx5_3
wyr_5_4:
        set 2,(hl)
        inc h
        sub d
        jr c,wyrdx5_4
wyr_5_5:
        set 2,(hl)
        inc h
        sub d
        jr c,wyrdx5_5
wyr_5_6:
        set 2,(hl)
        inc h
        sub d
        jr c,wyrdx5_6
wyr_5_7:
        set 2,(hl)
        inc h
        sub d
        jr c,wyrdx5_7
wyr_5_8:
        ex af,af'
        ld a,l
        add a,32
        ld l,a
        jr c,wyrfix5
        ld a,h
        sub 8
        ld h,a
wyrfix5:
        ex af,af'
        djnz wyr_5_0
        jp wyrshort5
wyrdx5_0:
        add a,e
        jp wyr_6_1
wyrdx5_1:
        add a,e
        jp wyr_6_2
wyrdx5_2:
        add a,e
        jp wyr_6_3
wyrdx5_3:
        add a,e
        jp wyr_6_4
wyrdx5_4:
        add a,e
        jp wyr_6_5
wyrdx5_5:
        add a,e
        jp wyr_6_6
wyrdx5_6:
        add a,e
        jp wyr_6_7
wyrdx5_7:
        add a,e
        jp wyr_6_8
wyr_6_0:
        set 1,(hl)
        inc h
        sub d
        jr c,wyrdx6_0
wyr_6_1:
        set 1,(hl)
        inc h
        sub d
        jr c,wyrdx6_1
wyr_6_2:
        set 1,(hl)
        inc h
        sub d
        jr c,wyrdx6_2
wyr_6_3:
        set 1,(hl)
        inc h
        sub d
        jr c,wyrdx6_3
wyr_6_4:
        set 1,(hl)
        inc h
        sub d
        jr c,wyrdx6_4
wyr_6_5:
        set 1,(hl)
        inc h
        sub d
        jr c,wyrdx6_5
wyr_6_6:
        set 1,(hl)
        inc h
        sub d
        jr c,wyrdx6_6
wyr_6_7:
        set 1,(hl)
        inc h
        sub d
        jr c,wyrdx6_7
wyr_6_8:
        ex af,af'
        ld a,l
        add a,32
        ld l,a
        jr c,wyrfix6
        ld a,h
        sub 8
        ld h,a
wyrfix6:
        ex af,af'
        djnz wyr_6_0
        jp wyrshort6
wyrdx6_0:
        add a,e
        jp wyr_7_1
wyrdx6_1:
        add a,e
        jp wyr_7_2
wyrdx6_2:
        add a,e
        jp wyr_7_3
wyrdx6_3:
        add a,e
        jp wyr_7_4
wyrdx6_4:
        add a,e
        jp wyr_7_5
wyrdx6_5:
        add a,e
        jp wyr_7_6
wyrdx6_6:
        add a,e
        jp wyr_7_7
wyrdx6_7:
        add a,e
        jp wyr_7_8
wyr_7_0:
        set 0,(hl)
        inc h
        sub d
        jr c,wyrdx7_0
wyr_7_1:
        set 0,(hl)
        inc h
        sub d
        jr c,wyrdx7_1
wyr_7_2:
        set 0,(hl)
        inc h
        sub d
        jr c,wyrdx7_2
wyr_7_3:
        set 0,(hl)
        inc h
        sub d
        jr c,wyrdx7_3
wyr_7_4:
        set 0,(hl)
        inc h
        sub d
        jr c,wyrdx7_4
wyr_7_5:
        set 0,(hl)
        inc h
        sub d
        jr c,wyrdx7_5
wyr_7_6:
        set 0,(hl)
        inc h
        sub d
        jr c,wyrdx7_6
wyr_7_7:
        set 0,(hl)
        inc h
        sub d
        jr c,wyrdx7_7
wyr_7_8:
        ex af,af'
        ld a,l
        add a,32
        ld l,a
        jr c,wyrfix7
        ld a,h
        sub 8
        ld h,a
wyrfix7:
        ex af,af'
        djnz wyr_7_0
        jp wyrshort7
wyrdx7_0:
        add a,e
        inc l
        jp wyr_0_1
wyrdx7_1:
        add a,e
        inc l
        jp wyr_0_2
wyrdx7_2:
        add a,e
        inc l
        jp wyr_0_3
wyrdx7_3:
        add a,e
        inc l
        jp wyr_0_4
wyrdx7_4:
        add a,e
        inc l
        jp wyr_0_5
wyrdx7_5:
        add a,e
        inc l
        jp wyr_0_6
wyrdx7_6:
        add a,e
        inc l
        jp wyr_0_7
wyrdx7_7:
        add a,e
        inc l
        jp wyr_0_8
        align 256,0
wyrtable:
        dw wyr_0_0,wyr_0_1,wyr_0_2,wyr_0_3,wyr_0_4,wyr_0_5,wyr_0_6,wyr_0_7
        dw wyr_1_0,wyr_1_1,wyr_1_2,wyr_1_3,wyr_1_4,wyr_1_5,wyr_1_6,wyr_1_7
        dw wyr_2_0,wyr_2_1,wyr_2_2,wyr_2_3,wyr_2_4,wyr_2_5,wyr_2_6,wyr_2_7
        dw wyr_3_0,wyr_3_1,wyr_3_2,wyr_3_3,wyr_3_4,wyr_3_5,wyr_3_6,wyr_3_7
        dw wyr_4_0,wyr_4_1,wyr_4_2,wyr_4_3,wyr_4_4,wyr_4_5,wyr_4_6,wyr_4_7
        dw wyr_5_0,wyr_5_1,wyr_5_2,wyr_5_3,wyr_5_4,wyr_5_5,wyr_5_6,wyr_5_7
        dw wyr_6_0,wyr_6_1,wyr_6_2,wyr_6_3,wyr_6_4,wyr_6_5,wyr_6_6,wyr_6_7
        dw wyr_7_0,wyr_7_1,wyr_7_2,wyr_7_3,wyr_7_4,wyr_7_5,wyr_7_6,wyr_7_7
        dw wyrshort0,wyrshort1,wyrshort2,wyrshort3,wyrshort4,wyrshort5,wyrshort6,wyrshort7
; wyl / normalized delta, entry point and final partial group
wyl:
        ld a,h
        and 7
        inc a
        ld (wyltail+1),a
        ld a,d
        xor h
        and $f8
        jr nz,wylmulti
        ld a,b
        inc a
        ld (wyltail+1),a
        ld a,e
        and 7
        add a,a
        add a,128
        jr wyllookup
wylmulti:
        ld a,d
        and $f8
        ld l,a
        ld a,h
        and $f8
        sub l
        rrca
        rrca
        rrca
        ld (wylcount+1),a
        ld a,e
        add a,a
        add a,a
        add a,a
        xor d
        and $f8
        xor d
        and 63
        add a,a
wyllookup:
        ld l,a
        ld h,high wyltable
        ld a,(hl)
        inc l
        ld h,(hl)
        ld l,a
        ld (wylgo+1),hl
        ld h,high xoff
        ld l,e
        ld a,(hl)
        inc h
        ld l,d
        or (hl)
        inc h
        ld h,(hl)
        ld l,a
        ld a,h
wylbank:
        xor 0
        ld h,a
        ld d,c
        ld e,b
wylcount:
        ld b,0
wyltail:
        ld c,0
        ld a,e
        srl a
wylgo:
        jp 0
wylshort0:
        set 0,(hl)
        dec c
        ret z
        inc h
        sub d
        jp nc,wylshort0
        add a,e
wylshort1:
        set 1,(hl)
        dec c
        ret z
        inc h
        sub d
        jp nc,wylshort1
        add a,e
wylshort2:
        set 2,(hl)
        dec c
        ret z
        inc h
        sub d
        jp nc,wylshort2
        add a,e
wylshort3:
        set 3,(hl)
        dec c
        ret z
        inc h
        sub d
        jp nc,wylshort3
        add a,e
wylshort4:
        set 4,(hl)
        dec c
        ret z
        inc h
        sub d
        jp nc,wylshort4
        add a,e
wylshort5:
        set 5,(hl)
        dec c
        ret z
        inc h
        sub d
        jp nc,wylshort5
        add a,e
wylshort6:
        set 6,(hl)
        dec c
        ret z
        inc h
        sub d
        jp nc,wylshort6
        add a,e
wylshort7:
        set 7,(hl)
        dec c
        ret z
        inc h
        sub d
        jp nc,wylshort7
        add a,e
        dec l
        jp wylshort0
wyl_0_0:
        set 0,(hl)
        inc h
        sub d
        jr c,wyldx0_0
wyl_0_1:
        set 0,(hl)
        inc h
        sub d
        jr c,wyldx0_1
wyl_0_2:
        set 0,(hl)
        inc h
        sub d
        jr c,wyldx0_2
wyl_0_3:
        set 0,(hl)
        inc h
        sub d
        jr c,wyldx0_3
wyl_0_4:
        set 0,(hl)
        inc h
        sub d
        jr c,wyldx0_4
wyl_0_5:
        set 0,(hl)
        inc h
        sub d
        jr c,wyldx0_5
wyl_0_6:
        set 0,(hl)
        inc h
        sub d
        jr c,wyldx0_6
wyl_0_7:
        set 0,(hl)
        inc h
        sub d
        jr c,wyldx0_7
wyl_0_8:
        ex af,af'
        ld a,l
        add a,32
        ld l,a
        jr c,wylfix0
        ld a,h
        sub 8
        ld h,a
wylfix0:
        ex af,af'
        djnz wyl_0_0
        jp wylshort0
wyldx0_0:
        add a,e
        jp wyl_1_1
wyldx0_1:
        add a,e
        jp wyl_1_2
wyldx0_2:
        add a,e
        jp wyl_1_3
wyldx0_3:
        add a,e
        jp wyl_1_4
wyldx0_4:
        add a,e
        jp wyl_1_5
wyldx0_5:
        add a,e
        jp wyl_1_6
wyldx0_6:
        add a,e
        jp wyl_1_7
wyldx0_7:
        add a,e
        jp wyl_1_8
wyl_1_0:
        set 1,(hl)
        inc h
        sub d
        jr c,wyldx1_0
wyl_1_1:
        set 1,(hl)
        inc h
        sub d
        jr c,wyldx1_1
wyl_1_2:
        set 1,(hl)
        inc h
        sub d
        jr c,wyldx1_2
wyl_1_3:
        set 1,(hl)
        inc h
        sub d
        jr c,wyldx1_3
wyl_1_4:
        set 1,(hl)
        inc h
        sub d
        jr c,wyldx1_4
wyl_1_5:
        set 1,(hl)
        inc h
        sub d
        jr c,wyldx1_5
wyl_1_6:
        set 1,(hl)
        inc h
        sub d
        jr c,wyldx1_6
wyl_1_7:
        set 1,(hl)
        inc h
        sub d
        jr c,wyldx1_7
wyl_1_8:
        ex af,af'
        ld a,l
        add a,32
        ld l,a
        jr c,wylfix1
        ld a,h
        sub 8
        ld h,a
wylfix1:
        ex af,af'
        djnz wyl_1_0
        jp wylshort1
wyldx1_0:
        add a,e
        jp wyl_2_1
wyldx1_1:
        add a,e
        jp wyl_2_2
wyldx1_2:
        add a,e
        jp wyl_2_3
wyldx1_3:
        add a,e
        jp wyl_2_4
wyldx1_4:
        add a,e
        jp wyl_2_5
wyldx1_5:
        add a,e
        jp wyl_2_6
wyldx1_6:
        add a,e
        jp wyl_2_7
wyldx1_7:
        add a,e
        jp wyl_2_8
wyl_2_0:
        set 2,(hl)
        inc h
        sub d
        jr c,wyldx2_0
wyl_2_1:
        set 2,(hl)
        inc h
        sub d
        jr c,wyldx2_1
wyl_2_2:
        set 2,(hl)
        inc h
        sub d
        jr c,wyldx2_2
wyl_2_3:
        set 2,(hl)
        inc h
        sub d
        jr c,wyldx2_3
wyl_2_4:
        set 2,(hl)
        inc h
        sub d
        jr c,wyldx2_4
wyl_2_5:
        set 2,(hl)
        inc h
        sub d
        jr c,wyldx2_5
wyl_2_6:
        set 2,(hl)
        inc h
        sub d
        jr c,wyldx2_6
wyl_2_7:
        set 2,(hl)
        inc h
        sub d
        jr c,wyldx2_7
wyl_2_8:
        ex af,af'
        ld a,l
        add a,32
        ld l,a
        jr c,wylfix2
        ld a,h
        sub 8
        ld h,a
wylfix2:
        ex af,af'
        djnz wyl_2_0
        jp wylshort2
wyldx2_0:
        add a,e
        jp wyl_3_1
wyldx2_1:
        add a,e
        jp wyl_3_2
wyldx2_2:
        add a,e
        jp wyl_3_3
wyldx2_3:
        add a,e
        jp wyl_3_4
wyldx2_4:
        add a,e
        jp wyl_3_5
wyldx2_5:
        add a,e
        jp wyl_3_6
wyldx2_6:
        add a,e
        jp wyl_3_7
wyldx2_7:
        add a,e
        jp wyl_3_8
wyl_3_0:
        set 3,(hl)
        inc h
        sub d
        jr c,wyldx3_0
wyl_3_1:
        set 3,(hl)
        inc h
        sub d
        jr c,wyldx3_1
wyl_3_2:
        set 3,(hl)
        inc h
        sub d
        jr c,wyldx3_2
wyl_3_3:
        set 3,(hl)
        inc h
        sub d
        jr c,wyldx3_3
wyl_3_4:
        set 3,(hl)
        inc h
        sub d
        jr c,wyldx3_4
wyl_3_5:
        set 3,(hl)
        inc h
        sub d
        jr c,wyldx3_5
wyl_3_6:
        set 3,(hl)
        inc h
        sub d
        jr c,wyldx3_6
wyl_3_7:
        set 3,(hl)
        inc h
        sub d
        jr c,wyldx3_7
wyl_3_8:
        ex af,af'
        ld a,l
        add a,32
        ld l,a
        jr c,wylfix3
        ld a,h
        sub 8
        ld h,a
wylfix3:
        ex af,af'
        djnz wyl_3_0
        jp wylshort3
wyldx3_0:
        add a,e
        jp wyl_4_1
wyldx3_1:
        add a,e
        jp wyl_4_2
wyldx3_2:
        add a,e
        jp wyl_4_3
wyldx3_3:
        add a,e
        jp wyl_4_4
wyldx3_4:
        add a,e
        jp wyl_4_5
wyldx3_5:
        add a,e
        jp wyl_4_6
wyldx3_6:
        add a,e
        jp wyl_4_7
wyldx3_7:
        add a,e
        jp wyl_4_8
wyl_4_0:
        set 4,(hl)
        inc h
        sub d
        jr c,wyldx4_0
wyl_4_1:
        set 4,(hl)
        inc h
        sub d
        jr c,wyldx4_1
wyl_4_2:
        set 4,(hl)
        inc h
        sub d
        jr c,wyldx4_2
wyl_4_3:
        set 4,(hl)
        inc h
        sub d
        jr c,wyldx4_3
wyl_4_4:
        set 4,(hl)
        inc h
        sub d
        jr c,wyldx4_4
wyl_4_5:
        set 4,(hl)
        inc h
        sub d
        jr c,wyldx4_5
wyl_4_6:
        set 4,(hl)
        inc h
        sub d
        jr c,wyldx4_6
wyl_4_7:
        set 4,(hl)
        inc h
        sub d
        jr c,wyldx4_7
wyl_4_8:
        ex af,af'
        ld a,l
        add a,32
        ld l,a
        jr c,wylfix4
        ld a,h
        sub 8
        ld h,a
wylfix4:
        ex af,af'
        djnz wyl_4_0
        jp wylshort4
wyldx4_0:
        add a,e
        jp wyl_5_1
wyldx4_1:
        add a,e
        jp wyl_5_2
wyldx4_2:
        add a,e
        jp wyl_5_3
wyldx4_3:
        add a,e
        jp wyl_5_4
wyldx4_4:
        add a,e
        jp wyl_5_5
wyldx4_5:
        add a,e
        jp wyl_5_6
wyldx4_6:
        add a,e
        jp wyl_5_7
wyldx4_7:
        add a,e
        jp wyl_5_8
wyl_5_0:
        set 5,(hl)
        inc h
        sub d
        jr c,wyldx5_0
wyl_5_1:
        set 5,(hl)
        inc h
        sub d
        jr c,wyldx5_1
wyl_5_2:
        set 5,(hl)
        inc h
        sub d
        jr c,wyldx5_2
wyl_5_3:
        set 5,(hl)
        inc h
        sub d
        jr c,wyldx5_3
wyl_5_4:
        set 5,(hl)
        inc h
        sub d
        jr c,wyldx5_4
wyl_5_5:
        set 5,(hl)
        inc h
        sub d
        jr c,wyldx5_5
wyl_5_6:
        set 5,(hl)
        inc h
        sub d
        jr c,wyldx5_6
wyl_5_7:
        set 5,(hl)
        inc h
        sub d
        jr c,wyldx5_7
wyl_5_8:
        ex af,af'
        ld a,l
        add a,32
        ld l,a
        jr c,wylfix5
        ld a,h
        sub 8
        ld h,a
wylfix5:
        ex af,af'
        djnz wyl_5_0
        jp wylshort5
wyldx5_0:
        add a,e
        jp wyl_6_1
wyldx5_1:
        add a,e
        jp wyl_6_2
wyldx5_2:
        add a,e
        jp wyl_6_3
wyldx5_3:
        add a,e
        jp wyl_6_4
wyldx5_4:
        add a,e
        jp wyl_6_5
wyldx5_5:
        add a,e
        jp wyl_6_6
wyldx5_6:
        add a,e
        jp wyl_6_7
wyldx5_7:
        add a,e
        jp wyl_6_8
wyl_6_0:
        set 6,(hl)
        inc h
        sub d
        jr c,wyldx6_0
wyl_6_1:
        set 6,(hl)
        inc h
        sub d
        jr c,wyldx6_1
wyl_6_2:
        set 6,(hl)
        inc h
        sub d
        jr c,wyldx6_2
wyl_6_3:
        set 6,(hl)
        inc h
        sub d
        jr c,wyldx6_3
wyl_6_4:
        set 6,(hl)
        inc h
        sub d
        jr c,wyldx6_4
wyl_6_5:
        set 6,(hl)
        inc h
        sub d
        jr c,wyldx6_5
wyl_6_6:
        set 6,(hl)
        inc h
        sub d
        jr c,wyldx6_6
wyl_6_7:
        set 6,(hl)
        inc h
        sub d
        jr c,wyldx6_7
wyl_6_8:
        ex af,af'
        ld a,l
        add a,32
        ld l,a
        jr c,wylfix6
        ld a,h
        sub 8
        ld h,a
wylfix6:
        ex af,af'
        djnz wyl_6_0
        jp wylshort6
wyldx6_0:
        add a,e
        jp wyl_7_1
wyldx6_1:
        add a,e
        jp wyl_7_2
wyldx6_2:
        add a,e
        jp wyl_7_3
wyldx6_3:
        add a,e
        jp wyl_7_4
wyldx6_4:
        add a,e
        jp wyl_7_5
wyldx6_5:
        add a,e
        jp wyl_7_6
wyldx6_6:
        add a,e
        jp wyl_7_7
wyldx6_7:
        add a,e
        jp wyl_7_8
wyl_7_0:
        set 7,(hl)
        inc h
        sub d
        jr c,wyldx7_0
wyl_7_1:
        set 7,(hl)
        inc h
        sub d
        jr c,wyldx7_1
wyl_7_2:
        set 7,(hl)
        inc h
        sub d
        jr c,wyldx7_2
wyl_7_3:
        set 7,(hl)
        inc h
        sub d
        jr c,wyldx7_3
wyl_7_4:
        set 7,(hl)
        inc h
        sub d
        jr c,wyldx7_4
wyl_7_5:
        set 7,(hl)
        inc h
        sub d
        jr c,wyldx7_5
wyl_7_6:
        set 7,(hl)
        inc h
        sub d
        jr c,wyldx7_6
wyl_7_7:
        set 7,(hl)
        inc h
        sub d
        jr c,wyldx7_7
wyl_7_8:
        ex af,af'
        ld a,l
        add a,32
        ld l,a
        jr c,wylfix7
        ld a,h
        sub 8
        ld h,a
wylfix7:
        ex af,af'
        djnz wyl_7_0
        jp wylshort7
wyldx7_0:
        add a,e
        dec l
        jp wyl_0_1
wyldx7_1:
        add a,e
        dec l
        jp wyl_0_2
wyldx7_2:
        add a,e
        dec l
        jp wyl_0_3
wyldx7_3:
        add a,e
        dec l
        jp wyl_0_4
wyldx7_4:
        add a,e
        dec l
        jp wyl_0_5
wyldx7_5:
        add a,e
        dec l
        jp wyl_0_6
wyldx7_6:
        add a,e
        dec l
        jp wyl_0_7
wyldx7_7:
        add a,e
        dec l
        jp wyl_0_8
        align 256,0
wyltable:
        dw wyl_7_0,wyl_7_1,wyl_7_2,wyl_7_3,wyl_7_4,wyl_7_5,wyl_7_6,wyl_7_7
        dw wyl_6_0,wyl_6_1,wyl_6_2,wyl_6_3,wyl_6_4,wyl_6_5,wyl_6_6,wyl_6_7
        dw wyl_5_0,wyl_5_1,wyl_5_2,wyl_5_3,wyl_5_4,wyl_5_5,wyl_5_6,wyl_5_7
        dw wyl_4_0,wyl_4_1,wyl_4_2,wyl_4_3,wyl_4_4,wyl_4_5,wyl_4_6,wyl_4_7
        dw wyl_3_0,wyl_3_1,wyl_3_2,wyl_3_3,wyl_3_4,wyl_3_5,wyl_3_6,wyl_3_7
        dw wyl_2_0,wyl_2_1,wyl_2_2,wyl_2_3,wyl_2_4,wyl_2_5,wyl_2_6,wyl_2_7
        dw wyl_1_0,wyl_1_1,wyl_1_2,wyl_1_3,wyl_1_4,wyl_1_5,wyl_1_6,wyl_1_7
        dw wyl_0_0,wyl_0_1,wyl_0_2,wyl_0_3,wyl_0_4,wyl_0_5,wyl_0_6,wyl_0_7
        dw wylshort7,wylshort6,wylshort5,wylshort4,wylshort3,wylshort2,wylshort1,wylshort0
        align 256,0
xoff:
        db 0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1
        db 2,2,2,2,2,2,2,2,3,3,3,3,3,3,3,3
        db 4,4,4,4,4,4,4,4,5,5,5,5,5,5,5,5
        db 6,6,6,6,6,6,6,6,7,7,7,7,7,7,7,7
        db 8,8,8,8,8,8,8,8,9,9,9,9,9,9,9,9
        db 10,10,10,10,10,10,10,10,11,11,11,11,11,11,11,11
        db 12,12,12,12,12,12,12,12,13,13,13,13,13,13,13,13
        db 14,14,14,14,14,14,14,14,15,15,15,15,15,15,15,15
        db 16,16,16,16,16,16,16,16,17,17,17,17,17,17,17,17
        db 18,18,18,18,18,18,18,18,19,19,19,19,19,19,19,19
        db 20,20,20,20,20,20,20,20,21,21,21,21,21,21,21,21
        db 22,22,22,22,22,22,22,22,23,23,23,23,23,23,23,23
        db 24,24,24,24,24,24,24,24,25,25,25,25,25,25,25,25
        db 26,26,26,26,26,26,26,26,27,27,27,27,27,27,27,27
        db 28,28,28,28,28,28,28,28,29,29,29,29,29,29,29,29
        db 30,30,30,30,30,30,30,30,31,31,31,31,31,31,31,31
scanlo:
        db 0,0,0,0,0,0,0,0,32,32,32,32,32,32,32,32
        db 64,64,64,64,64,64,64,64,96,96,96,96,96,96,96,96
        db 128,128,128,128,128,128,128,128,160,160,160,160,160,160,160,160
        db 192,192,192,192,192,192,192,192,224,224,224,224,224,224,224,224
        db 0,0,0,0,0,0,0,0,32,32,32,32,32,32,32,32
        db 64,64,64,64,64,64,64,64,96,96,96,96,96,96,96,96
        db 128,128,128,128,128,128,128,128,160,160,160,160,160,160,160,160
        db 192,192,192,192,192,192,192,192,224,224,224,224,224,224,224,224
        db 0,0,0,0,0,0,0,0,32,32,32,32,32,32,32,32
        db 64,64,64,64,64,64,64,64,96,96,96,96,96,96,96,96
        db 128,128,128,128,128,128,128,128,160,160,160,160,160,160,160,160
        db 192,192,192,192,192,192,192,192,224,224,224,224,224,224,224,224
        db 0,0,0,0,0,0,0,0,32,32,32,32,32,32,32,32
        db 64,64,64,64,64,64,64,64,96,96,96,96,96,96,96,96
        db 128,128,128,128,128,128,128,128,160,160,160,160,160,160,160,160
        db 192,192,192,192,192,192,192,192,224,224,224,224,224,224,224,224
scanhi:
        db 64,65,66,67,68,69,70,71,64,65,66,67,68,69,70,71
        db 64,65,66,67,68,69,70,71,64,65,66,67,68,69,70,71
        db 64,65,66,67,68,69,70,71,64,65,66,67,68,69,70,71
        db 64,65,66,67,68,69,70,71,64,65,66,67,68,69,70,71
        db 72,73,74,75,76,77,78,79,72,73,74,75,76,77,78,79
        db 72,73,74,75,76,77,78,79,72,73,74,75,76,77,78,79
        db 72,73,74,75,76,77,78,79,72,73,74,75,76,77,78,79
        db 72,73,74,75,76,77,78,79,72,73,74,75,76,77,78,79
        db 80,81,82,83,84,85,86,87,80,81,82,83,84,85,86,87
        db 80,81,82,83,84,85,86,87,80,81,82,83,84,85,86,87
        db 80,81,82,83,84,85,86,87,80,81,82,83,84,85,86,87
        db 80,81,82,83,84,85,86,87,80,81,82,83,84,85,86,87
        db 88,89,90,91,92,93,94,95,88,89,90,91,92,93,94,95
        db 88,89,90,91,92,93,94,95,88,89,90,91,92,93,94,95
        db 88,89,90,91,92,93,94,95,88,89,90,91,92,93,94,95
        db 88,89,90,91,92,93,94,95,88,89,90,91,92,93,94,95
