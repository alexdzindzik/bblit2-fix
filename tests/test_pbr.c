// Testes unitários do módulo puro src/pbr.c (Projeto 1, v0.25).
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "../src/pbr.h"

static int g_ok, g_fail;
#define CHECK(c) do { \
    if (c) g_ok++; \
    else { g_fail++; printf("FALHA %s:%d: %s\n", __FILE__, __LINE__, #c); } \
} while (0)

static float dot3(const float a[3], const float b[3]) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

int main(void) {
    unsigned long long sig = 0;
    int kind = 0;

    // pbr_sig_from_name: casos válidos e inválidos
    CHECK(pbr_sig_from_name("0123456789abcdef_n.bmp", &sig, &kind) == 1 && sig == 0x0123456789abcdefULL && kind == PBR_MAP_NORM);
    CHECK(pbr_sig_from_name("FEDCBA9876543210_R.BMP", &sig, &kind) == 1 && sig == 0xfedcba9876543210ULL && kind == PBR_MAP_MAT);
    CHECK(pbr_sig_from_name("0000000000000000_n.bmp", &sig, &kind) == 0);
    CHECK(pbr_sig_from_name("0123456789abcdef_e.bmp", &sig, &kind) == 0);
    CHECK(pbr_sig_from_name("0123456789abcdef.bmp", &sig, &kind) == 0);
    CHECK(pbr_sig_from_name("0123456789abcde_n.bmp", &sig, &kind) == 0);
    CHECK(pbr_sig_from_name("0123456789abcdef_n.png", &sig, &kind) == 0);
    CHECK(pbr_sig_from_name(NULL, &sig, &kind) == 0);

    // PBR_IDX: add, sort, merge e busca binária
    PBR_IDX idx = { 0 };
    CHECK(pbr_idx_mask(&idx, 0x1111111111111111ULL) == 0);
    CHECK(pbr_idx_add(&idx, 0x3333333333333333ULL, PBR_BIT_R) == 1);
    CHECK(pbr_idx_add(&idx, 0x1111111111111111ULL, PBR_BIT_N) == 1);
    CHECK(pbr_idx_add(&idx, 0x1111111111111111ULL, PBR_BIT_R) == 1);
    CHECK(pbr_idx_add(&idx, 0x2222222222222222ULL, PBR_BIT_N) == 1);
    pbr_idx_sort(&idx);
    CHECK(idx.n == 3);
    CHECK(pbr_idx_mask(&idx, 0x1111111111111111ULL) == (PBR_BIT_N | PBR_BIT_R));
    CHECK(pbr_idx_mask(&idx, 0x2222222222222222ULL) == PBR_BIT_N);
    CHECK(pbr_idx_mask(&idx, 0x3333333333333333ULL) == PBR_BIT_R);
    CHECK(pbr_idx_mask(&idx, 0x4444444444444444ULL) == 0);
    pbr_idx_free(&idx);
    CHECK(idx.n == 0 && idx.v == NULL);

    // pbr_unproject_uv
    float tc1[3] = { 2.0f, 4.0f, 2.0f }, uv[2];
    pbr_unproject_uv(tc1, uv);
    CHECK(fabsf(uv[0] - 1.0f) < 1e-6f && fabsf(uv[1] - 2.0f) < 1e-6f);
    float tc0[3] = { 0.5f, 0.25f, 0.0f };
    pbr_unproject_uv(tc0, uv);
    CHECK(fabsf(uv[0] - 0.5f) < 1e-6f && fabsf(uv[1] - 0.25f) < 1e-6f);

    // pbr_tri_tbn: triângulo canônico
    float p0[3] = { 0, 0, -10 }, p1[3] = { 10, 0, -10 }, p2[3] = { 0, 10, -10 };
    float uv0[2] = { 0, 0 }, uv1[2] = { 1, 0 }, uv2[2] = { 0, 1 };
    float T[3], B[3], N[3], hand = 0;
    CHECK(pbr_tri_tbn(p0, p1, p2, uv0, uv1, uv2, T, B, N, &hand) == 1);
    CHECK(fabsf(dot3(T, N)) < 1e-5f && fabsf(dot3(T, B)) < 1e-5f && fabsf(dot3(N, B)) < 1e-5f);
    CHECK(fabsf(dot3(T, T) - 1.0f) < 1e-5f && fabsf(dot3(N, N) - 1.0f) < 1e-5f);
    CHECK(N[2] > 0.99f); // voltada para a câmera na origem
    CHECK(hand > 0.0f);

    // UV espelhada deve inverter handedness
    float uv1m[2] = { -1, 0 };
    CHECK(pbr_tri_tbn(p0, p1, p2, uv0, uv1m, uv2, T, B, N, &hand) == 1);
    CHECK(hand < 0.0f);
    CHECK(fabsf(dot3(T, N)) < 1e-5f && fabsf(dot3(B, N)) < 1e-5f);

    // UV degenerada ainda gera base válida ortonormal
    float uvd[2] = { 0, 0 };
    CHECK(pbr_tri_tbn(p0, p1, p2, uvd, uvd, uvd, T, B, N, &hand) == 1);
    CHECK(fabsf(dot3(T, N)) < 1e-5f && fabsf(dot3(T, T) - 1.0f) < 1e-5f);

    // Triângulo de área zero deve devolver 0
    float pd[3] = { 5, 0, -10 };
    CHECK(pbr_tri_tbn(p0, p1, pd, uv0, uv1, uv2, T, B, N, &hand) == 0);

    // pbr_shade_ref: preservação de albedo, relevo, metal/rugosidade e AO
    float alb[3] = { 0.5f, 0.5f, 0.5f };
    float Nf[3] = { 0, 0, 1 };
    float Nlit[3] = { 0.7071f, 0.0f, 0.7071f };
    float Nsh[3]  = { -0.7071f, 0.0f, 0.7071f };
    float V[3] = { 0, 0, 1 };
    float L[3] = { 0.7071f, 0.0f, 0.7071f };
    float sun[3] = { 1.0f, 0.98f, 0.94f };
    float o_lit[3], o_sh[3], o_base[3], o_ao[3], o_mat[3], o_met[3];

    pbr_shade_ref(alb, Nf, Nf, V, L, sun, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, o_base);
    CHECK(fabsf(o_base[0] - 0.5f) < 0.05f);

    pbr_shade_ref(alb, Nlit, Nf, V, L, sun, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, o_lit);
    pbr_shade_ref(alb, Nsh,  Nf, V, L, sun, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, o_sh);
    CHECK(o_lit[0] > o_sh[0] + 0.05f);

    pbr_shade_ref(alb, Nf, Nf, V, L, sun, 0.9f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, o_ao);
    CHECK(o_ao[0] < o_base[0] - 0.1f);

    float Lspec[3] = { 0, 0, 1 };
    pbr_shade_ref(alb, Nf, Nf, V, Lspec, sun, 0.95f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, o_mat);
    pbr_shade_ref(alb, Nf, Nf, V, Lspec, sun, 0.25f, 0.9f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, o_met);
    CHECK(o_met[0] > o_mat[0] + 0.1f);

    // Grama fosca plana (rough=0.92, metal=0, ao=1, Np==Nf): zero salto de brilho (sem costura!)
    float o_grass[3];
    pbr_shade_ref(alb, Nf, Nf, V, Lspec, sun, 0.92f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, o_grass);
    CHECK(fabsf(o_grass[0] - alb[0]) < 0.005f);

    // pbr_sky_palette: todas as 6 Eras + fallback
    PBR_SKY_PAL sp;
    for (int e = 0; e < 6; e++) {
        pbr_sky_palette(e, &sp);
        if (e == 2) CHECK(sp.enabled == 0);
        else CHECK(sp.enabled == 1);
        if (e == 5) CHECK(sp.night == 1);
        else CHECK(sp.night == 0);
        for (int k = 0; k < 3; k++) {
            CHECK(sp.zenith[k] >= 0.0f && sp.zenith[k] <= 1.0f);
            CHECK(sp.horizon[k] >= 0.0f && sp.horizon[k] <= 1.0f);
            CHECK(sp.cloud_lit[k] >= 0.0f && sp.cloud_lit[k] <= 1.0f);
            CHECK(sp.cloud_sh[k] >= 0.0f && sp.cloud_sh[k] <= 1.0f);
        }
        CHECK(sp.cloud_amt >= 0.0f && sp.cloud_amt <= 1.0f);
    }
    PBR_SKY_PAL sp0, sp_bad;
    pbr_sky_palette(0, &sp0);
    pbr_sky_palette(99, &sp_bad);
    CHECK(sp_bad.enabled == sp0.enabled && fabsf(sp_bad.zenith[2] - sp0.zenith[2]) < 1e-6f);

    printf("test_pbr: %d ok, %d falhas\n", g_ok, g_fail);
    return g_fail ? 1 : 0;
}
