import csv, sys
from collections import defaultdict
ej=defaultdict(bool); ng=defaultdict(bool); glot={}
for r in csv.DictReader(open(sys.argv[1], encoding='utf-8', newline='')):
    i=int(r['InventoryID']); glot[i]=r['Glottocode']
    ej[i]; ng[i]
    if r['Marginal']=='TRUE': continue
    if r['raisedLarynxEjective']=='+': ej[i]=True
    if r['Phoneme']=='ŋ': ng[i]=True
def table(ids):
    c=[sum(1 for i in ids if ej[i]==a and ng[i]==b) for a,b in ((1,1),(1,0),(0,1),(0,0))]
    return c
ids=sorted(glot); print('inventories',len(ids),'A',table(ids))
first={}
for i in ids:
    g=glot[i]
    if g=='NA': continue
    if g not in first: first[g]=i
print('languages',len(first),'B',table(list(first.values())), 'NA glotto inventories', sum(1 for i in ids if glot[i]=='NA'))
