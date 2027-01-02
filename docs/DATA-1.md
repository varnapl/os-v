# V-Bus DATA/1 · Records for OS V programs

Available in the full V-Bus starting at 2.0.0-dev.8. A VAPP requests a named dataset and receives whole records in its 4096-byte transfer buffer. The Z80 can plot points, update a game or keep a subset in RAM. The host handles Python, network requests and JSON.

## Run a complete example

1. Get [wave.py](https://github.com/varnapl/os-v/blob/main/services/wave.py) and [WAVE.VAPP](https://github.com/varnapl/os-v/raw/main/vapp/WAVE.VAPP) from the SDK. The service runs locally with no internet dependency.
2. On the host, use **Usługi → Dodaj usługę**, inspect the file, then choose **Zainstaluj i włącz** for a trusted module. Enable Share. Put WAVE.VAPP in Share and start V-Bus.
3. On the ZX, run `NET`, then `VAPP WAVE`. Press U to grant the app access to the requested service for this launch, then Y. Space returns to OS V.
4. [The program](https://github.com/varnapl/os-v/blob/main/vapp/WAVE/MAIN.ASM) sends an amplitude of 75 pixels. The host returns 2048 points in two pages. Only the ZX writes pixels to the screen.

## Add a method

Start with wave.py. Keep the existing SERVICE descriptor and run(name, data) entry point. Add one top-level literal dictionary. Inspection does not import the file.

    VBUS_API = {'version': 1, 'methods': {
        'PATH': {'file':'PATH.BIN', 'schema':'XY01', 'input':1,
                 'row':2, 'limit':2048, 'origin':'LOCAL',
                 'description':'Amplitude in pixels. Unsigned x,y pairs.'}
    }}

* Declare 1–16 methods. Names match [A-Z][A-Z0-9_]{0,11}. Give each a unique, uppercase virtual filename with an extension accepted by SERVICE. The filename selects a branch in run. It is never a host path.
* A schema is four uppercase ASCII letters or digits starting with a letter. Document field widths, signedness, units, ordering, missing values and valid ranges. Assign a new code for an incompatible layout. Keep the old method available during migration.
* Input is an exact byte count from 0 to 4015. Row width is 1–4080 bytes. Limit is 1–65535 rows, up to 2 MiB in total. Origin is LOCAL or NET. Description is 1–96 printable ASCII characters. Reject out-of-range arguments before I/O.
* Return one file with contiguous binary records, e.g. the following pair. Use zero bytes for a successful empty set. Raise an error on upstream failure. The bridge adds page headers.

      return {'type':'files','entries':[{'name':'XY.BIN','size':len(raw)}]}, bytes(raw)

* Use fixed endpoints, bounded responses and timeouts below the worker's 12 s budget. Keep credentials and arbitrary paths out of requests, results and error messages. Read-only describes the method contract. Python plugins execute with host permissions in a subprocess. Review them before installation. Use a trusted network.

## Call from a VAPP

Add these fields to VAPP.JSON. Ask only for devices you use.

    "services":["bus"], "devices":["SVC.EARTH","SVC.ISS"]

Use the VAPP/1 foreground gate, operation 8, with DI, IM 1, bank 0 and ROM 1. Include vbus.inc after the entry code. VB_QUERY takes HL pointing to an uppercase zero-terminated command. VB_SEND also takes BC equal to the byte count following the terminator. Keep the source outside V_DATA. Replies overwrite V_DATA at $6016. On success CF=0, HL=V_DATA and BC=length. On error CF=1 and A holds the status. Treat other registers as volatile. The following strings are messages sent by code, not shell commands.

| Example | Reply |
| --- | --- |
| SVC.EARTH INFO | ASCII line VD1 EARTH READ, then one LF-separated line per method, sorted by name. Fields are name, schema, input, row, limit, origin and the remaining description. |
| SVC.EARTH START QUAKES | Empty acknowledgement. A successful START replaces the previous completed snapshot. Pass exactly the declared input bytes. |
| SVC.EARTH POLL | First page, or status 6 while the host works. Retry POLL after a delay with a deadline. |
| SVC.EARTH PAGE 1 | Next page. Zero-based decimal pages can be reread in any order. PAGE 0 equals POLL. |
| SVC.EARTH CANCEL | Release the snapshot. An already running host task may finish. |

One DATA/1 job per VAPP launch across all services. Process each page before the next gate call. The same approved service version must remain enabled. Changing apps invalidates the session. Requests and replies are limited to 4096 bytes including the command and terminator on requests. Existing RUN and READ remain available on file services. FULL programs which give up the resident gate cannot call DATA/1.

| Offset | Bytes | Meaning |
| --- | --- | --- |
| 0 | 3 | ASCII VD1 |
| 3 | 1 | 1 on the last page, otherwise 0 |
| 4 | 4 | ASCII schema |
| 8 | 2 | Bytes per row |
| 10 | 2 | Total rows |
| 12 | 2 | Index of the first row in this page |
| 14 | 2 | Number of rows here |
| 16 | variable | Complete records, no padding |

All integers are little-endian. Capacity is floor(4080 / row). Validate the schema, width, expected start, unchanged total, count, last flag and exact length before reading. An empty set has one final 16-byte page. See [the reference decoder](https://github.com/varnapl/os-v/blob/main/vbus_data.py).

| Status | Recovery |
| --- | --- |
| 1 | Session expired. Reopen the app. |
| 2 | Check method, arguments, input length and page index. |
| 3 | Check installation, INFO and whether a START was accepted for this device. |
| 4 | Check the manifest and active service version. Reopen and grant access with U. |
| 5 | Worker, network or record failure. Offer retry or offline data. |
| 6 | Busy. Retry the pending operation later. Do not send START again after acknowledgement. |

## Optional Z80 reader

Get the SDK from Services in the local control panel. Include `vdata.inc` once, after your code. It includes both lower-level gate files. The helper uses mutable storage in your application and reads one snapshot at a time. See `Wave/MAIN.ASM` for a complete example.

1. For `VD_START` set HL to the START string, BC to the input length and DE to a persistent descriptor. Use four schema bytes followed by words for row width and the maximum row count. Keep the descriptor outside V_DATA. Choose limits within the DATA/1 bounds.
2. Set HL to the POLL string and A to a retry budget of 1–255. Call `VD_WAIT`. The loop checks Space between retries. Local status 7 means cancel. Status 6 at return means the budget ran out. This budget counts attempts, with network time added per attempt.
3. On success, CF is clear. BC is the number of records, HL points to the first one and A is 1 on the final page. Handle BC=0 for an empty result. Check field values before drawing. The next call overwrites the buffer.
4. For more pages, set HL to the next PAGE command and call `VD_READ`. The helper validates the schema, width, record bounds, total, length, page order and final flag. It rejects skipped or repeated pages. For random access use VB_QUERY.
5. On completion or early exit after a successful START, set HL to the CANCEL command and call `VD_CANCEL`.

## Overlap drawing with the next request

The optional `vpipe.inc` includes `vdata.inc`. It uses existing DATA/1 operations. One input batch must fit in a single page. The caller chooses what to request next. No plugin runs on a speculative request from the gateway.

1. Begin with `VD_START` and a successful `VD_WAIT`. Immediately call `VD_STAGE` with DE pointing at application RAM and BC holding its capacity in bytes. Use disjoint storage above $7017, outside the stack, live code and variables. Leave room for the first address past the block without wrapping.
2. CF=1 and A=2 mean invalid range, insufficient room or a multi-page snapshot. CF=0 returns HL at the local copy, BC holding its row count. The copy contains only records. Check the count before using them, including the empty case.
3. Save the pointer and count if needed. Send the next `VD_START` before rendering the local batch. This replaces the completed snapshot on the host. Read the next result only when needed. Cancel the outstanding request on exit or a change of scene. The gate itself is synchronous. Plan the remaining calls between batches.
4. Keep VA1 access in the foreground with DI, IM 1, ROM 1 and bank 0. FLOW also maps bank 7 to stage records with interrupts disabled. It restores bank 0 before every gate call.

## Preload a repeating sequence

The default FLOW 1.1 sends `SVC.WAVE START LOOP` without an argument. The host supplies 1024 SF01 motion records, split across two pages of 1020 and 4 records. The Z80 checks the total, stages both pages at $E000–$EFFF in bank 7 above the shadow screen, then releases the job. The renderer computes each frame from four bytes and swaps screens 5 and 7 on the next interrupt. The loop needs no further network access.

Use `VD_STAGE_PAGE` immediately after a successful `VD_WAIT` or `VD_READ`. DE points at the destination of this page and BC is the remaining capacity there in bytes. Apply the same range and overlap rules as `VD_STAGE`. CF clear returns HL pointing to this copy and BC equal to the number of records on this page. CF set returns A=2. Check the expected total and final flag before consuming a sequence. Restore bank 0 before calling the gate again, even on failure.

For changing sources, assemble with `-DFLOW_STREAM`. This variant calls `SVC.WAVE START SURF` with a single input byte from 0 to 15. Each batch contains 64 records of four bytes. A record is two unsigned start indices into the 5x and 13x sine tables, followed by two signed Q5.3 row increments in phase units. For row j, add floor((j * increment + 4) / 8) times 205 or 197 respectively to the starting index and wrap at 256. The Z80 uses these coefficients to compute 30 columns across 18 rows. See `Flow/MAIN.ASM` and `Flow/tables.py`. Install the updated `Wave/wave.py` before running `VAPP FLOW`.

## Built-in datasets

Each request below has zero input. Times are unsigned Unix seconds UTC. Positions are signed latitude then longitude in millionths of a degree. Negative values mean south and west. Python struct formats specify the exact widths.

| Device · method | Schema | Format | Contents and limits |
| --- | --- | --- | --- |
| EARTH · QUAKES | EQ01 | <code>&lt;IiiihH</code> | Time, position, depth in metres, magnitude ×100 and reserved zero. Up to 12 strongest earthquakes from the USGS M2.5+ day feed, newest first on ties. |
| EARTH · STORMS | ST01 | <code>&lt;IiiHH</code> | Time, position, zero-based track number within this snapshot, wind in knots or 65535 if unavailable. NASA EONET tracks with ≥2 points, up to 12 × 512 fixes, oldest first within each track. |
| EARTH · VOLCANOES | VO01 | <code>&lt;Iii20s</code> | Latest time, position and uppercase ASCII title truncated or zero-padded to 20 bytes. Up to 12 NASA EONET open events. |
| EARTH · SOLAR | XR01 | <code>&lt;II</code> | Time and NOAA GOES 0.1–0.8 nm X-ray flux in nW/m², ascending, up to 6000 rows. Missing samples are omitted. |
| ISS · TRACK | ISS1 | <code>&lt;IiiII</code> | Time, position, altitude in metres, speed in km/h ×100. Ten estimated positions around the query time, including predictions. Shared with the ISS panel for up to 60 seconds. |
| WAVE · LOOP (SDK example) | SF01 | <code>&lt;BBbb</code> | Empty input. All 1024 records of a motion cycle. |
| WAVE · SURF (SDK example) | SF01 | <code>&lt;BBbb</code> | One batch index, 0–15. Returns 64 sets of drawing parameters. |
| WAVE · PATH (example) | XY01 | <code>&lt;BB</code> | One input byte, 0–75. Returns 2048 pairs of screen coordinates x (0–255), y (0–191). |

Use measured timestamps, especially for cached or discontinuous series. Data providers include [USGS](https://earthquake.usgs.gov/), [NASA EONET](https://eonet.gsfc.nasa.gov/), [NOAA SWPC](https://www.swpc.noaa.gov/) and [Where the ISS at?](https://wheretheiss.at/).
