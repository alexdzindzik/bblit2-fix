// Projeção de shadow map em espaço de mundo e sombreamento cartoon Wind Waker HD (ver lighting.h).
#include <math.h>
#include <string.h>
#include "lighting.h"

static float lt_dot3(const float a[3], const float b[3]) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static void lt_cross3(const float a[3], const float b[3], float out[3]) {
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

static int lt_norm3(float v[3]) {
    float l2 = lt_dot3(v, v);
    if (!(l2 > 1e-12f)) return 0;
    float inv = 1.0f / sqrtf(l2);
    v[0] *= inv; v[1] *= inv; v[2] *= inv;
    return 1;
}

static float lt_clamp01(float x) {
    return x < 0.0f ? 0.0f : x > 1.0f ? 1.0f : x;
}

int light_build_frame(const WS_CAM *cam, float sun_azim_deg, float sun_elev_deg,
                      float shadow_radius, float focus_dist, float depth_half,
                      int shadow_res, LIGHT_FRAME *out) {
    if (!out) return 0;
    memset(out, 0, sizeof *out);
    if (!cam || !cam->valid || !(shadow_radius > 0.0f) || !(depth_half > 0.0f) || shadow_res <= 0) return 0;

    float Lw[3];
    ws_sun_from_angles(sun_azim_deg, sun_elev_deg, Lw);

    // Base fixa no mundo (Y-down: cima = -Y)
    float world_up[3] = { 0.0f, -1.0f, 0.0f };
    if (fabsf(lt_dot3(world_up, Lw)) > 0.99f) {
        world_up[0] = 0.0f; world_up[1] = 0.0f; world_up[2] = 1.0f;
    }

    float Rw[3], Uw[3];
    lt_cross3(world_up, Lw, Rw);
    if (!lt_norm3(Rw)) return 0;
    lt_cross3(Lw, Rw, Uw);
    if (!lt_norm3(Uw)) return 0;

    float Rv[3], Uv[3], Lv[3];
    ws_world_to_view_dir(cam, Rw, Rv);
    ws_world_to_view_dir(cam, Uw, Uv);
    ws_world_to_view_dir(cam, Lw, Lv);

    out->sun_view[0] = Lv[0];
    out->sun_view[1] = Lv[1];
    out->sun_view[2] = Lv[2];

    float up_w[3] = { 0.0f, -1.0f, 0.0f };
    ws_world_to_view_dir(cam, up_w, out->up_view);

    // Centro do volume de sombra à frente da câmera, travado na grade de texels no espaço do sol
    float focus_v[3] = { 0.0f, 0.0f, -focus_dist };
    float Cw[3];
    ws_view_to_world_pos(cam, focus_v, Cw);

    float texel = (2.0f * shadow_radius) / (float)shadow_res;
    float cx = floorf(lt_dot3(Cw, Rw) / texel + 0.5f) * texel;
    float cy = floorf(lt_dot3(Cw, Uw) / texel + 0.5f) * texel;
    float cz = lt_dot3(Cw, Lw);

    float invR = 1.0f / shadow_radius;
    float invD = 1.0f / depth_half;

    float *m = out->light_mat;
    // Column-major OpenGL: M * vec4(P_view, 1) -> NDC [-1, +1]^3
    // Pontos mais próximos do sol recebem z_ndc menor (-1) para vencer GL_LESS
    m[0]  = Rv[0] * invR;  m[4]  = Rv[1] * invR;  m[8]  = Rv[2] * invR;  m[12] = (lt_dot3(cam->pos, Rw) - cx) * invR;
    m[1]  = Uv[0] * invR;  m[5]  = Uv[1] * invR;  m[9]  = Uv[2] * invR;  m[13] = (lt_dot3(cam->pos, Uw) - cy) * invR;
    m[2]  = -Lv[0] * invD; m[6]  = -Lv[1] * invD; m[10] = -Lv[2] * invD; m[14] = -(lt_dot3(cam->pos, Lw) - cz) * invD;
    m[3]  = 0.0f;          m[7]  = 0.0f;          m[11] = 0.0f;          m[15] = 1.0f;

    out->texel_world = texel;
    out->valid = 1;
    return 1;
}

void light_shade_cartoon(const float c[3], const float n[3], const float v[3],
                         const float L[3], const float up[3], float volume, float rim, float out[3]) {
    float vol = lt_clamp01(volume);
    float rm = lt_clamp01(rim);

    float ndl = lt_dot3(n, L);
    float t = lt_clamp01((ndl + 0.14f) / 0.38f);
    t = t * t * (3.0f - 2.0f * t);

    float sky = 0.5f + 0.5f * lt_dot3(n, up);
    float sh[3] = { 0.66f + 0.05f * sky, 0.74f + 0.06f * sky, 0.90f + 0.08f * sky };
    float lit[3] = { 1.07f, 1.04f, 0.96f };

    float nv = lt_clamp01(lt_dot3(n, v));
    float fresnel = powf(1.0f - nv, 2.8f);
    float rim_mask = 0.35f + 0.65f * (1.0f - t);
    float rim_col[3] = {
        0.78f + (1.00f - 0.78f) * t,
        0.90f + (0.96f - 0.90f) * t,
        1.00f + (0.85f - 1.00f) * t
    };

    for (int k = 0; k < 3; k++) {
        float shade = sh[k] + (lit[k] - sh[k]) * t;
        float fac = 1.0f + (shade - 1.0f) * vol;
        float x = c[k] * fac;
        float r_add = (1.0f - x) * rm * fresnel * rim_mask * 0.55f * rim_col[k];
        out[k] = lt_clamp01(x + r_add);
    }
}

static float lt_clampf(float x, float lo, float hi) {
    return x < lo ? lo : x > hi ? hi : x;
}

typedef struct {
    float wpos[3];
    float wcol[3];
    float wsum;
    float max_span;
} LT_CLUST;

int light_collect_emissives(const GR_CMD *cmd, int n, const TOON_SRC *src,
                            float K, float sx_eff, float sy_eff, float sz_eff,
                            LIGHT_PT *out, int cap) {
    if (!cmd || n <= 0 || !out || cap <= 0 ||
        !(K > 1e-6f) || !(sx_eff > 1e-6f) || !(sy_eff > 1e-6f) || !(sz_eff > 1e-6f)) return 0;
    if (cap > LIGHT_MAX_PTS) cap = LIGHT_MAX_PTS;

    LT_CLUST cl[32];
    int ncl = 0;

    int blend = 0, mode = 0, nv = 0, ok = 1;
    unsigned bdst = 0;
    float col[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    float pv[4][3];

    for (int i = 0; i < n; i++) {
        const GR_CMD *c = &cmd[i];
        unsigned op = c->op & ~(unsigned)GR_RAW;
        if (op == GR_CLEAR) {
            if (c->u[0] == 0x0100) break;   // limpeza só da profundidade: depois vem o HUD
            continue;
        }
        if (op == GR_ENABLE || op == GR_DISABLE) {
            if (c->u[0] == 0x0BE2) blend = (op == GR_ENABLE);
            continue;
        }
        if (op == GR_BLENDFUNC) { bdst = c->u[1]; continue; }
        if (op == GR_COLOR) {
            for (int k = 0; k < 4; k++) col[k] = (float)c->d[k];
            continue;
        }
        if (op == GR_BEGIN) { mode = (int)c->u[0]; nv = 0; ok = 1; continue; }
        if (op == GR_END) { mode = 0; nv = 0; continue; }
        if (op != GR_VERTEX || !blend || bdst != 1 || (mode != 4 && mode != 7)) continue;

        int need = (mode == 4) ? 3 : 4;
        float p[3] = { (float)c->d[0], (float)c->d[1], (float)c->d[2] };
        if (c->d[2] == 0.0) ok = 0;
        if (src && src->pos) src->pos(src->u, i, p);
        if (p[2] > -2.0f || p[2] < -12000.0f) ok = 0;
        pv[nv][0] = p[0]; pv[nv][1] = p[1]; pv[nv][2] = p[2];
        nv++;
        if (nv < need) continue;
        nv = 0;

        int cur_ok = ok;
        ok = 1;
        if (!cur_ok) continue;

        float r = col[0] > 0.0f ? col[0] : 0.0f;
        float g = col[1] > 0.0f ? col[1] : 0.0f;
        float b = col[2] > 0.0f ? col[2] : 0.0f;
        float a = col[3] > 0.0f ? col[3] : 0.0f;
        float mx_c = r > g ? (r > b ? r : b) : (g > b ? g : b);
        float peak = mx_c * a;
        if (peak < 0.08f) continue;

        float v[4][3], ctr[3] = { 0.0f, 0.0f, 0.0f };
        for (int k = 0; k < need; k++) {
            ws_unproject_view(pv[k][0], pv[k][1], pv[k][2], K, sx_eff, sy_eff, sz_eff, v[k]);
            ctr[0] += v[k][0]; ctr[1] += v[k][1]; ctr[2] += v[k][2];
        }
        float inv_n = 1.0f / (float)need;
        ctr[0] *= inv_n; ctr[1] *= inv_n; ctr[2] *= inv_n;

        float dx = v[0][0] - ctr[0], dy = v[0][1] - ctr[1], dz = v[0][2] - ctr[2];
        float span = sqrtf(dx * dx + dy * dy + dz * dz);
        if (span > 1200.0f) continue;

        float w = peak * lt_clampf(span / 40.0f, 0.35f, 3.0f);
        int best = -1;
        float best_d2 = 220.0f * 220.0f;
        for (int j = 0; j < ncl; j++) {
            float inv_w = 1.0f / cl[j].wsum;
            float cx = cl[j].wpos[0] * inv_w - ctr[0];
            float cy = cl[j].wpos[1] * inv_w - ctr[1];
            float cz = cl[j].wpos[2] * inv_w - ctr[2];
            float d2 = cx * cx + cy * cy + cz * cz;
            if (d2 <= best_d2) { best_d2 = d2; best = j; }
        }
        if (best >= 0) {
            LT_CLUST *cl0 = &cl[best];
            cl0->wpos[0] += ctr[0] * w; cl0->wpos[1] += ctr[1] * w; cl0->wpos[2] += ctr[2] * w;
            cl0->wcol[0] += r * w; cl0->wcol[1] += g * w; cl0->wcol[2] += b * w;
            cl0->wsum += w;
            if (span > cl0->max_span) cl0->max_span = span;
        } else if (ncl < 32) {
            LT_CLUST *cl0 = &cl[ncl++];
            cl0->wpos[0] = ctr[0] * w; cl0->wpos[1] = ctr[1] * w; cl0->wpos[2] = ctr[2] * w;
            cl0->wcol[0] = r * w; cl0->wcol[1] = g * w; cl0->wcol[2] = b * w;
            cl0->wsum = w;
            cl0->max_span = span;
        }
    }

    if (!ncl) return 0;

    LIGHT_PT cand[32];
    float score[32];
    for (int i = 0; i < ncl; i++) {
        float inv_w = 1.0f / cl[i].wsum;
        cand[i].pos[0] = cl[i].wpos[0] * inv_w;
        cand[i].pos[1] = cl[i].wpos[1] * inv_w;
        cand[i].pos[2] = cl[i].wpos[2] * inv_w;
        float r = cl[i].wcol[0], g = cl[i].wcol[1], b = cl[i].wcol[2];
        float mx = r > g ? (r > b ? r : b) : (g > b ? g : b);
        if (mx > 1e-6f) {
            cand[i].col[0] = r / mx; cand[i].col[1] = g / mx; cand[i].col[2] = b / mx;
        } else {
            cand[i].col[0] = 1.0f; cand[i].col[1] = 0.85f; cand[i].col[2] = 0.60f;
        }
        cand[i].radius = lt_clampf(240.0f + cl[i].max_span * 3.2f, 260.0f, 750.0f);
        cand[i].intensity = lt_clampf(0.30f + 0.18f * log2f(1.0f + cl[i].wsum), 0.30f, 1.0f);
        float dist = sqrtf(lt_dot3(cand[i].pos, cand[i].pos));
        score[i] = cand[i].intensity * cand[i].radius / (150.0f + dist);
    }

    int got = ncl < cap ? ncl : cap;
    unsigned char used[32] = { 0 };
    for (int k = 0; k < got; k++) {
        int pick = -1;
        for (int i = 0; i < ncl; i++) {
            if (used[i]) continue;
            if (pick < 0 || score[i] > score[pick]) pick = i;
        }
        used[pick] = 1;
        out[k] = cand[pick];
    }
    return got;
}
