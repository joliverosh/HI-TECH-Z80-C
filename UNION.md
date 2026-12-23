# HI-TECH Z80 C 3.09-22U

This branch is an unofficial union. The official releases are at
https://github.com/agn453/HI-TECH-Z80-C

It joins:

- V3.09-22 by Tony Nicholson (agn453)
- the repaired library of V3.09-21a by Phillip Stevens (feilipu), listed in [LIBRARY-REPAIRS.md](LIBRARY-REPAIRS.md)

and adds:

- **ftol**: a cast from float to an integer truncates, as C requires. It used to round.
- **ZAS.COM**: decimal constants (`DEFF`) are exact. Source and patcher in `zas/`.
- **mktime()**: split in three functions, because OPTIM ran out of memory.
- **libapu/**: LIB9511 for other I/O ports, with `apuchk()` to look for the chip.

## Use

Take the files in `dist/`. `htc-bin.lbr`, `z280bin.lbr` and `z280dist/` are those of V3.09-22 and do not have these changes.

To rebuild the libraries, put the contents of `dist/` on A: together with the sources and the headers, and copy `C309-22.COM` to `C.COM`:

- LIBC.LIB: sources from `stdio/`, `gen/` and `cpm/` (use `gen/CSV.AS`), then `SUBMIT BLDC`
- LIBF.LIB: sources from `float/`, then `SUBMIT BLDF`

## Results

Run on ZOS 1.0.6 (a CP/M compatible system) in a Z80 emulator.

| Test | V3.09-21a | V3.09-22 | V3.09-22U |
|---|---|---|---|
| `test/REP.C`, 28 checks | 28 | 13 (no `labs`) | 28 |
| `test/FTOLTEST.C` | 10 errors | 10 errors | 0 errors |
| Exact `DEFF` constants, of 9325 | 2348 | 2348 | 9325 |
| `pow(2,10)` | 1023.9985 | 1023.9999 | 1024.0000 |

Mean error in units of the last place (`test/PREC.C`):

| | sin | cos | tan | atan | exp | log | pow | asin | acos |
|---|---|---|---|---|---|---|---|---|---|
| V3.09-21a | 21.6 | 18.8 | 44.8 | 3.5 | 5.8 | 1.1 | 6.2 | 2.3 | 8.2 |
| V3.09-22 | 21.6 | 18.8 | 44.8 | 3.5 | 1.1 | 1.6 | 2.0 | 2.3 | 4.2 |
| V3.09-22U | 9.1 | 16.0 | 30.1 | 1.1 | 1.1 | 1.5 | 1.6 | 0.8 | 1.5 |

Not tested yet: real hardware, MP/M, and a real Am9511A.

A program that relied on the rounding must add 0.5 before the cast.

José Luis Oliveros, December 2026. Prepared with help from Claude, an AI assistant.
