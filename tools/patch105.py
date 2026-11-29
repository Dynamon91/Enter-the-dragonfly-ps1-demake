"""Exact executable patches for the two recovered legacy overlays."""
import hashlib,struct
# SHA256 of the complete original PS-X EXE, address, displaced pair, vector.
PATCHES={b'ETD_POOL.EXE;1':('1c245f684d4bbbfe7a9411be9226a19cad1b0c13d4754748d19d2b3fb0e55abe',0x80013f58,0x8fc10104,0x801e0018),b'ETD_NINJ.EXE;1':('e829bdaf93ce6ab1ae3b5ceee32ec8defb55af830a8a75aec47197d69cb2a85a',0x80014264,0x8fc100fc,0x801e0020)}
def patch(name,exe):
    sha,addr,old,vector=PATCHES[name]
    if hashlib.sha256(exe).hexdigest()!=sha:raise ValueError('unrecognized overlay: '+repr(name))
    off=2048+addr-0x80010000
    if struct.unpack_from('<II',exe,off)!=(old,0):raise ValueError('unexpected hook instructions')
    result=bytearray(exe);struct.pack_into('<I',result,off,0x08000000|((vector>>2)&0x3ffffff));return result
