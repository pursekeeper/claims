import csv, sys
from collections import defaultdict
v=defaultdict(dict)
for r in csv.DictReader(open(sys.argv[1], encoding='utf-8', newline='')):
    if r['Parameter_ID'] in ('GB147','GB155','GB302'): v[r['Language_ID']][r['Parameter_ID']]=r['Value']
def t(a,b):
    keep=[l for l,d in v.items() if d.get(a) in ('0','1') and d.get(b) in ('0','1')]
    return len(keep),[sum(1 for l in keep if v[l][a]==x and v[l][b]==y) for x in '01' for y in '01']
print('A',t('GB147','GB155')); print('B',t('GB302','GB155'))
