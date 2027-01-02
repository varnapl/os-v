# Game Lab / Vector Run

Type GAME (or SVC GAME) in OS V to make a Z80 game from the supplied
Vector Run template. GAME 1, GAME 2 and GAME 3 open independent slots.
Each player chosen with VAPP USER has separate projects on this bridge.

* Use Q/A to move, O/P to edit. R turns the lit model. Z undoes one edit.
* T opens the course. Select one of eight gates with O/P, move it across
  five lanes with Q/A, then press Enter. The graph runs from left to right.
* G saves and exports. Space returns to the shell. Type the command shown
  on the bottom line, normally VAPP RUN1. Press Y on the card.
* Steer with O/P, Sinclair 1 or Kempston. Cross cyan arches or dodge red
  barriers. The test uses the centre of your craft at the gate plane.
  Three misses end the race. M or fire replays. Space leaves.
* Open GAME again to edit your course. Unsaved changes last for this
  session. The last build survives a bridge restart. Press G again to
  restore the playable VAPP in the new session. Save a copy of the VAPP
  from Files on the host for distribution. A conflicting filename gets
  a numeric suffix. Shared files are left untouched.

## Changing the code

The SDK includes the complete source and an editable example course.
Run these commands from the SDK directory with sjasmplus and Python.

    sjasmplus --inc=. --raw=RUN.BIN RUN/MAIN.ASM
    python3 pack.py RUN CUSTOM.VAPP --bin RUN.BIN

Use a distinct ID in RUN/VAPP.JSON for a new game. To reuse a designed
course, copy ASSETS/COURSE.BIN from the VAPP zip into RUN/ASSETS.
This example has one 14-byte asset. All values are unsigned, zero based.

| Byte | Meaning |
| --- | --- |
| 0 | Model (skiff, crystal, cube) |
| 1 | Speed (2, 3 or 4 phase units per frame) |
| 2 | Target type (pass, dodge) |
| 3 | Half-width at crossing (13, 20 or 26 pixels) |
| 4 | Ink (cyan, green, yellow, white) |
| 5 | Laps minus one (0..3) |
| 6..13 | Eight lane indices left to right (0..4) |

Vector Run 1.1 uses V-Bus 2.0.0-dev.19 or later. Startup makes four calls.
The ZX reads the course, asks VGPU for all five projected poses, saves
the compact reply in VMEM and gets the two HUD rows with the VGUI form.
For a replay the ZX validates the cached reply and rebuilds the five
local pointers. The poses and index fit in 512 bytes. The two HUD rows
take another 512 bytes. Once the race starts the ZX runs
all steering, perspective motion, collision checks, drawing via FastLine
and bank 5/7 flips. It makes no device calls until the result screen.
Use the OS V bridge when starting and replaying. This VAPP is not a
standalone tape. See VGPU.md, VMEM.md and VGUI.md for the device contracts.

## From the on-machine editor

For a project with your own logic, GAME CODE puts a small timing game in
an empty ASM draft. ASM, LIST, then 110 LD BC,2000 speeds up the marker.
END returns to the shell. GAME BUILD assembles the current draft and
creates a fresh numbered .ASM / .VAPP pair in DIR. Type VAPP CODE1
(or the generated name), press Y and time M to line up the cyan marker
above gold. Green border means success. Space leaves. Keep the two files
before shutting down the bridge. You can also start from a blank ASM draft
and write your own code. The resulting package declares VGPU, VMEM and
VGUI. The built-in assembler accepts plain Z80 and data directives.
Use sjasmplus on the host for full SDK includes and macros.
