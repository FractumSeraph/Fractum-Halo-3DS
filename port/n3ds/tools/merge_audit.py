"""merge_audit.py <old snapshot> <tree before the merge> <new snapshot>: run in the repo after a merge of fork-snapshot.

Lists the lines that this port adds to (+) or removes from (-) the fork's shared files now and did not before the
merge: each should be meant. A line the merge doubled, or the fork's that it lost, shows here."""
import collections
import subprocess
import sys

g=lambda *a:subprocess.run(['git',*a],capture_output=True).stdout.decode('utf-8','replace')
def d(a,b):
    r={};f=None
    for l in g('diff','-U0','--no-renames',a,*([b] if b else []),'--','source','port/linux','port/common').splitlines():
        if l.startswith('+++ ') : f=(l[6:] if l[4]!='/' else f).split('/')[-1]; continue
        if l.startswith('--- '): f=l[6:].split('/')[-1] if l[4]!='/' else ''; continue
        if l[:1] in '+-' and l[1:].strip(): r.setdefault(f,(collections.Counter(),collections.Counter()))[l[0]=='-'][' '.join(l[1:].split())]+=1
    return r
old,new=d(sys.argv[1],sys.argv[2]),d(sys.argv[3],None)
n=0
for f in sorted(new):
    oa,ob=old.get(f,(collections.Counter(),)*2); a,b=new[f]
    for s,x,y in(('+',a,oa),('-',b,ob)):
        for l,c in (x-y).items():
            n+=1; print(f,s,c if c>1 else '',l[:210])
print(n)
