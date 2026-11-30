// Find all n < LIMIT with n^(q^2) = +-1 mod q^5 for q in {2,3,5,7,11,13,17,19}; print them (primality checked separately).
#include <cstdio>
#include <cstdint>
#include <vector>
#include <algorithm>
typedef unsigned __int128 u128; typedef uint64_t u64;
static u64 pw(u64 b,u64 e,u64 m){u128 r=1,x=b%m;while(e){if(e&1)r=r*x%m;x=x*x%m;e>>=1;}return (u64)r;}
static std::vector<u64> allowed(u64 q){u64 m=1;for(int i=0;i<5;i++)m*=q;std::vector<u64> s;for(u64 x=0;x<m;x++){u64 v=pw(x,q*q,m);if(v==1||v==m-1)s.push_back(x);}return s;}
static u64 inv(u64 a,u64 m){ // m prime power, a coprime
  long long t=0,nt=1; long long r=m,nr=a%m; while(nr){long long qq=r/nr; long long tmp=t-qq*nt;t=nt;nt=tmp; tmp=r-qq*nr;r=nr;nr=tmp;} if(t<0)t+=m; return t;}
int main(){
  u128 LIMIT=(u128)109*(u128)1000000000000000000ULL; // 1.09e20 (claimed a(8)=1.088e20)
  u64 base[5]={2,3,5,7,11};
  std::vector<u128> L={0}; u128 M=1;
  for(int i=0;i<5;i++){u64 q=base[i]; u64 m=1;for(int k=0;k<5;k++)m*=q; auto S=allowed(q);
    std::vector<u128> N; N.reserve(L.size()*S.size()); u64 im=inv((u64)(M%m),m);
    for(u128 x:L){u64 xm=(u64)(x%m); for(u64 s:S){u64 t=(u64)((u128)((s+m-xm)%m)*im%m); N.push_back(x+M*t);} }
    L.swap(N); M*=m; fprintf(stderr,"q=%llu residues %zu\n",(unsigned long long)q,L.size());}
  std::sort(L.begin(),L.end());
  u64 fq[3]={13,17,19}; std::vector<std::vector<char>> bm(3); u64 fm[3];
  for(int i=0;i<3;i++){u64 m=1;for(int k=0;k<5;k++)m*=fq[i]; fm[i]=m; bm[i].assign(m,0); for(u64 s:allowed(fq[i])) bm[i][s]=1;}
  for(u128 k=0;;k++){ bool done=false; for(u128 r:L){ u128 n=k*M+r; if(n>LIMIT){done=true;break;} if(n<2) continue;
      if(bm[0][(u64)(n%fm[0])]&&bm[1][(u64)(n%fm[1])]&&bm[2][(u64)(n%fm[2])]){ u64 hi=(u64)(n/1000000000000000000ULL), lo=(u64)(n%1000000000000000000ULL); if(hi) printf("%llu%018llu\n",(unsigned long long)hi,(unsigned long long)lo); else printf("%llu\n",(unsigned long long)lo); fflush(stdout);} }
    if(done)break; }
  fprintf(stderr,"done\n");
}
