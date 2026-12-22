// Projeção de shadow map em espaço de mundo e sombreamento cartoon Wind Waker HD (ver lighting.h).
#include <math.h>
#include <string.h>
#include <ctype.h>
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

void light_shade_cartoon_tinted(const float c[3], const float n[3], const float v[3],
                                const float L[3], const float up[3], float volume, float rim,
                                const float sun_tint[3], const float sh_tint[3], float out[3]) {
    float vol = lt_clamp01(volume);
    float rm = lt_clamp01(rim);

    float ndl = lt_dot3(n, L);
    float t = lt_clamp01((ndl + 0.14f) / 0.38f);
    t = t * t * (3.0f - 2.0f * t);

    float sky = 0.5f + 0.5f * lt_dot3(n, up);
    static const float def_lit[3] = { 1.07f, 1.04f, 0.96f };
    static const float neu_sun[3] = { 1.05f, 1.03f, 0.97f };
    static const float def_sh_base[3] = { 0.66f, 0.74f, 0.90f };
    static const float sh_sky_add[3] = { 0.05f, 0.06f, 0.08f };
    float sh[3], lit[3], st_eff[3];
    for (int k = 0; k < 3; k++) {
        st_eff[k] = (sun_tint && sun_tint[k] > 0.0f) ? sun_tint[k] : neu_sun[k];
    }
    if (sun_tint) {
        float st_luma = 0.299f * st_eff[0] + 0.587f * st_eff[1] + 0.114f * st_eff[2];
        if (st_luma > 0.01f && st_luma < 0.88f) {
            float boost = 0.88f / st_luma;
            for (int k = 0; k < 3; k++) st_eff[k] *= boost;
        }
    }
    for (int k = 0; k < 3; k++) {
        lit[k] = def_lit[k] * (st_eff[k] / neu_sun[k]);
        float sb = (sh_tint && sh_tint[k] > 0.0f) ? (sh_tint[k] + 0.06f) : def_sh_base[k];
        if (sh_tint && sb < 0.44f) sb = 0.44f;
        sh[k] = sb + sh_sky_add[k] * sky;
    }

    float luma_c = 0.299f * c[0] + 0.587f * c[1] + 0.114f * c[2];
    float hi_damp = 1.0f - 0.70f * lt_clamp01((luma_c - 0.62f) / 0.35f);
    float rim_hi = 1.0f - 0.72f * lt_clamp01((luma_c - 0.68f) / 0.30f);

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
        if (shade > 1.0f) shade = 1.0f + (shade - 1.0f) * hi_damp;
        float fac = 1.0f + (shade - 1.0f) * vol;
        float x = c[k] * fac;
        float r_add = (1.0f - x) * rm * fresnel * rim_mask * (0.40f * rim_hi) * rim_col[k];
        out[k] = lt_clamp01(x + r_add);
    }
}

// Versao publica de referencia sem tint por era (mantida para os testes unitarios em tests/test_lighting.c).
void light_shade_cartoon(const float c[3], const float n[3], const float v[3],
                         const float L[3], const float up[3], float volume, float rim, float out[3]) {
    light_shade_cartoon_tinted(c, n, v, L, up, volume, rim, NULL, NULL, out);
}

static const LIGHT_PROFILE k_era_profiles[LIGHT_ERA_COUNT] = {
    /* LIGHT_ERA_DEFAULT (Padrao / Granwich) */
    { 225, 48, 70, 70, 65, 60, 40, 30, 35, 2400, 16000,
      { 1.05f, 1.03f, 0.97f }, { 0.60f, 0.69f, 0.88f }, { 0.58f, 0.64f, 0.74f } },
    /* LIGHT_ERA_AZTEC_OUT (Asteca exterior) */
    { 215, 58, 75, 72, 70, 65, 55, 30, 32, 2600, 16000,
      { 1.08f, 1.03f, 0.92f }, { 0.58f, 0.66f, 0.82f }, { 0.66f, 0.68f, 0.62f } },
    /* LIGHT_ERA_AZTEC_TEMPLE (Templo asteca interior) */
    { 225, 62, 35, 52, 92, 55, 45, 25, 22, 2200, 12000,
      { 1.04f, 0.99f, 0.91f }, { 0.62f, 0.60f, 0.72f }, { 0.42f, 0.36f, 0.30f } },
    /* LIGHT_ERA_VIKING (Viking) */
    { 245, 44, 65, 76, 75, 70, 35, 35, 48, 1800, 13000,
      { 1.01f, 1.03f, 1.06f }, { 0.56f, 0.67f, 0.90f }, { 0.62f, 0.70f, 0.80f } },
    /* LIGHT_ERA_ARABIAN (Arabe) */
    { 200, 64, 82, 76, 70, 0, 65, 35, 38, 2400, 15000,
      { 1.10f, 1.03f, 0.89f }, { 0.60f, 0.62f, 0.80f }, { 0.78f, 0.68f, 0.52f } },
    /* LIGHT_ERA_TRANSYLVANIA (Transilvania) */
    { 260, 42, 90, 92, 100, 25, 45, 30, 68, 1100, 9000,
      { 0.48f, 0.54f, 0.78f }, { 0.20f, 0.22f, 0.42f }, { 0.15f, 0.14f, 0.27f } },
};

static const char *const k_era_names[LIGHT_ERA_COUNT] = {
    "Granwich", "Asteca", "Templo", "Viking", "Arabe", "Transilv."
};

const char *light_era_name(int era) {
    if (era < 0 || era >= LIGHT_ERA_COUNT) era = LIGHT_ERA_DEFAULT;
    return k_era_names[era];
}

int light_era_from_bze(const char *path) {
    if (!path || !path[0]) return -1;
    const char *base = path;
    for (const char *p = path; *p; p++) {
        if (*p == '\\' || *p == '/') base = p + 1;
    }
    char name[64];
    int len = 0;
    while (base[len] && base[len] != ';' && len < (int)sizeof(name) - 1) {
        name[len] = (char)toupper((unsigned char)base[len]);
        len++;
    }
    name[len] = 0;
    if (len < 5 || strcmp(name + len - 4, ".BZE") != 0) return -1;
    name[len - 4] = 0;

    if (!strcmp(name, "TITLE") || !strcmp(name, "LOADING") ||
        !strcmp(name, "LANGUAGE") || !strcmp(name, "RETRY") ||
        !strcmp(name, "CREDITS") || !strncmp(name, "CC", 2) ||
        !strncmp(name, "TEST", 4) || !strncmp(name, "DEMO", 4) ||
        !strncmp(name, "SCREEN", 6) || !strncmp(name, "MKSCR", 5)) {
        return -1;
    }
    if (!strcmp(name, "GRANNY") || !strcmp(name, "ZOO") || !strncmp(name, "FW", 2))
        return LIGHT_ERA_DEFAULT;
    if (!strncmp(name, "AZCASG", 6) || !strncmp(name, "AZQ", 3) || !strncmp(name, "AZR", 3) ||
        !strcmp(name, "AZBOSS01"))
        return LIGHT_ERA_AZTEC_TEMPLE;
    if (!strncmp(name, "AZ", 2))
        return LIGHT_ERA_AZTEC_OUT;
    if (!strncmp(name, "VI", 2))
        return LIGHT_ERA_VIKING;
    if (!strncmp(name, "AR", 2))
        return LIGHT_ERA_ARABIAN;
    if (!strncmp(name, "TR", 2))
        return LIGHT_ERA_TRANSYLVANIA;
    return -1;
}

int light_era_from_level(int level_num) {
    if (level_num == 3 || level_num == 4 || (level_num >= 44 && level_num <= 54))
        return LIGHT_ERA_DEFAULT;
    if (level_num == 6 || level_num == 16)
        return LIGHT_ERA_AZTEC_OUT;
    if ((level_num >= 7 && level_num <= 15))
        return LIGHT_ERA_AZTEC_TEMPLE;
    if (level_num >= 17 && level_num <= 27)
        return LIGHT_ERA_VIKING;
    if (level_num >= 28 && level_num <= 43)
        return LIGHT_ERA_ARABIAN;
    if (level_num >= 55 && level_num <= 66)
        return LIGHT_ERA_TRANSYLVANIA;
    return -1;
}

void light_profile_for_era(int era, LIGHT_PROFILE *out) {
    if (!out) return;
    if (era < 0 || era >= LIGHT_ERA_COUNT) era = LIGHT_ERA_DEFAULT;
    *out = k_era_profiles[era];
}

void light_profile_for_preset(int preset, int era, const LIGHT_PROFILE *manual, LIGHT_PROFILE *out) {
    if (!out) return;
    if (preset == LIGHT_PRESET_MANUAL && manual) {
        *out = *manual;
        if (out->sun_tint[0] <= 0.0f) {
            out->sun_tint[0] = 1.05f; out->sun_tint[1] = 1.03f; out->sun_tint[2] = 0.97f;
        }
        if (out->shadow_tint[0] <= 0.0f) {
            out->shadow_tint[0] = 0.60f; out->shadow_tint[1] = 0.69f; out->shadow_tint[2] = 0.88f;
        }
        if (out->fog_tint[0] <= 0.0f) {
            out->fog_tint[0] = 0.58f; out->fog_tint[1] = 0.62f; out->fog_tint[2] = 0.70f;
        }
        return;
    }
    switch (preset) {
    case LIGHT_PRESET_DEFAULT:      light_profile_for_era(LIGHT_ERA_DEFAULT, out); break;
    case LIGHT_PRESET_TEMPLE:       light_profile_for_era(LIGHT_ERA_AZTEC_TEMPLE, out); break;
    case LIGHT_PRESET_ARABIAN:      light_profile_for_era(LIGHT_ERA_ARABIAN, out); break;
    case LIGHT_PRESET_VIKING:       light_profile_for_era(LIGHT_ERA_VIKING, out); break;
    case LIGHT_PRESET_TRANSYLVANIA: light_profile_for_era(LIGHT_ERA_TRANSYLVANIA, out); break;
    case LIGHT_PRESET_AUTO:
    default:                        light_profile_for_era(era, out); break;
    }
}

static float lt_clampf(float x, float lo, float hi) {
    return x < lo ? lo : x > hi ? hi : x;
}

int light_gothic_fog_for_state(int preset, int era, int fog_pct, LIGHT_GOTHIC_FOG *out) {
    if (!out) return 0;
    memset(out, 0, sizeof *out);
    if (fog_pct <= 0) return 0;
    int active = (preset == LIGHT_PRESET_TRANSYLVANIA) ||
                 (preset == LIGHT_PRESET_AUTO && era == LIGHT_ERA_TRANSYLVANIA);
    if (!active) return 0;
    out->enabled = 1;
    out->fog_start = LIGHT_GOTHIC_FOG_START;
    out->fog_end = LIGHT_GOTHIC_FOG_END;
    out->fog_density = lt_clampf(LIGHT_GOTHIC_FOG_DENSITY * ((float)fog_pct / 68.0f), 0.0f, 0.90f);
    out->height_falloff = LIGHT_GOTHIC_FOG_HEIGHT;
    out->color[0] = LIGHT_GOTHIC_FOG_R;
    out->color[1] = LIGHT_GOTHIC_FOG_G;
    out->color[2] = LIGHT_GOTHIC_FOG_B;
    return 1;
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

static const unsigned long long k_tr_emis_hashes[LIGHT_TR_EMIS_COUNT] = {
    0xfb8e635e23942753ULL, // janela gotica em arco com olhos (TRCA01)
    0x560b8d744d49e96eULL, // janela gotica em arco com grades (TRQ01)
    0xa5c9c5202ac1d140ULL, // porta gotica de madeira com arco e argola (TRCA01)
    0x29edcc72f91bc5fbULL, // janela gotica alta - metade inferior (TRCA01)
    0x66ebc12b460cad4aULL, // janela gotica alta - arco superior (TRCA01)
    0x8e36fdaa571a088fULL, // porta gotica de madeira - metade (TRCA01)
    0x0e55dad29e88cde2ULL, // janela gotica em reboco - metade direita (TRCA01)
};

int light_tr_emis_slot(unsigned long long hash) {
    if (!hash) return -1;
    for (int i = 0; i < LIGHT_TR_EMIS_COUNT; i++) {
        if (k_tr_emis_hashes[i] == hash) return i;
    }
    return -1;
}

unsigned long long light_tr_emis_hash(int slot) {
    if (slot < 0 || slot >= LIGHT_TR_EMIS_COUNT) return 0ULL;
    return k_tr_emis_hashes[slot];
}
