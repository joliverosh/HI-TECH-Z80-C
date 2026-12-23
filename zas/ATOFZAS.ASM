; ATOFZAS - new atof() for the HI-TECH assembler ZAS.COM (DEFF constants).
; Replaces the C function at 623Bh-6471h of the ZAS.COM in the V3.09-21 and
; V3.09-22 distributions. The old one lost up to 5 units of the last place.
; This one keeps 64 bits and rounds to nearest.
;   double atof(char *s)   s on the stack, result in HLDE. IX and IY are kept.
; OLIVEROS 2026. MIT License.
; Build: sjasmplus --raw=ATOFZAS.BIN ATOFZAS.ASM    then ZASFIX.PY

        ORG     623Bh
atof:   ld      hl,2
        add     hl,sp
        ld      e,(hl)
        inc     hl
        ld      d,(hl)
        ld      hl,MA
        ld      b,WEND-MA
        xor     a
clr:    ld      (hl),a
        inc     hl
        djnz    clr
        ex      de,hl
skip:   call    next
        cp      ' '
        jr      z,skip
        cp      9
        jr      z,skip
        cp      '-'
        jr      nz,plus
        ld      (SG),a
        jr      sgn
plus:   cp      '+'
        jr      nz,num
sgn:    call    next
; ---- digits: M = integer, D = decimal exponent
num:    cp      '.'
        jr      nz,dig
        ld      (PT),a
        jr      sgn
dig:    sub     '0'
        cp      10
        jr      nc,expo
        push    hl
        ld      c,a
        ld      a,(MA+7)
        cp      19h             ; room for one more digit?
        ld      hl,DEX
        ld      a,(PT)
        jr      nc,full
        or      a
        jr      z,dig1
        dec     (hl)
dig1:   call    mul10
        jr      dig2
full:   or      a
        jr      nz,dig2
        inc     (hl)
dig2:   pop     hl
        jr      sgn
; ---- exponent
expo:   and     0DFh
        cp      'E'-'0'
        jr      nz,scale
        call    next
        ld      b,a             ; B = sign
        cp      '-'
        jr      z,ex0
        cp      '+'
        jr      nz,ex2
ex0:    ld      c,0
ex1:    call    next
        jr      ex3
ex2:    ld      c,0
ex3:    sub     '0'
        cp      10
        jr      nc,ex5
        ld      e,a
        ld      a,c
        cp      10              ; keep it below 100
        jr      nc,ex1
        add     a,a
        add     a,a
        add     a,c
        add     a,a
        add     a,e
        ld      c,a
        jr      ex1
ex5:    ld      a,b
        cp      '-'
        ld      a,c
        jr      nz,ex6
        neg
ex6:    ld      hl,DEX
        add     a,(hl)
        ld      (hl),a
; ---- value = 0.M * 2^X
scale:  ld      hl,64
        ld      (X),hl
        ld      hl,MA
        ld      b,8
        xor     a
zero:   or      (hl)
        inc     hl
        djnz    zero
        jp      z,retz
sc1:    call    norm
        ld      hl,DEX
        ld      a,(hl)
        or      a
        jr      z,round
        jp      m,sc3
        dec     (hl)
        ld      b,4             ; room for the product
sc2:    ld      hl,(X)
        inc     hl
        ld      (X),hl
        ld      hl,MA+7
        ld      c,8
        or      a
mshr:    rr      (hl)
        dec     hl
        dec     c
        jr      nz,mshr
        djnz    sc2
        call    mul10           ; C = 0 here
        jr      sc1
sc3:    inc     (hl)
        ld      b,64            ; M = M / 10
        xor     a
div1:   call    mshl
        rla
        cp      10
        jr      c,div2
        sub     10
        ld      hl,MA
        inc     (hl)
div2:   djnz    div1
        jr      sc1
; ---- round to 24 bits. The scaling error is far below 2^-48
round:  ld      hl,MA+1
        ld      bc,0701h
        call    addc            ; absorb the truncation
        ld      hl,(MA+2)
        ld      a,h
        or      l
        jr      nz,rnd1
        ld      hl,(MA+4)        ; a tie goes to the even value
        ld      a,l
        cp      80h
        jr      nz,rnd1
        bit     0,h
        jr      z,pack
rnd1:   ld      hl,MA+4
        ld      bc,0480h
        call    addc
pack:   ld      de,(X)
        ld      hl,64
        add     hl,de
        ld      a,h
        or      a
        jp      m,retz          ; too small
        jr      nz,huge
        ld      a,l
        or      a
        jp      z,retz
        jp      m,huge
        ld      de,(MA+5)
        ld      hl,(MA+7)
        jr      sign
huge:   ld      de,0FFFFh
        ld      l,e
        ld      a,7Fh
sign:   ld      h,a
        ld      a,(SG)
        or      a
        ret     z
        set     7,h
        ret
retz:   ld      hl,0
        ld      d,h
        ld      e,l
        ret
; ---- add C to the B bytes at HL; a carry out leaves 800000h and X + 1
addc:   ld      a,(hl)
        add     a,c
        ld      (hl),a
        ret     nc
        ld      c,1
        inc     hl
        djnz    addc
        ld      a,80h
        ld      (MA+7),a
incx:   ld      hl,(X)
        inc     hl
        ld      (X),hl
        ret
norm:   ld      a,(MA+7)
        rla
        ret     c
        call    mshl
        ld      hl,(X)
        dec     hl
        ld      (X),hl
        jr      norm
mshl:    ld      hl,MA
        ld      c,8
        or      a
shl1:   rl      (hl)
        inc     hl
        dec     c
        jr      nz,shl1
        ret
; ---- M = M * 10 + C
mul10:  ld      hl,MA
        ld      b,8
mul1:   push    hl
        ld      e,(hl)
        ld      d,0
        ld      h,d
        ld      l,e
        add     hl,hl
        add     hl,hl
        add     hl,de
        add     hl,hl
        ld      e,c
        add     hl,de
        ld      a,l
        ld      c,h
        pop     hl
        ld      (hl),a
        inc     hl
        djnz    mul1
        ret
next:   ld      a,(hl)
        inc     hl
        ret
MA:      ds      8
X:      ds      2
DEX:      ds      1
SG:     ds      1
PT:     ds      1
WEND:
        ASSERT  $ <= 6472h
        ds      6472h-$
