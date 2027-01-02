# VGUI/1 for OS V

Use VGUI to build a menu, editor or control panel in a foreground VAPP. The ZX reads its keyboard and runs the application. V-Bus keeps one form per launch and renders it with the OS V font and monitor colours. A key press normally costs one V-Bus call, including any updated pixels and attributes. An idle form needs no polling.

Declare `"services":["bus"]` and `"devices":["VGUI"]` in VAPP.JSON, merging them with other required services and devices. Include `vgui.inc` after `vbus.inc`. Use the VAPP/1 foreground conventions with DI, IM 1, ROM 1 and bank 0. Keep code, command strings and application state outside V_DATA.

## A working selector

Save this as MAIN.ASM in the SDK directory. Assemble it with `sjasmplus --raw=MENU.BIN MAIN.ASM` and package the binary with pack.py. Q and A move focus. O and P cycle through models. Enter applies the choice to the output label or activates Close. Space returns to OS V.

```asm
        org $c000
        di
        im 1
        call V_PRESENT
        ret nz
        ld hl,form
        ld bc,endform-layout
        call VUI_FORM
        ret c
release:
        call scan
        or a
        jr nz,release
waitkey:
        call scan
        or a
        jr z,waitkey
        cp VUI_ESCAPE
        ret z
        call VUI_KEY
        ret c
        cp VUI_ACTIVATE
        jr nz,release
        ld a,(VUI_ID)
        cp 3
        ret z
        ld hl,getmodel
        call VB_QUERY
        ret c
        ld a,b
        or a
        ret nz
        ld a,c
        or a
        ret z
        cp 8
        ret nc
        push bc
        ld de,caption
        ldir
        pop bc
        ld hl,setmodel
        call VUI_SEND
        ret c
        jr release
scan:   ld a,$7f
        in a,($fe)
        bit 0,a
        ld a,VUI_ESCAPE
        ret z
        ld a,$fb
        in a,($fe)
        bit 0,a
        ld a,VUI_UP
        ret z
        ld a,$fd
        in a,($fe)
        bit 0,a
        ld a,VUI_DOWN
        ret z
        ld a,$df
        in a,($fe)
        bit 1,a
        jr nz,scanp
        ld a,VUI_LEFT
        ret
scanp:  bit 0,a
        ld a,VUI_RIGHT
        ret z
        ld a,$bf
        in a,($fe)
        bit 0,a
        ld a,VUI_ENTER
        ret z
        xor a
        ret
form:   db "VGUI FORM B",0
layout: db "TITLE 10 1 1 30 MODEL PICKER",10
        db "OPTION 1 4 1 16 Model|SHIP|CRYSTAL|CUBE",10
        db "CARD 2 7 1 30 Apply|Copy this model to the output",10
        db "BUTTON 3 11 1 16 Close",10
        db "TITLE 11 15 1 30 OUTPUT",10
        db "LABEL 4 17 1 30 No selection",10
        db "LABEL 12 22 1 30 Q/A Move  O/P Choose  Enter Apply  Space Exit"
endform:
getmodel: db "VGUI GET 1",0
setmodel: db "VGUI SET 4",0
caption:  ds 7
        include "vbus.inc"
        include "vgui.inc"
```

## Layout

Send `VGUI FORM`, optionally followed by a monitor code (`G` green, `Y` yellow, `B` blue, `W` white). The default is G. Write one or more printable ASCII records with single spaces between the first six fields. Separate records with LF (10). A final LF is optional. Coordinates are zero-based in the 32 × 24 grid of 8 × 8 cells.

```text
KIND id row column width caption
TITLE 10 0 0 32 Profile
INPUT 1 3 1 20 Pilot|
OPTION 2 5 1 20 Sound|ON|OFF
BUTTON 3 8 1 14 Save
BUTTON 4 8 17 14 Cancel
```

IDs are unique decimal values 1–255. Width is 4–32 cells. Rectangles must fit the screen and may share a row if they do not overlap. Focus starts on the first interactive record and follows declaration order, wrapping in both directions. A form containing only static text has focus ID zero.

| Kind | Last field | Behaviour |
| --- | --- | --- |
| TITLE | Heading | Static text with a dotted rule |
| LABEL | Text | Static output. Use SET with an empty body to clear it |
| BUTTON | Caption | Centred action |
| CARD | Caption\|Detail | Action occupying two consecutive rows |
| OPTION | Caption\|First\|Second\|… | 2–255 nonempty choices, initially the first |
| INPUT | Caption\|Initial text | Append printable ASCII and erase from the end. Leave the initial text empty for a blank field |

For width `w`, the capacity of an interactive control is `floor((8*w-18)/5)` characters. A button or each line of a card can use that many characters. An option shares its capacity between the caption and the longest choice. An input reserves one character for the cursor and splits the rest between the caption and the field. Leave room for at least one typed character. Static text can use `floor((8*w-8)/5)` characters. Invalid layouts leave the previous form intact.

## Calls and replies

Use the ordinary VA1 operation 8 envelope. The header ends at the first zero. The entire request, including that zero and any body, must fit in 4096 bytes. All header numbers are decimal. A successful response has status 0. Status 2 means invalid arguments or layout. Status 3 means no current form or unknown ID. The VAPP gate also checks device access.

| Header | Body | Reply |
| --- | --- | --- |
| VGUI FORM [monitor] | Layout | Initial event with zero rows. Use READ for the initial screen |
| VGUI FORM monitor row ... | Layout | Initial event with the listed rows in one call (V-Bus 2.0.0-dev.19 and later) |
| VGUI KEY | One key byte | Event and changed rows |
| VGUI KEY name | Empty | Same as a key byte |
| VGUI FOCUS id | Empty | Focus an interactive widget and return an event with changes |
| VGUI GET id | Empty | Raw ASCII without a terminator. Selected choice, input text, caption or both card lines separated by a pipe |
| VGUI SET id | New content | Event and changed rows. Send one **binary** zero-based index for OPTION, field text for INPUT, or the last layout field for other controls |
| VGUI ROWS first count | Empty | Event with 1–14 consecutive rows inside 0–23 |
| VGUI READ 0 | Empty | First 4096 bytes of native SCR |
| VGUI READ 1 | Empty | Remaining 2816 bytes of the same screen if the form is unchanged |

Map physical keys to LEFT (8), RIGHT (9), DOWN (10), UP (11), ERASE (12), ENTER (13) and CANCEL (27). LEFT and RIGHT cycle options. UP and DOWN change focus. ENTER activates the focused control. Space also activates it outside an input. An input accepts ASCII 32–126, including Space. A full input ignores new characters. CANCEL reports an event so the application can decide what to do next.

Every event starts with **four bytes**. Byte 0 is NONE (0), MOVE (1), CHANGE (2), ACTIVATE (3) or CANCEL (4). Byte 1 is the current focus ID. Byte 2 is the focused option index, the focused input length, or zero. Byte 3 is the row count. The focus fields always describe the current focus, even when SET updates another widget. CHANGE may have zero rows if the visible text stayed the same.

Each row record is **289 bytes** in ascending row order. It starts with the row number, then eight 32-byte scanlines from top to bottom and 32 attribute bytes. A patch replaces complete rows, including any blank cells. Place any locally drawn content on separate rows or restore it after the update. A 14-row packet is 4050 bytes. A key press can affect at most four rows. After a lost reply use READ to redraw, then ROWS to recover focus. Replaying a key may apply it twice.

## sjasmplus entry points

For a partial display such as a HUD, `VGUI FORM G 0 23` sets up the
form and returns just the top and bottom rows. Specify the monitor
and 1–14 row numbers in strictly ascending order, each from 0 to 23.
Use VUI_SEND to paint these rows or VB_SEND to keep the raw event for
later. VUI_FORM expects the full-screen form command without row numbers.

All routines may change registers. Check carry before using a result. On error carry is set and A holds the status. The next bus call overwrites V_DATA.

| Routine | Parameters and effect |
| --- | --- |
| VUI_FORM | HL points to header, zero and layout. BC counts layout bytes only. Sends FORM and uses both READ calls to draw the primary screen |
| VUI_DRAW | Redraws the primary screen in two calls. Preserves the last event in memory |
| VUI_KEY | A holds a key byte. Sends it and applies changed rows |
| VUI_QUERY | HL points to a zero-terminated FOCUS, ROWS or named KEY command |
| VUI_SEND | HL points to header, zero and body. BC counts body bytes. Use for SET, KEY or FORM with row numbers |
| VUI_APPLY | Validates an event already at V_DATA with byte count BC and paints its rows |
| VB_QUERY | Use for GET or raw READ. On success HL points to the data and BC holds its size. Check BC before copying, especially for an empty input or label |

On success VUI_FORM and VUI_DRAW return A = 0. The other VUI routines return the event number in A. The SDK keeps the four header bytes at VUI_EVENT, VUI_ID, VUI_VALUE and VUI_COUNT. Use VUI_LEFT through VUI_ENTER or VUI_ESCAPE for key input and VUI_NONE through VUI_CANCEL for events.
