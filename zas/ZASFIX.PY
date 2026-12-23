"""ZASFIX - put the new atof() into the ZAS.COM of HI-TECH C V3.09-21 / V3.09-22.
   python3 ZASFIX.PY ZAS.COM ZASNEW.COM"""
import sys, hashlib
z = bytearray(open(sys.argv[1], 'rb').read())
a = open(__file__.replace('ZASFIX.PY', 'ATOFZAS.BIN'), 'rb').read()
o = 0x623B - 0x100
if hashlib.md5(z[o:o + len(a)]).hexdigest() != '6845b8d22e9b73233514a94e76be9276':
    sys.exit('This ZAS.COM is a different version. Nothing written.')
z[o:o + len(a)] = a
open(sys.argv[2], 'wb').write(z)
print('done')
