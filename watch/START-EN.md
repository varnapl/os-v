# OS V · WATCH

Enable the sample files and Share in V-Bus before starting the bridge. Boot the ZX from that bridge. Enter NET, DIR, then TRACE WATCH V.ASM. The display shows cumulative instruction times for the four most expensive addresses. Space returns to the terminal.

## Try a change

1. Extract this archive. Add LOOP.ASM and LOOP2.ASM in the Files panel. Use the actual names if the bridge added a suffix.
2. Enter TRACE WATCH LOOP.ASM. Press O to compare available rewrites and S to save a faster copy to DIR. Space returns to OS V.
3. Compare TRACE WATCH FAST_1.ASM and TRACE WATCH LOOP2.ASM. Use the filenames shown on screen. To follow edits live, save to the original file in Share. Uploading the same name again creates another file.
4. LAB BUILD LOOP2.ASM creates a BIN, a TAP and a TXT symbol list. LAB HISTORY lists up to 12 builds from this session. LAB RESTORE 1 makes a new copy of the source. Download results before stopping V-Bus.

## Why the times differ

The loop writes zero to 256 bytes at $9001–$9100. DJNZ decrements B from zero to 255 on the first pass.

| Version | Bank 0 | Bank 1 |
|---|---:|---:|
| LOOP.ASM | 9494 T | 13004 T |
| Copy proposed with O | 7702 T | 10356 T |
| LOOP2.ASM | 6682 T | 9054 T |

Replacing LD A,0 and OR A with XOR A saves seven T-states per pass in bank 0. LOOP2.ASM moves XOR A outside the loop. INC HL, LD (HL),A and DJNZ preserve A.

These are UK Spectrum 128K simulator results for code at $C000, starting at T-state 14361 in a 70908 T-state frame. Four input states were checked. Test timing-sensitive effects in their intended context.

See https://spectrumv.pl/lab/#watch for the guide.
