# V-GPU for ZX Spectrum

V-GPU projects a 3D model on the V-Bus host CPU. The ZX sends six bytes per
pose and receives only the lines to draw. Model, camera and light belong to
one VAPP launch. A new launch starts with the ship and the default view.

Add `"bus"` to `services` and `"VGPU"` to `devices` in `VAPP.JSON`. V-GPU is a
local device and works without the U toggle. Include `vgpu.inc` after
`vbus.inc`. Call it from the foreground with DI, IM 1, bank 0 and ROM 1.
Each call waits for a V-Bus reply. Reuse an unchanged frame locally.

## Draw a cube

Save this example as `CUBE.ASM` in the SDK directory. It draws one frame
with Fastline on the main screen. Press Space to return to OS V.

```asm
        org $c000
        di
        im 1
        call V_PRESENT
        ret nz
        ld a,VG_CUBE
        call VG_MODEL
        ret c

        xor a
        call Fastline.set_screen
        ld hl,$4000
        ld de,$4001
        ld bc,6143
        ld (hl),0
        ldir
        ld hl,$5800
        ld de,$5801
        ld bc,767
        ld (hl),71
        ldir

        ld hl,pose
        call VG_FRAME
        ret c
        ld a,c
        or a
        ret z
        ld b,c
draw_next:
        push bc
        ld e,(hl)
        inc hl
        ld d,(hl)
        inc hl
        ld c,(hl)
        inc hl
        ld b,(hl)
        inc hl
        push hl
        ld h,b
        ld l,c
        call Fastline.draw
        pop hl
        pop bc
        djnz draw_next
wait_space:
        ld a,$7f
        in a,($fe)
        bit 0,a
        jr nz,wait_space
        ret

pose:   db 20,38,10,128,96,60
        include "vbus.inc"
        include "vgpu.inc"
        include "fastline.inc"
```

Assemble with `sjasmplus --inc=. --raw=CUBE.BIN CUBE.ASM`. Copy the
SDK template to `CUBE`, give it a unique ID, and use
`"services":["bus"], "devices":["VGPU"]` in its manifest. Package with
`python3 pack.py CUBE CUBE.VAPP --bin CUBE.BIN`. The pose above produces
nine lines, or 36 reply bytes. See `RUN/MAIN.ASM` for double buffering.

## Commands and registers

At the VAPP gate use operation 8 with an ASCII command, a zero byte and
the binary body. All fields below are single bytes. Signed fields use
two's complement. `MODEL` and `BATCH` accept ASCII preset numbers.

| Command | SDK entry | Input | Reply |
| --- | --- | --- | --- |
| `VGPU MODEL n` | `VG_MODEL` | A = 0 ship, 1 crystal, 2 cube. No body | Empty |
| `VGPU LOAD` | `VG_LOAD` | HL points to a mesh, BC = byte count | Empty |
| `VGPU CAMERA` | `VG_CAMERA` | HL points to x, y, distance, focal, near | Empty |
| `VGPU LIGHT` | `VG_LIGHT` | HL points to dx, dy, dz, ambient | Empty |
| `VGPU FRAME` | `VG_FRAME` | HL points to rx, ry, rz, cx, cy, radius | Repeated x1, y1, x2, y2 |
| `VGPU LIT` | `VG_LIT` | Same pose as FRAME | Repeated x1, y1, x2, y2, brightness |
| `VGPU BATCH [n]` | `VG_BATCH` | A = VG_CURRENT or preset 0..2, C = 1..32, HL points to C consecutive six-byte poses | One line count byte and that many FRAME records per pose |

The raw FRAME or LIT reply has no header, count or terminator. The gate returns the
number of **bytes** in BC. The SDK's `VG_FRAME` and `VG_LIT` validate the
record size, line count and Y coordinates, then return the number of
**lines** in BC with B = 0 and HL = `V_DATA`. Check for zero before using
DJNZ. An entirely clipped model returns zero lines successfully. The three
built-ins have at most 24 edges. The general limit is 192 lines, or 768
bytes for FRAME and 960 for LIT.

### Prepare several poses in one call

With V-Bus 2.0.0-dev.19 or later, use BATCH for steering angles or
animation frames. The optional preset applies only to this call.
Omit it to use the current mesh. Both paths use the current camera.

    ld a,VG_SHIP
    ld c,2
    ld hl,turns
    call VG_BATCH
    ret c
    ; HL = V_DATA, BC = total reply bytes, including both count bytes.
    ret
    turns: db 15,0,-8,128,152,15, 15,0,8,128,152,15

Read each group in order. A fully clipped pose has a zero count byte.
The next count is 1 + 4 × count bytes from the current count. If any
radius is invalid or the reply would exceed 4096 bytes, the bridge
returns status 2 and no poses. Split large meshes into smaller batches.
Five poses always fit even at 192 lines per pose. For a cached packet
loaded into V_DATA, pass A = expected pose count and BC = byte length
to `VG_CHECK_BATCH`. It checks framing and Y coordinates, as does VG_BATCH.
See RUN/MAIN.ASM for a complete example using VMEM.

On success CF is clear and A = 0. Treat other registers as volatile.
On error CF is set and A holds the VAPP status. Status 2 indicates a bad
request or malformed reply. Invalid settings and uploads leave the previous
state intact. MODEL and LOAD replace only the mesh. Keep input at the start
of `V_DATA` or entirely outside that buffer. Read or copy the output before
any other gate call.

## Camera and lighting

X points right, Y up, Z toward the viewer. The host rotates about X,
then Y, then Z, like `GPU ROTATE`. A quarter turn is 64 units and a full
turn wraps at 256. The projection centre (cx, cy) uses unsigned screen
coordinates from the top left. The Y centre may lie below the screen.
The radius ranges from 8 to 60 pixels in the default view.

The camera looks down the negative Z axis. Its default bytes are
`0,0,128,123,8`. All five values use units of 1/32 of the model's bounding
radius. X and Y are signed offsets. Distance, focal length and near
distance each range from 1 to 255. Decrease distance to move closer.
Increase focal length to zoom. For a rotated point in these units the
projection is

```text
depth = distance - Z
screen_x = cx + radius * focal * (X - x) / (32 * depth)
screen_y = cy - radius * focal * (Y - y) / (32 * depth)
```

V-GPU clips edges to depth >= near and to x = 0..255, y = 0..191 before
division. Back-facing polygons contribute no lines. Shared edges and
coincident rounded segments appear once. Lines that shrink to a single
pixel disappear. This is a wireframe renderer. A front-facing edge on a
concave model can still show through a nearer face.

LIGHT sets a signed, nonzero direction **toward** the light in world
coordinates and an unsigned ambient level. The default is `-1,1,2,32`.
LIT uses diffuse shading from ambient to 255, taking the brighter of the
visible faces at a shared edge. A free wire always has brightness 255.
Brightness is a level from 0 to 255. The ZX chooses how to use it, for
example by drawing only edges at or above 96. When adapting the loop above,
advance HL past the fifth byte even for a skipped edge.

## Upload a mesh once

Start with the vertex count (2..64) and record count (1..96). Follow
with signed XYZ triples, then one record per face or free wire. A record
starts with the number of indices, followed by that many zero-based vertex
indices. Two indices make a free wire. Three to eight make a closed, planar,
strictly convex face. List its vertices counterclockwise as seen from outside.
The last point connects to the first automatically. Split concave faces into
convex parts before uploading. Keep the total at or below 192 unique edges.

V-GPU scales the farthest vertex to radius 32 in camera units. The pivot
stays at (0,0,0). This tetrahedron can replace the `VG_MODEL` call above.

```asm
        ld hl,tetra
        ld bc,tetra_end-tetra
        call VG_LOAD
        ret c
        jr ready
tetra:  db 4,4
        db -20,-14,0, 20,-14,0, 0,20,0, 0,0,-20
        db 3,0,1,2
        db 3,1,0,3
        db 3,2,1,3
        db 3,0,2,3
tetra_end:
ready:
```

You can also store the body as a binary asset. After a successful
`V_LOAD_ASSET` for the whole mesh, call `VG_LOAD` directly with the returned
HL and BC. The largest possible body is 1058 bytes.
