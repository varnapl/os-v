# VMEM for VAPP/1

VMEM gives a running Spectrum application 1 MiB of banked scratch memory
and a separate 64 KiB resource cache on the V-Bus host. Each launch starts
with zero-filled banks and an empty cache. To keep a track across launches,
use a VAPP save or the DISK device.

Add `"bus"` to `services` and `"VMEM"` to `devices` in `VAPP.JSON`. VMEM
works with external access locked. Each call is synchronous. Transfer data
between scenes and keep the active scene in ZX RAM. Reading a virtual page
returns bytes in `V_DATA` and leaves Spectrum bank selection unchanged.

## Store and retrieve a track

This sjasmplus example puts four bytes into the cache, pins the entry,
then copies the retrieved bytes to application RAM. It checks the reply
length before copying.

```asm
        org $c000
        di
        call V_PRESENT
        ret nz
        ld hl,name
        ld de,track
        ld bc,4
        call VM_PUT
        ret c
        ld hl,pin_command
        call VB_QUERY
        ret c
        ld hl,name
        call VM_GET
        ret c
        ld a,b
        or a
        ret nz
        ld a,c
        cp 4
        ret nz
        ld de,$8000
        ldir
        ret
name:   db "TRACK",0
track:  db 3,0,255,1
pin_command: db "VMEM PIN TRACK",0
        include "vbus.inc"
        include "vmem.inc"
```

Include `vmem.inc` after `vbus.inc`. If using `vdata.inc` or `vpipe.inc`,
those already include `vbus.inc`. Follow the VAPP foreground calling
convention with DI, IM 1, ROM 1 and bank 0. Keep input strings and source
buffers outside `V_DATA`. Supply a readable contiguous range for each write.

| Routine | Inputs | Successful reply |
|---|---|---|
| `VM_PUT` | HL points to a zero-terminated name, DE points to bytes, BC gives their count | Empty |
| `VM_GET` | HL points to a zero-terminated name | Entire entry, up to 4096 bytes |
| `VM_SETPAGE` | A selects a bank, C selects a page, HL points to 2048 bytes | Empty |
| `VM_PAGE` | A selects a bank, C selects a page | Exactly 2048 bytes |

On success CF is clear, A is zero, HL points to `V_DATA`, and BC holds
the reply length. Other registers are volatile. The next gate call reuses
the buffer. On failure CF is set and A holds the status. Ignore the buffer.

## Banks and pages

Banks run from 0 to 63. Each bank holds 16384 bytes at offsets 0 to 16383.
Pages run from 0 to 7, each starting at `page * 2048`. A byte range may
cross a page boundary. Every request must stay inside one bank.

| Header | Effect |
|---|---|
| `VMEM READ bank offset size` | Return exactly 1 to 4096 bytes. |
| `VMEM WRITE bank offset` | Copy the nonempty binary body into the bank. |
| `VMEM PAGE bank page` | Return one page. |
| `VMEM SETPAGE bank page` | Replace one page with exactly 2048 body bytes. |
| `VMEM ZERO bank` | Clear the entire bank. Cached snapshots survive. |

To cache a full 4096-byte resource, write two adjacent pages and take
a snapshot. Here the source is the first 4096 bytes of the ZX display.
The last call returns the complete snapshot in `V_DATA`.

```asm
        org $c000
        di
        call V_PRESENT
        ret nz
        ld a,2
        ld c,0
        ld hl,$4000
        call VM_SETPAGE
        ret c
        ld a,2
        ld c,1
        ld hl,$4800
        call VM_SETPAGE
        ret c
        ld hl,snapshot
        call VB_QUERY
        ret c
        ld hl,tiles
        call VM_GET
        ret
snapshot: db "VMEM CACHE TILES 2 0 4096",0
tiles:    db "TILES",0
        include "vbus.inc"
        include "vmem.inc"
```

## Named resources

Use 1 to 32 ASCII characters matching `[A-Z0-9_][A-Z0-9_.-]{0,31}`.
Names identify entries within this launch. The cache holds up to 64 entries
and 65536 payload bytes in total. Each successful PUT, CACHE or GET makes
that entry the most recently used. New data evicts the least recently used
unpinned entries until both limits are met. If the data cannot fit, all
entries, pins and their order remain unchanged.

| Header | Effect |
|---|---|
| `VMEM PUT name` | Create or replace an entry with a nonempty binary body. |
| `VMEM CACHE name bank offset size` | Snapshot 1 to 16384 bytes from a bank. Later bank writes leave this copy intact. |
| `VMEM GET name` | Return the entire entry if it fits in 4096 bytes. Larger entries give status 2. |
| `VMEM GET name offset size` | Return exactly 1 to 4096 bytes within the entry. |
| `VMEM STAT name` | Return a little-endian 16-bit byte count followed by a pin byte, 0 or 1. |
| `VMEM PIN name` | Protect an entry from automatic eviction. Replacing the entry preserves its pin. |
| `VMEM UNPIN name` | Allow automatic eviction again. PIN and UNPIN are idempotent. |
| `VMEM DROP name` | Explicitly remove the entry and its pin. |

For example, after `VMEM CACHE MAP 0 0 6912`, fetch a complete Spectrum
screen with `VMEM GET MAP 0 4096` and `VMEM GET MAP 4096 2816`.
Copy each result out of `V_DATA` before making the next call.

## Wire format and status

Use VA1 operation 8 with an uppercase ASCII header, one zero byte, then
the optional body. Separate words with one space. Numbers are unsigned
decimal with optional leading zeros. Only WRITE, SETPAGE and PUT accept
bodies. Mutating commands return an empty reply. A failed operation
leaves the previous data intact.

The header limit is 80 characters. The complete request fits in 4096
bytes, so `VMEM PUT TRACK` allows 4081 bytes after the zero. A reply
can contain up to 4096 data bytes. Use `VB_QUERY` for header-only commands
and `VB_SEND` for a contiguous header, zero and body. For `VB_SEND`, BC
counts only the body.

`VMEM INFO` returns 24 bytes. All integers are little-endian.

| Byte offset | Type | Field |
|---|---|---|
| 0 | 4 bytes | ASCII `VM1` followed by zero |
| 4, 6, 8 | Three 16-bit words | Bank count, bank bytes, page bytes |
| 10 | 16-bit word | Maximum cache entry count |
| 12, 16 | Two 32-bit words | Cache payload capacity and used bytes |
| 20, 22 | Two 16-bit words | Current entry count and pinned count |

Status 2 means invalid syntax, length or range. Status 3 means the named
resource is absent. Status 5 means the cache cannot admit the data with
the current pins. The gate can also return 1 for an expired launch, 4 for
an undeclared device and 255 for a transport failure. After a transport
failure, read back the affected range to check whether a write arrived.
