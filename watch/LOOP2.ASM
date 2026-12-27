; Same writes and final flags. Zero A once before the loop.
LD HL,$9000
LD B,0
XOR A
FILL: INC HL
LD (HL),A
DJNZ FILL
RET
