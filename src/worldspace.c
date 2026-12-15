// Conversão entre espaço de vista e espaço de mundo (ver worldspace.h).
#include <math.h>
#include <stddef.h>
#include <string.h>
#include "worldspace.h"

#define WS_PI 3.14159265358979323846

static float ws_dot3(const float a[3], const float b[3]) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static void ws_cross3(const float a[3], const float b[3], float out[3]) {
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

static int ws_norm3_len(float v[3], float *out_len) {
    float l2 = ws_dot3(v, v);
    if (!(l2 > 1e-12f)) return 0;
    float len = sqrtf(l2);
    float inv = 1.0f / len;
    v[0] *= inv; v[1] *= inv; v[2] *= inv;
    if (out_len) *out_len = len;
    return 1;
}

static int ws_orthonormalize(const float r0_in[3], const float r2_in[3], float r0[3], float r1[3], float r2[3]) {
    r0[0] = r0_in[0]; r0[1] = r0_in[1]; r0[2] = r0_in[2];
    r2[0] = r2_in[0]; r2[1] = r2_in[1]; r2[2] = r2_in[2];
    if (!ws_norm3_len(r0, NULL) || !ws_norm3_len(r2, NULL)) return 0;

    // Gram-Schmidt: remove perda de ortogonalidade mantendo r0 (X) e r2 (Z)
    float proj = ws_dot3(r2, r0);
    r2[0] -= proj * r0[0];
    r2[1] -= proj * r0[1];
    r2[2] -= proj * r0[2];
    if (!ws_norm3_len(r2, NULL)) return 0;

    // Base destra: r0 x r1 = r2 => r1 = r2 x r0
    ws_cross3(r2, r0, r1);
    return ws_norm3_len(r1, NULL);
}

int ws_cam_extract(const short r_412[9], const int o[3], WS_CAM *out) {
    if (!out) return 0;
    memset(out, 0, sizeof *out);
    if (!r_412 || !o) return 0;

    float r0_raw[3] = { (float)r_412[0] / 4096.0f, (float)r_412[1] / 4096.0f, (float)r_412[2] / 4096.0f };
    float r1_raw[3] = { (float)r_412[3] / 4096.0f, (float)r_412[4] / 4096.0f, (float)r_412[5] / 4096.0f };
    float r2_raw[3] = { (float)r_412[6] / 4096.0f, (float)r_412[7] / 4096.0f, (float)r_412[8] / 4096.0f };

    float sx = 0.0f, sy = 0.0f, sz = 0.0f;
    if (!ws_norm3_len(r0_raw, &sx) || !ws_norm3_len(r1_raw, &sy) || !ws_norm3_len(r2_raw, &sz)) return 0;

    float r0[3], r1[3], r2[3];
    if (!ws_orthonormalize(r0_raw, r2_raw, r0, r1, r2)) return 0;

    // Confere se r1 concorda em sentido com a linha 1 bruta (matriz sem espelhamento)
    if (ws_dot3(r1, r1_raw) < 0.5f) return 0;

    for (int k = 0; k < 3; k++) {
        out->r[k]     = r0[k];
        out->r[3 + k] = r1[k];
        out->r[6 + k] = r2[k];
    }
    out->sx_eff = sx;
    out->sy_eff = sy;
    out->sz_eff = sz;
    // 0x639ea0 guarda -cam_pos_world (FUN_00406280)
    out->pos[0] = (float)(-o[0]);
    out->pos[1] = (float)(-o[1]);
    out->pos[2] = (float)(-o[2]);
    out->valid = 1;
    return 1;
}

int ws_cam_lerp(const WS_CAM *a, const WS_CAM *b, float alpha, WS_CAM *out) {
    if (!out) return 0;
    WS_CAM tmp;
    memset(&tmp, 0, sizeof tmp);

    if (!a || !a->valid) {
        if (b && b->valid) tmp = *b;
        *out = tmp;
        return out->valid;
    }
    if (!b || !b->valid) {
        tmp = *a;
        *out = tmp;
        return out->valid;
    }

    if (alpha < 0.0f) alpha = 0.0f;
    else if (alpha > 1.0f) alpha = 1.0f;

    float d0 = ws_dot3(&a->r[0], &b->r[0]);
    float d2 = ws_dot3(&a->r[6], &b->r[6]);
    float dx = b->pos[0] - a->pos[0];
    float dy = b->pos[1] - a->pos[1];
    float dz = b->pos[2] - a->pos[2];
    float dist2 = dx * dx + dy * dy + dz * dz;

    if (d0 < 0.85f || d2 < 0.85f || dist2 > 3000.0f * 3000.0f) {
        tmp = *b;
        *out = tmp;
        return out->valid;
    }

    float t = alpha, u = 1.0f - t;
    float r0_mix[3], r2_mix[3], r0[3], r1[3], r2[3];
    for (int k = 0; k < 3; k++) {
        r0_mix[k] = a->r[k] * u + b->r[k] * t;
        r2_mix[k] = a->r[6 + k] * u + b->r[6 + k] * t;
    }
    if (!ws_orthonormalize(r0_mix, r2_mix, r0, r1, r2)) {
        tmp = *b;
        *out = tmp;
        return out->valid;
    }

    for (int k = 0; k < 3; k++) {
        tmp.r[k]     = r0[k];
        tmp.r[3 + k] = r1[k];
        tmp.r[6 + k] = r2[k];
        tmp.pos[k]   = a->pos[k] * u + b->pos[k] * t;
    }
    tmp.sx_eff = a->sx_eff * u + b->sx_eff * t;
    tmp.sy_eff = a->sy_eff * u + b->sy_eff * t;
    tmp.sz_eff = a->sz_eff * u + b->sz_eff * t;
    tmp.valid = 1;
    *out = tmp;
    return 1;
}

void ws_unproject_view(float x_scr, float y_scr, float z_gl, float K, float sx_eff, float sy_eff, float sz_eff, float out_v[3]) {
    if (!out_v) return;
    if (!(K > 1e-6f) || !(sx_eff > 1e-6f) || !(sy_eff > 1e-6f) || !(sz_eff > 1e-6f)) {
        out_v[0] = x_scr; out_v[1] = y_scr; out_v[2] = z_gl;
        return;
    }
    float depth = (z_gl >= 0.0f) ? (z_gl + 1.0f) : (-z_gl);
    out_v[0] = (x_scr * depth) / (K * sx_eff);
    out_v[1] = (y_scr * depth) / (K * sy_eff);
    out_v[2] = z_gl / sz_eff;
}

int ws_project_view(const float v[3], float K, float sx_eff, float sy_eff, float sz_eff, float out_scr[3]) {
    if (!v || !out_scr) return 0;
    if (!(K > 1e-6f) || !(sx_eff > 1e-6f) || !(sy_eff > 1e-6f) || !(sz_eff > 1e-6f)) return 0;
    float z_gl = v[2] * sz_eff;
    if (!(z_gl < -2.0f)) return 0;
    float depth = -z_gl;
    out_scr[0] = (v[0] * K * sx_eff) / depth;
    out_scr[1] = (v[1] * K * sy_eff) / depth;
    out_scr[2] = z_gl;
    return 1;
}

int ws_reproject_screen(const WS_CAM *cam_from, float K_from, const WS_CAM *cam_to, float K_to,
                        const float p_from[3], float out_to[3]) {
    if (!cam_from || !cam_to || !p_from || !out_to) return 0;
    if (!cam_from->valid || !cam_to->valid) return 0;
    if (!(p_from[2] < -2.0f)) return 0;
    float v_from[3], wpos[3], v_to[3];
    ws_unproject_view(p_from[0], p_from[1], p_from[2], K_from,
                      cam_from->sx_eff, cam_from->sy_eff, cam_from->sz_eff, v_from);
    ws_view_to_world_pos(cam_from, v_from, wpos);
    ws_world_to_view_pos(cam_to, wpos, v_to);
    return ws_project_view(v_to, K_to, cam_to->sx_eff, cam_to->sy_eff, cam_to->sz_eff, out_to);
}

int ws_reproject_edge(const WS_CAM *cam_from, float K_from, const WS_CAM *cam_to, float K_to,
                      const float p_from[3], float z_min, float max_dz, float out_to[3]) {
    if (!cam_from || !cam_to || !p_from || !out_to) return 0;
    if (z_min < 2.0f) z_min = 2.0f;
    if (!(p_from[2] < -z_min) || !(max_dz > 0.0f)) return 0;
    if (!ws_reproject_screen(cam_from, K_from, cam_to, K_to, p_from, out_to)) return 0;
    if (!(out_to[2] < -z_min) || !(fabsf(out_to[2] - p_from[2]) < max_dz)) return 0;
    return isfinite(out_to[0]) && isfinite(out_to[1]) && isfinite(out_to[2]);
}

void ws_world_to_view_dir(const WS_CAM *cam, const float wdir[3], float vdir[3]) {
    if (!cam || !cam->valid) {
        vdir[0] = wdir[0]; vdir[1] = wdir[1]; vdir[2] = wdir[2];
        return;
    }
    float x = wdir[0], y = wdir[1], z = wdir[2];
    vdir[0] = cam->r[0] * x + cam->r[1] * y + cam->r[2] * z;
    vdir[1] = cam->r[3] * x + cam->r[4] * y + cam->r[5] * z;
    vdir[2] = cam->r[6] * x + cam->r[7] * y + cam->r[8] * z;
}

void ws_view_to_world_dir(const WS_CAM *cam, const float vdir[3], float wdir[3]) {
    if (!cam || !cam->valid) {
        wdir[0] = vdir[0]; wdir[1] = vdir[1]; wdir[2] = vdir[2];
        return;
    }
    float x = vdir[0], y = vdir[1], z = vdir[2];
    wdir[0] = cam->r[0] * x + cam->r[3] * y + cam->r[6] * z;
    wdir[1] = cam->r[1] * x + cam->r[4] * y + cam->r[7] * z;
    wdir[2] = cam->r[2] * x + cam->r[5] * y + cam->r[8] * z;
}

void ws_view_to_world_pos(const WS_CAM *cam, const float vpos[3], float wpos[3]) {
    float d[3];
    ws_view_to_world_dir(cam, vpos, d);
    if (!cam || !cam->valid) {
        wpos[0] = d[0]; wpos[1] = d[1]; wpos[2] = d[2];
        return;
    }
    wpos[0] = cam->pos[0] + d[0];
    wpos[1] = cam->pos[1] + d[1];
    wpos[2] = cam->pos[2] + d[2];
}

void ws_world_to_view_pos(const WS_CAM *cam, const float wpos[3], float vpos[3]) {
    if (!cam || !cam->valid) {
        vpos[0] = wpos[0]; vpos[1] = wpos[1]; vpos[2] = wpos[2];
        return;
    }
    float d[3] = { wpos[0] - cam->pos[0], wpos[1] - cam->pos[1], wpos[2] - cam->pos[2] };
    ws_world_to_view_dir(cam, d, vpos);
}

void ws_sun_from_angles(float azim_deg, float elev_deg, float out[3]) {
    double a = (double)azim_deg * (WS_PI / 180.0);
    double e = (double)elev_deg * (WS_PI / 180.0);
    double ce = cos(e), se = sin(e);
    // Mundo Y-down: elevação positiva aponta para -Y (cima no mundo)
    out[0] = (float)(ce * cos(a));
    out[1] = (float)(-se);
    out[2] = (float)(ce * sin(a));
    ws_norm3_len(out, NULL);
}
