#include "view_ext.h"

static int clamp_fov(int fov_pct) {
    if (fov_pct < 75) return 75;
    if (fov_pct > 140) return 140;
    return fov_pct;
}

int view_cut_compute(int a, int b, int draw_dist, int terrain_max_lod, int *out_a, int *out_b) {
    if (out_a) *out_a = a;
    if (out_b) *out_b = b;
    if (b <= 0 || b > 0x7fff || a < 0 || a > 0x7fff) return 0;

    int a2 = a, b2 = b;
    if (draw_dist == 0) {
        b2 = VIEW_FAR_MAX;
        a2 = (a >= b) ? VIEW_FAR_MAX : (int)((long long)a * VIEW_FAR_MAX / b);
    } else {
        int d = draw_dist;
        if (d < 50) d = 50;
        if (d > 800) d = 800;
        if (d != 100) {
            a2 = (int)((long long)a * d / 100);
            b2 = (int)((long long)b * d / 100);
        }
    }

    if (b2 < 1) b2 = 1;
    if (b2 > VIEW_FAR_MAX) b2 = VIEW_FAR_MAX;
    if (a2 < 0) a2 = 0;
    if (a2 > VIEW_FAR_MAX) a2 = VIEW_FAR_MAX;
    if (terrain_max_lod) a2 = b2;
    if (a2 > b2) a2 = b2;

    if (out_a) *out_a = a2;
    if (out_b) *out_b = b2;
    return (a2 != a || b2 != b) ? 1 : 0;
}

int view_fov_k(int orig_k, int fov_pct) {
    if (orig_k <= 0) return orig_k;
    int f = clamp_fov(fov_pct);
    if (f == 100) return orig_k;
    int k = (int)(((long long)orig_k * 100 + f / 2) / f);
    return k < 1 ? 1 : k;
}

int view_frustum_kx(int base_kx, int fov_pct) {
    if (base_kx <= 0) return base_kx;
    int f = clamp_fov(fov_pct);
    if (f == 100) return base_kx;
    int kx = (int)(((long long)base_kx * 100 + f / 2) / f);
    return kx < 1 ? 1 : kx;
}

unsigned int view_lod_dist(unsigned int raw_dist, int klod) {
    if (klod <= 0) return 0u;
    unsigned long long d = ((unsigned long long)raw_dist * 256ull) / (unsigned long long)(unsigned int)klod;
    return d > 0xffffffffull ? 0xffffffffu : (unsigned int)d;
}
