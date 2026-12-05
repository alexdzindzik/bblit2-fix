// Tradução de endereços entre versões do bblit2.exe (ver addrmap.h).
#include "addrmap.h"
#include <stddef.h>

unsigned addr_map(const ADDR_SEG *segs, int n, unsigned a) {
    if (!segs) return 0;
    int lo = 0, hi = n - 1;
    while (lo <= hi) {                                       // último trecho com segs[k].lo <= a
        int mid = (lo + hi) / 2;
        if (segs[mid].lo <= a) lo = mid + 1; else hi = mid - 1;
    }
    if (hi < 0 || a >= segs[hi].hi) return 0;
    return (unsigned)((int)a + segs[hi].delta);
}

static unsigned rd32(const unsigned char *p) {
    return (unsigned)p[0] | (unsigned)p[1] << 8 | (unsigned)p[2] << 16 | (unsigned)p[3] << 24;
}

// os 4 bytes em j (want e have) são um endereço ou um rel32 que traduzem um no outro?
static int reloc_ok(const unsigned char *have, unsigned have_va, const unsigned char *want, unsigned want_va, int j,
                    unsigned (*map)(unsigned)) {
    unsigned w = rd32(want + j), h = rd32(have + j);
    unsigned t = map(w);
    if (t && t == h) return 1;
    unsigned wt = want_va + (unsigned)j + 4 + w, ht = have_va + (unsigned)j + 4 + h;
    t = map(wt);
    return t && t == ht;
}

int addr_code_match(const unsigned char *have, unsigned have_va, const unsigned char *want, unsigned want_va, int n,
                    unsigned (*map)(unsigned)) {
    int i = 0;
    while (i < n) {
        if (have[i] == want[i]) { i++; continue; }
        int ok = 0;
        for (int j = i - 3 < 0 ? 0 : i - 3; j <= i && !ok; j++) {
            if (j + 4 > n) break;
            if (reloc_ok(have, have_va, want, want_va, j, map)) { ok = 1; i = j + 4; }
        }
        if (!ok) return 0;
    }
    return 1;
}
