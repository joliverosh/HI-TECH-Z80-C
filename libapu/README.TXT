LIBAPUZ and LIBAPUA - LIB9511 for the OLIVEROS boards (December 2026)

LIB9511 uses ports 42h/43h. On the Z80-Retro those are CTC channels 2 and 3.

  LIBAPUZ.LIB  ports 50h/51h  P1 bus: Z80-Retro, ZEPHYRUS, BOREAS, SPINA
  LIBAPUA.LIB  ports 18h/19h  Altos ACS8000, ALTOS RENATUS (U40)

  C PROG.C -LAPUZ -LF
  C PROG.C -LAPUA -LF

Include am9511.h and call apuchk() first. It returns 0 when the chip does
not answer. Without the chip every operation returns 0.

Only one program at a time may use the chip. It has a single stack, and
ZOS and MP/M can switch programs in the middle of an operation.

APUTEST.C checks the chip on the board.

To build: SUBMIT MAKELIB Z or SUBMIT MAKELIB A.
For another board, write APUx.INC and use SUBMIT MAKELIB x.

Changes from LIB9511:
  - the ports are in one file
  - apuchk() looks for the chip
  - after the first timeout, later operations do not wait
  - AM9511.OBJ is the last module, so a program that only converts a
    float to an integer links

The original text follows. Read LIBAPUZ or LIBAPUA for LIB9511.

LIB9511 is the Am9511A math library for Hi-Tech Z80 C on the RC2014 APU Module.

The library replaces the float kernel and functions that the Am9511A APU calculates.

Link LIB9511.LIB before LIBF.LIB.
LINQ then takes the Am9511A module functions and leaves the rest of LIBF in the program.

## Build

Log on to the drive that holds these sources.
Submit MAKELIB.SUB.
The submit file runs ZAS on each .AS file and then builds LIB9511.LIB with LIBR.

A host with the Hi-Tech cross tools can run make in this directory.
The MAKEFILE calls zas and libr.

## Use

Include math.h for the standard names.
Include am9511.h for pi, log2, exp2, and exp10.
The header am9511.h includes math.h.
On the RC2014, pass -II: when AM9511.H is on drive I:.

A program that stays under 128 records can link from the C command.

C -V -IH: -II: PROG.C LIB9511.LIB LIBF.LIB

Name LIB9511.LIB first and LIBF.LIB second.
The driver adds LIBC.LIB.
The product is a COM file on the logged drive.

A longer program (over 128 records) needs three steps.
C -C writes the object and does not link.
Write the LINQ response with a line feed only.
The CCP folds a typed line to upper case and would change -Ptext=0,data,bss.

-Z -Ptext=0,data,bss -OPROG.OBJ CRTCPM.OBJ PROG.OBJ LIB9511.LIB LIBF.LIB LIBC.LIB

OBJTOHEX -B100H PROG.OBJ PROG.COM

The ports are in APU.INC, copied from APUZ.INC or APUA.INC.
Overflow, underflow, divide by zero, and a domain error return 0.
The chip truncates a float toward zero when it converts to a long.
A magnitude that does not fit in a signed long returns 0.
floor and ceil use the exponent field, so a large value stays correct.
