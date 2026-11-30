import sys, random
def mr(n, k=40):
    if n < 2: return False
    for p in (2,3,5,7,11,13,17,19,23,29,31,37):
        if n % p == 0: return n == p
    d, s = n-1, 0
    while d % 2 == 0: d//=2; s+=1
    bases = [2,3,5,7,11,13,17,19,23,29,31,37,41] + [random.randrange(2, n-1) for _ in range(k)]
    for a in bases:
        x = pow(a, d, n)
        if x in (1, n-1): continue
        for _ in range(s-1):
            x = x*x % n
            if x == n-1: break
        else: return False
    return True
P=[2,3,5,7,11,13,17,19]
for line in open(sys.argv[1]):
    n=int(line); ok=all(pow(n,q*q,q**5) in (1,q**5-1) for q in P)
    print(n, 'cond', ok, 'prime' if mr(n) else 'composite')
