// Same DP as d.cpp, open-addressing hash table. a(n) = #derangements of [n] avoiding 1234.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
struct T{ std::vector<uint64_t> k,v; uint64_t m; size_t cnt=0;
  void init(size_t cap){ size_t c=1; while(c<cap*2) c<<=1; k.assign(c,~0ULL); v.assign(c,0); m=c-1; cnt=0; }
  inline void add(uint64_t key,uint64_t val){ uint64_t h=(key*0x9E3779B97F4A7C15ULL)>>17; for(;;h++){ h&=m; if(k[h]==key){v[h]+=val;return;} if(k[h]==~0ULL){k[h]=key;v[h]=val;cnt++;return;} } } };
int main(int argc,char**argv){
  int n=atoi(argv[1]);
  // expected peak states ~ 1.6e6 * 2.15^(n-19)
  double est=1.7e6; for(int i=19;i<n;i++) est*=2.2; if(n<19) est=2e6;
  T cur,nxt; cur.init(16); cur.add(0,1);
  for(int pos=1;pos<=n;pos++){
    size_t cap=cur.cnt*(size_t)(n-pos+1)+16; if(cap>est) cap=(size_t)est;
    nxt.init(cap);
    for(size_t i=0;i<cur.k.size();i++){ uint64_t key=cur.k[i]; if(key==~0ULL) continue; uint64_t cnt=cur.v[i];
      uint32_t mask=key&((1u<<25)-1); int nt=(key>>25)&3; int t[3]={(int)((key>>27)&31),(int)((key>>32)&31),(int)((key>>37)&31)};
      for(int v=1;v<=n;v++){
        if(mask>>(v-1)&1) continue; if(v==pos) continue;
        int k=0; while(k<nt && t[k]<=v) k++;
        int tt[3]={t[0],t[1],t[2]}; int nn=nt;
        if(k==nt){ if(k==3) continue; tt[k]=v+1; nn++; } else tt[k]=v+1;
        uint32_t nm=mask|(1u<<(v-1));
        uint64_t nk=nm|((uint64_t)nn<<25);
        for(int j=0;j<nn;j++){int u=tt[j]; while(u<=n && (nm>>(u-1)&1)) u++; nk|=(uint64_t)u<<(27+5*j);}
        if(nxt.cnt*10 > (nxt.m+1)*7){ fprintf(stderr,"table full at pos %d\n",pos); return 2; }
        nxt.add(nk,cnt);
      }
    }
    std::swap(cur,nxt); std::vector<uint64_t>().swap(nxt.k); std::vector<uint64_t>().swap(nxt.v);
    fprintf(stderr,"pos %d states %zu\n",pos,cur.cnt);
  }
  unsigned __int128 s=0; for(size_t i=0;i<cur.k.size();i++) if(cur.k[i]!=~0ULL) s+=cur.v[i];
  printf("%d %llu\n",n,(unsigned long long)s);
}
