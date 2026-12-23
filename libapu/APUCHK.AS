;	apuchk - look for the Am9511A.
;
;	int apuchk(void)
;	Returns 1 when the chip answers and 0 when it does not.
;	Call it before the first float operation. Without the chip every
;	operation of this library returns 0.
;	Most buses read FFh when nothing answers. An idle chip never holds
;	that value, because SIGN and ZERO are not set together.
;	The test pushes pi with PUPI and compares the four bytes.
;
;	OLIVEROS 2026. MIT License, as the rest of the library.

	global	_apuchk, apwait, apunone

	psect	text

*Include APU.INC
OP_PI	equ	1ah

_apuchk:
	xor	a
	ld	(apunone),a
	in	a,(APUCMD)
	inc	a
	jr	z,anone
	call	apwait
	jr	c,anone
	ld	a,OP_PI
	out	(APUCMD),a
	call	apwait
	jr	c,anone
	in	a,(APUDAT)
	ld	h,a
	in	a,(APUDAT)
	ld	l,a
	in	a,(APUDAT)
	ld	d,a
	in	a,(APUDAT)
	cp	0dah
	jr	nz,anone
	ld	a,d
	cp	0fh
	jr	nz,anone
	ld	de,02c9h
	or	a
	sbc	hl,de
	jr	nz,anone
	inc	hl
	ret
anone:
	ld	a,1
	ld	(apunone),a
	ld	hl,0
	ret
