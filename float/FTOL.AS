;	ftol - convert floating to long, by using lower bits can also
;	be used to convert from float to int or char
;
;	The value is truncated towards zero, as C requires. The shift is
;	done on the magnitude and the sign is applied afterwards.

	psect	text
	global	ftol
	global	alrsh, allsh

ftol:
	ld	a,h		;get exponent
	and	7fh		;mask sign off
	sub	64+24		;remove offset
	ld	b,a		;save shift count
	push	hl		;save sign
	ld	h,0		;HLDE is now the 24 bit mantissa
	bit	7,b		;test sign of count
	jr	nz,1f
	call	allsh		;shift it left
	jr	2f
1:
	xor	a
	sub	b		;make +ve
	ld	b,a		;put back in b
	call	alrsh		;shift right, the fraction is lost
2:
	pop	bc		;get sign
	bit	7,b
	ret	z
	xor	a		;negate the result
	sub	e
	ld	e,a
	ld	a,0
	sbc	a,d
	ld	d,a
	ld	a,0
	sbc	a,l
	ld	l,a
	ld	a,0
	sbc	a,h
	ld	h,a
	ret
