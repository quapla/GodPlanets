#!/usr/bin/env python3
"""What GodPlanets changes in the VPA64 sources: nothing since 4.1.84, which has G18 and the font Little Character itself, used for the port (tools/mkconfig.py) and for VPA64 itself.
  python3 tools/vpa64_fixes.py SOURCE_OF_VPA64 TARGET     copies the sources and applies the corrections
Numbers: documentation/ORIGINAL_BUGS.md"""
import os,shutil,sys
FIX={
}
def apply(name,s,enc='latin1'):
    for a,b in FIX.get(name,[]):
        assert s.count(a)==1,(name,a,s.count(a)); s=s.replace(a,b)
    return s
if __name__=='__main__':
    src,dst=sys.argv[1:3]; shutil.copytree(src,dst); v=os.path.join(dst,'src','vpa')
    for n in FIX:
        p=os.path.join(v,n); b=open(p,'rb').read().decode('latin1'); open(p,'wb').write(apply(n,b).encode('latin1'))
