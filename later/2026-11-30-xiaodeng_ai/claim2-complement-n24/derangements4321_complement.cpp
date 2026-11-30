// 錯排1234.cpp 的省記憶體版：同一個 DP、同一個狀態編碼，a(n) = #derangements of [n] avoiding 1234.
// 差別只在雜湊表：
//  - 每格 14 bytes（48-bit key + 64-bit value，packed），原版 16 bytes
//  - 容量不取 2 的冪，按「下一層狀態數預測 / 0.85」精確配置（用 fastrange 取模）
//  - 預測：每層成長比單調遞減，故 next <= cur * (上一層成長比) * 1.03；萬一超過再擴表
//  - 每層用完立即釋放 cur
// 編譯：g++ -O2 -std=c++17 -o 錯排1234_省記憶體 錯排1234_省記憶體.cpp ；執行：./錯排1234_省記憶體 n   (n <= 24)
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <utility>

#pragma pack(push, 1)
struct Slot { uint32_t klo; uint16_t khi; uint64_t v; };  // 14 bytes
#pragma pack(pop)
static_assert(sizeof(Slot) == 14, "slot size");
static const uint16_t EMPTY = 0xFFFF;  // key < 2^42, so khi never reaches 0xFFFF

struct T {
  Slot* s = nullptr; size_t cap = 0, cnt = 0;
  void init(size_t c) {
    release(); cap = c < 16 ? 16 : c; cnt = 0;
    s = (Slot*)malloc(cap * sizeof(Slot));
    if (!s) { fprintf(stderr, "malloc failed (%zu slots)\n", cap); exit(3); }
    for (size_t i = 0; i < cap; i++) s[i].khi = EMPTY;
  }
  void release() { free(s); s = nullptr; cap = cnt = 0; }
  static inline uint64_t key(const Slot& x) { return (uint64_t)x.klo | ((uint64_t)x.khi << 32); }
  inline void add(uint64_t k, uint64_t val) {
    uint64_t h = k * 0x9E3779B97F4A7C15ULL;
    size_t i = (size_t)(((unsigned __int128)h * cap) >> 64);
    uint32_t lo = (uint32_t)k; uint16_t hi = (uint16_t)(k >> 32);
    for (;;) {
      Slot& x = s[i];
      if (x.khi == EMPTY) { x.klo = lo; x.khi = hi; x.v = val; cnt++; return; }
      if (x.klo == lo && x.khi == hi) { x.v += val; return; }
      if (++i == cap) i = 0;
    }
  }
  void grow(size_t newcap) {  // fallback only (prediction too low)
    T b; b.init(newcap);
    for (size_t i = 0; i < cap; i++) if (s[i].khi != EMPTY) b.add(key(s[i]), s[i].v);
    std::swap(s, b.s); std::swap(cap, b.cap); std::swap(cnt, b.cnt); b.release();
  }
  T() = default; T(const T&) = delete; T& operator=(const T&) = delete;
  ~T() { release(); }
};

int main(int argc, char** argv) {
  if (argc < 2) { fprintf(stderr, "usage: %s n\n", argv[0]); return 1; }
  int n = atoi(argv[1]);
  if (n < 1 || n > 24) { fprintf(stderr, "n must be 1..24\n"); return 1; }
  const double LOAD = 0.85, MAXLOAD = 0.93;
  T cur, nxt; cur.init(16); cur.add(0, 1);
  double ratio = 1e30;  // previous layer growth ratio (none yet)
  size_t peakSlots = 0;
  for (int pos = 1; pos <= n; pos++) {
    double pred = (double)cur.cnt * (n - pos + 1);
    if (ratio < 1e29) pred = std::fmin(pred, (double)cur.cnt * ratio * 1.03 + 1024);
    nxt.init((size_t)(pred / LOAD) + 64);
    size_t limit = (size_t)(nxt.cap * MAXLOAD);
    if (cur.cap + nxt.cap > peakSlots) peakSlots = cur.cap + nxt.cap;
    for (size_t i = 0; i < cur.cap; i++) {
      if (cur.s[i].khi == EMPTY) continue;
      uint64_t key = T::key(cur.s[i]); uint64_t cnt = cur.s[i].v;
      uint32_t mask = key & ((1u << 25) - 1); int nt = (key >> 25) & 3;
      int t[3] = {(int)((key >> 27) & 31), (int)((key >> 32) & 31), (int)((key >> 37) & 31)};
      for (int v = 1; v <= n; v++) {
        if (mask >> (v - 1) & 1) continue; if (v == n + 1 - pos) continue;  // 補數：4321 錯排 ↔ 1234 且 π(i)≠n+1-i
        int k = 0; while (k < nt && t[k] <= v) k++;
        int tt[3] = {t[0], t[1], t[2]}; int nn = nt;
        if (k == nt) { if (k == 3) continue; tt[k] = v + 1; nn++; } else tt[k] = v + 1;
        uint32_t nm = mask | (1u << (v - 1));
        uint64_t nk = nm | ((uint64_t)nn << 25);
        for (int j = 0; j < nn; j++) { int u = tt[j]; while (u <= n && (nm >> (u - 1) & 1)) u++; nk |= (uint64_t)u << (27 + 5 * j); }
        if (nxt.cnt >= limit) {
          size_t nc = (size_t)(nxt.cap * 1.25) + 64;
          fprintf(stderr, "pos %d: prediction low, growing %zu -> %zu slots\n", pos, nxt.cap, nc);
          nxt.grow(nc); limit = (size_t)(nxt.cap * MAXLOAD);
          if (cur.cap + nxt.cap > peakSlots) peakSlots = cur.cap + nxt.cap;
        }
        nxt.add(nk, cnt);
      }
    }
    ratio = cur.cnt ? (double)nxt.cnt / cur.cnt : 1.0;
    cur.release(); std::swap(cur.s, nxt.s); std::swap(cur.cap, nxt.cap); std::swap(cur.cnt, nxt.cnt);
    fprintf(stderr, "pos %d states %zu (cap %zu, load %.3f)\n", pos, cur.cnt, cur.cap, (double)cur.cnt / cur.cap);
  }
  unsigned __int128 sum = 0;
  for (size_t i = 0; i < cur.cap; i++) if (cur.s[i].khi != EMPTY) sum += cur.s[i].v;
  fprintf(stderr, "peak table slots %zu (%.2f GB)\n", peakSlots, peakSlots * 14.0 / 1e9);
  if (sum >> 64) { fprintf(stderr, "overflow\n"); return 4; }
  printf("%d %llu\n", n, (unsigned long long)sum);
}
