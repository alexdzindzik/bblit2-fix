// Evolução PBR (Projeto 1, v0.25): índice de mapas _n.bmp/_r.bmp, cálculo de base tangente (TBN)
// por triângulo e referência matemática do sombreamento PBR-Cartoon. Puro C11.
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "pbr.h"

// Converte caractere hex em 0..15; devolve -1 se inválido.
static int hex_dig(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

// Compara dois caracteres ASCII sem diferenciar maiúsculas/minúsculas.
static int eq_ci(char a, char b) {
    if (a >= 'A' && a <= 'Z') a = (char)(a - 'A' + 'a');
    if (b >= 'A' && b <= 'Z') b = (char)(b - 'A' + 'a');
    return a == b;
}

// Extrai assinatura de 16 dígitos hex e tipo (_n.bmp ou _r.bmp, sem diferenciar caixa).
int pbr_sig_from_name(const char *name, unsigned long long *sig, int *kind) {
    if (sig) *sig = 0;
    if (kind) *kind = PBR_MAP_NONE;
    if (!name) return 0;
    if (strlen(name) != 22) return 0;
    unsigned long long h = 0;
    for (int i = 0; i < 16; i++) {
        int d = hex_dig(name[i]);
        if (d < 0) return 0;
        h = (h << 4) | (unsigned long long)d;
    }
    if (!h) return 0;
    if (name[16] != '_' || name[18] != '.' || !eq_ci(name[19], 'b') || !eq_ci(name[20], 'm') || !eq_ci(name[21], 'p'))
        return 0;
    int k = PBR_MAP_NONE;
    if (eq_ci(name[17], 'n')) k = PBR_MAP_NORM;
    else if (eq_ci(name[17], 'r')) k = PBR_MAP_MAT;
    else return 0;
    if (sig) *sig = h;
    if (kind) *kind = k;
    return 1;
}

// Comparador para qsort em PBR_IDX.
static int cmp_ent(const void *a, const void *b) {
    const PBR_ENT *ea = (const PBR_ENT *)a, *eb = (const PBR_ENT *)b;
    return ea->sig < eb->sig ? -1 : ea->sig > eb->sig ? 1 : 0;
}

// Adiciona uma entrada ao índice dinâmico.
int pbr_idx_add(PBR_IDX *x, unsigned long long sig, unsigned char bit) {
    if (!x || !sig || !bit) return 0;
    if (x->n == x->cap) {
        int nc = x->cap ? x->cap * 2 : 64;
        PBR_ENT *nv = (PBR_ENT *)realloc(x->v, (size_t)nc * sizeof *nv);
        if (!nv) return 0;
        x->v = nv;
        x->cap = nc;
    }
    x->v[x->n].sig = sig;
    x->v[x->n].mask = bit;
    x->n++;
    return 1;
}

// Ordena o índice por assinatura e funde duplicatas com OR nas máscaras.
void pbr_idx_sort(PBR_IDX *x) {
    if (!x || x->n <= 1) return;
    qsort(x->v, (size_t)x->n, sizeof *x->v, cmp_ent);
    int w = 0;
    for (int i = 0; i < x->n; i++) {
        if (w > 0 && x->v[w - 1].sig == x->v[i].sig) {
            x->v[w - 1].mask |= x->v[i].mask;
        } else {
            x->v[w++] = x->v[i];
        }
    }
    x->n = w;
}

// Busca binária retornando a máscara PBR_BIT_N | PBR_BIT_R.
unsigned char pbr_idx_mask(const PBR_IDX *x, unsigned long long sig) {
    if (!x || !sig || x->n <= 0) return 0;
    int lo = 0, hi = x->n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (x->v[mid].sig == sig) return x->v[mid].mask;
        if (x->v[mid].sig < sig) lo = mid + 1;
        else hi = mid - 1;
    }
    return 0;
}

// Libera a memória do índice.
void pbr_idx_free(PBR_IDX *x) {
    if (!x) return;
    free(x->v);
    x->v = NULL;
    x->n = 0;
    x->cap = 0;
}

// Converte (s, t, q) em UV real com proteção contra q muito próximo de zero.
void pbr_unproject_uv(const float tc[3], float out_uv[2]) {
    if (!tc || !out_uv) return;
    if (fabsf(tc[2]) > 1e-6f) {
        float inv = 1.0f / tc[2];
        out_uv[0] = tc[0] * inv;
        out_uv[1] = tc[1] * inv;
    } else {
        out_uv[0] = tc[0];
        out_uv[1] = tc[1];
    }
}

// Produto vetorial a x b.
static void v_cross(const float a[3], const float b[3], float o[3]) {
    o[0] = a[1] * b[2] - a[2] * b[1];
    o[1] = a[2] * b[0] - a[0] * b[2];
    o[2] = a[0] * b[1] - a[1] * b[0];
}

// Produto escalar a . b.
static float v_dot(const float a[3], const float b[3]) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

// Normaliza v in-place; devolve 1 se o comprimento for válido.
static int v_norm(float v[3]) {
    float l2 = v_dot(v, v);
    if (!(l2 > 1e-12f)) return 0;
    float inv = 1.0f / sqrtf(l2);
    v[0] *= inv;
    v[1] *= inv;
    v[2] *= inv;
    return 1;
}

// Gera um vetor tangente ortonormal estável quando as UVs são degeneradas.
static void build_fallback_tangent(const float n[3], float t[3]) {
    float up[3] = { 0.0f, 1.0f, 0.0f };
    if (fabsf(n[1]) > 0.9f) { up[0] = 1.0f; up[1] = 0.0f; up[2] = 0.0f; }
    v_cross(up, n, t);
    v_norm(t);
}

// Calcula base tangente ortonormal (T, B, N) e lateralidade para um triângulo em espaço de vista.
int pbr_tri_tbn(const float p0[3], const float p1[3], const float p2[3],
                const float uv0[2], const float uv1[2], const float uv2[2],
                float out_t[3], float out_b[3], float out_n[3], float *out_hand) {
    if (!p0 || !p1 || !p2 || !uv0 || !uv1 || !uv2 || !out_t || !out_b || !out_n) return 0;
    float e1[3] = { p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2] };
    float e2[3] = { p2[0] - p0[0], p2[1] - p0[1], p2[2] - p0[2] };
    float n[3];
    v_cross(e1, e2, n);
    if (!v_norm(n)) return 0;

    // Orienta a normal geométrica para a câmera (origem em espaço de vista).
    float ctr[3] = {
        -(p0[0] + p1[0] + p2[0]) / 3.0f,
        -(p0[1] + p1[1] + p2[1]) / 3.0f,
        -(p0[2] + p1[2] + p2[2]) / 3.0f
    };
    if (v_dot(n, ctr) < 0.0f) {
        n[0] = -n[0]; n[1] = -n[1]; n[2] = -n[2];
    }

    float du1 = uv1[0] - uv0[0], dv1 = uv1[1] - uv0[1];
    float du2 = uv2[0] - uv0[0], dv2 = uv2[1] - uv0[1];
    float det = du1 * dv2 - du2 * dv1;

    float t[3] = { 1.0f, 0.0f, 0.0f };
    float b_raw[3] = { 0.0f, 1.0f, 0.0f };
    float hand = 1.0f;

    if (fabsf(det) > 1e-7f) {
        float r = 1.0f / det;
        t[0] = (e1[0] * dv2 - e2[0] * dv1) * r;
        t[1] = (e1[1] * dv2 - e2[1] * dv1) * r;
        t[2] = (e1[2] * dv2 - e2[2] * dv1) * r;
        b_raw[0] = (e2[0] * du1 - e1[0] * du2) * r;
        b_raw[1] = (e2[1] * du1 - e1[1] * du2) * r;
        b_raw[2] = (e2[2] * du1 - e1[2] * du2) * r;
        // Ortonormalização Gram-Schmidt contra N.
        float ndt = v_dot(n, t);
        t[0] -= n[0] * ndt;
        t[1] -= n[1] * ndt;
        t[2] -= n[2] * ndt;
        if (!v_norm(t)) {
            build_fallback_tangent(n, t);
        } else {
            float nxt[3];
            v_cross(n, t, nxt);
            hand = v_dot(nxt, b_raw) < 0.0f ? -1.0f : 1.0f;
        }
    } else {
        build_fallback_tangent(n, t);
    }

    float b[3];
    v_cross(n, t, b);
    b[0] *= hand; b[1] *= hand; b[2] *= hand;

    out_t[0] = t[0]; out_t[1] = t[1]; out_t[2] = t[2];
    out_b[0] = b[0]; out_b[1] = b[1]; out_b[2] = b[2];
    out_n[0] = n[0]; out_n[1] = n[1]; out_n[2] = n[2];
    if (out_hand) *out_hand = hand;
    return 1;
}

static float clampf_(float x, float lo, float hi) {
    return x < lo ? lo : x > hi ? hi : x;
}

static float smoothstep_(float e0, float e1, float x) {
    float t = clampf_((x - e0) / (e1 - e0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

// Referência matemática pura do sombreamento PBR-Cartoon usado em light_fs_scene.
void pbr_shade_ref(const float albedo[3], const float Np[3], const float Nf[3],
                   const float V[3], const float L[3], const float sun_col[3],
                   float rough, float metal, float ao, float sm_vis,
                   float nstr, float rscale, float aostr, float out[3]) {
    if (!albedo || !Np || !Nf || !V || !L || !sun_col || !out) return;
    float r_eff = clampf_(rough * rscale, 0.10f, 1.0f);
    float m_eff = clampf_(metal, 0.0f, 1.0f);
    float ao_f = 1.0f + ((0.52f + 0.48f * clampf_(ao, 0.0f, 1.0f)) - 1.0f) * clampf_(aostr, 0.0f, 1.0f);
    float relief_d = smoothstep_(-0.15f, 0.80f, v_dot(Np, L)) - smoothstep_(-0.15f, 0.80f, v_dot(Nf, L));
    float relief_f = clampf_(1.0f + relief_d * 0.42f * clampf_(nstr, 0.0f, 1.5f) * (0.35f + 0.65f * sm_vis), 0.72f, 1.24f);

    float H[3] = { L[0] + V[0], L[1] + V[1], L[2] + V[2] };
    float gloss = clampf_(1.0f - r_eff, 0.0f, 1.0f);
    float shin = 12.0f + gloss * gloss * 110.0f;
    float spec_amp = gloss * gloss * (0.04f + 0.55f * gloss + 0.65f * m_eff) * sm_vis;
    float spec = 0.0f;
    if (v_norm(H)) {
        float ndh = v_dot(Np, H);
        if (ndh > 0.0f) spec = powf(ndh, shin) * spec_amp;
    }

    for (int k = 0; k < 3; k++) {
        float base = clampf_(albedo[k] * relief_f * ao_f, 0.0f, 1.0f);
        float scol = sun_col[k] * (1.0f - m_eff) + (albedo[k] * sun_col[k]) * m_eff;
        out[k] = clampf_(base + scol * spec * (1.0f - base * 0.55f), 0.0f, 1.0f);
    }
}

// Paletas pintadas do Skybox HD por Era (valores alinhados a LIGHT_ERA_* em lighting.h).
static const PBR_SKY_PAL k_sky_pals[6] = {
    /* 0: Granwich / Padrao */
    { 1, 0, { 0.14f, 0.48f, 0.90f }, { 0.58f, 0.82f, 0.98f }, { 1.00f, 0.99f, 0.95f }, { 0.62f, 0.74f, 0.88f }, 0.56f },
    /* 1: Asteca Exterior */
    { 1, 0, { 0.10f, 0.45f, 0.88f }, { 0.66f, 0.86f, 0.88f }, { 1.00f, 0.97f, 0.90f }, { 0.64f, 0.75f, 0.84f }, 0.52f },
    /* 2: Templo Asteca (interior: skybox desligado) */
    { 0, 0, { 0.00f, 0.00f, 0.00f }, { 0.00f, 0.00f, 0.00f }, { 0.00f, 0.00f, 0.00f }, { 0.00f, 0.00f, 0.00f }, 0.00f },
    /* 3: Viking */
    { 1, 0, { 0.18f, 0.38f, 0.68f }, { 0.68f, 0.80f, 0.92f }, { 0.96f, 0.98f, 1.00f }, { 0.60f, 0.70f, 0.82f }, 0.60f },
    /* 4: Arabe */
    { 1, 0, { 0.20f, 0.42f, 0.78f }, { 0.94f, 0.78f, 0.54f }, { 1.00f, 0.95f, 0.84f }, { 0.74f, 0.66f, 0.62f }, 0.34f },
    /* 5: Transilvania (noturno) */
    { 1, 1, { 0.04f, 0.05f, 0.14f }, { 0.16f, 0.15f, 0.30f }, { 0.36f, 0.38f, 0.54f }, { 0.12f, 0.12f, 0.22f }, 0.55f },
};

// Devolve a paleta de skybox para a Era informada; indices invalidos usam Granwich/Padrao.
void pbr_sky_palette(int era, PBR_SKY_PAL *out) {
    if (!out) return;
    if (era < 0 || era >= 6) era = 0;
    *out = k_sky_pals[era];
}
