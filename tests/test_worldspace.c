// Testes da conversao entre espaco de vista e mundo (src/worldspace.c)
#include <math.h>
#include <stdio.h>
#include "../src/worldspace.h"

static int g_fail, g_run;
#define CHECK(c) do { g_run++; if (!(c)) { g_fail++; printf("FALHOU %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

static int nearf(float a, float b, float eps) { return fabsf(a - b) <= eps; }

static void build_level_cam(float yaw_deg, const int pos[3], short r[9], int o[3], float sx, float sy) {
    // Camera nivelada no plano XZ (world Y-down => row1 = (0, -1, 0))
    double a = yaw_deg * 3.14159265358979323846 / 180.0;
    double c = cos(a), s = sin(a);
    r[0] = (short)lround(sx * c * 4096.0);
    r[1] = 0;
    r[2] = (short)lround(sx * s * 4096.0);
    r[3] = 0;
    r[4] = (short)lround(sy * (-1.0) * 4096.0);
    r[5] = 0;
    r[6] = (short)lround(s * 4096.0);
    r[7] = 0;
    r[8] = (short)lround((-c) * 4096.0);
    o[0] = -pos[0]; o[1] = -pos[1]; o[2] = -pos[2];
}

int main(void) {
    // 1. Extrai base ortonormal e escalas sx_eff / sy_eff / sz_eff
    short r[9]; int o[3];
    int cam_p[3] = { 1200, -450, 3400 };
    build_level_cam(37.0f, cam_p, r, o, 3.75f, 6.0f);
    WS_CAM cam;
    CHECK(ws_cam_extract(r, o, &cam) == 1);
    CHECK(cam.valid == 1);
    CHECK(nearf(cam.sx_eff, 3.75f, 1e-2f));
    CHECK(nearf(cam.sy_eff, 6.0f, 1e-2f));
    CHECK(nearf(cam.sz_eff, 1.0f, 1e-2f));
    CHECK(nearf(cam.pos[0], 1200.0f, 1e-4f) && nearf(cam.pos[1], -450.0f, 1e-4f) && nearf(cam.pos[2], 3400.0f, 1e-4f));

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            float d = cam.r[i * 3 + 0] * cam.r[j * 3 + 0] +
                      cam.r[i * 3 + 1] * cam.r[j * 3 + 1] +
                      cam.r[i * 3 + 2] * cam.r[j * 3 + 2];
            CHECK(nearf(d, i == j ? 1.0f : 0.0f, 1e-5f));
        }
    }
    float det = cam.r[0] * (cam.r[4] * cam.r[8] - cam.r[5] * cam.r[7]) -
                cam.r[1] * (cam.r[3] * cam.r[8] - cam.r[5] * cam.r[6]) +
                cam.r[2] * (cam.r[3] * cam.r[7] - cam.r[4] * cam.r[6]);
    CHECK(nearf(det, 1.0f, 1e-5f));

    // 2. Ida e volta view <-> world e ws_unproject_view com proporcao 1:1
    float v0[3] = { 123.5f, -45.25f, -678.0f }, w[3], v1[3];
    ws_view_to_world_pos(&cam, v0, w);
    ws_world_to_view_pos(&cam, w, v1);
    CHECK(nearf(v0[0], v1[0], 1e-3f) && nearf(v0[1], v1[1], 1e-3f) && nearf(v0[2], v1[2], 1e-3f));

    float uv_out[3];
    ws_unproject_view(300.0f, 480.0f, -1000.0f, 400.0f, 3.75f, 6.0f, 1.0f, uv_out);
    CHECK(nearf(uv_out[0], 200.0f, 1e-3f) && nearf(uv_out[1], 200.0f, 1e-3f) && nearf(uv_out[2], -1000.0f, 1e-3f));

    // 3. Interpolacao suave e corte de camera
    WS_CAM camA, camB, camMid;
    int posA[3] = { 100, 0, 200 }, posB[3] = { 300, 0, 400 }, posFar[3] = { 6000, 0, 200 };
    build_level_cam(10.0f, posA, r, o, 3.75f, 6.0f);
    CHECK(ws_cam_extract(r, o, &camA) == 1);
    build_level_cam(20.0f, posB, r, o, 3.75f, 6.0f);
    CHECK(ws_cam_extract(r, o, &camB) == 1);
    CHECK(ws_cam_lerp(&camA, &camB, 0.5f, &camMid) == 1);
    CHECK(nearf(camMid.pos[0], 200.0f, 1e-3f) && nearf(camMid.pos[2], 300.0f, 1e-3f));
    float d02 = camMid.r[0] * camMid.r[6] + camMid.r[1] * camMid.r[7] + camMid.r[2] * camMid.r[8];
    CHECK(nearf(d02, 0.0f, 1e-5f));

    // Salto > 3000 unidades: usa B direto sem interpolar
    build_level_cam(10.0f, posFar, r, o, 3.75f, 6.0f);
    CHECK(ws_cam_extract(r, o, &camB) == 1);
    CHECK(ws_cam_lerp(&camA, &camB, 0.5f, &camMid) == 1);
    CHECK(nearf(camMid.pos[0], 6000.0f, 1e-3f));

    // 4. Sol fixo no mundo (Y-down: cima = -Y) e matrizes invalidas
    float sun_w[3];
    ws_sun_from_angles(225.0f, 48.0f, sun_w);
    CHECK(sun_w[1] < -0.5f);

    short zero_r[9] = { 0 };
    CHECK(ws_cam_extract(zero_r, o, &cam) == 0 && cam.valid == 0);

    short mir_r[9];
    build_level_cam(0.0f, cam_p, mir_r, o, 1.0f, 1.0f);
    mir_r[4] = (short)(-mir_r[4]);
    CHECK(ws_cam_extract(mir_r, o, &cam) == 0 && cam.valid == 0);

    // 5. Ida e volta ws_unproject_view -> ws_project_view e reprojecao entre camB e camA
    float scr0[3] = { 180.0f, -90.0f, -1200.0f }, v_unproj[3], scr_rt[3];
    ws_unproject_view(scr0[0], scr0[1], scr0[2], 400.0f, camA.sx_eff, camA.sy_eff, camA.sz_eff, v_unproj);
    CHECK(ws_project_view(v_unproj, 400.0f, camA.sx_eff, camA.sy_eff, camA.sz_eff, scr_rt) == 1);
    CHECK(nearf(scr_rt[0], scr0[0], 1e-3f) && nearf(scr_rt[1], scr0[1], 1e-3f) && nearf(scr_rt[2], scr0[2], 1e-3f));

    build_level_cam(25.0f, posB, r, o, 3.75f, 6.0f);
    CHECK(ws_cam_extract(r, o, &camB) == 1);
    float scrA[3], scrB2[3];
    CHECK(ws_reproject_screen(&camB, 400.0f, &camA, 400.0f, scr0, scrA) == 1);
    CHECK(ws_reproject_screen(&camA, 400.0f, &camB, 400.0f, scrA, scrB2) == 1);
    CHECK(nearf(scrB2[0], scr0[0], 1e-2f) && nearf(scrB2[1], scr0[1], 1e-2f) && nearf(scrB2[2], scr0[2], 1e-2f));

    float behind[3] = { 10.0f, 10.0f, -1.5f };
    CHECK(ws_reproject_screen(&camB, 400.0f, &camA, 400.0f, behind, scrA) == 0);

    // 6. ws_reproject_edge: objeto na borda em B entra vindo de fora do frustum de A (giro de 15 deg)
    int posE[3] = { 1000, 0, 2000 };
    WS_CAM camEA, camEB, camEMid;
    build_level_cam(0.0f, posE, r, o, 3.75f, 6.0f);
    CHECK(ws_cam_extract(r, o, &camEA) == 1);
    build_level_cam(15.0f, posE, r, o, 3.75f, 6.0f);
    CHECK(ws_cam_extract(r, o, &camEB) == 1);
    CHECK(ws_cam_lerp(&camEA, &camEB, 0.5f, &camEMid) == 1);
    float wobj[3] = { -200.0f, 0.0f, 3200.0f }, vA[3], vB[3], vMid[3], pA_ref[3], pB_edge[3], pMid_ref[3], rp_edge[3];
    ws_world_to_view_pos(&camEA, wobj, vA);
    ws_world_to_view_pos(&camEB, wobj, vB);
    ws_world_to_view_pos(&camEMid, wobj, vMid);
    CHECK(ws_project_view(vA, 400.0f, camEA.sx_eff, camEA.sy_eff, camEA.sz_eff, pA_ref) == 1);
    CHECK(ws_project_view(vB, 400.0f, camEB.sx_eff, camEB.sy_eff, camEB.sz_eff, pB_edge) == 1);
    CHECK(ws_project_view(vMid, 400.0f, camEMid.sx_eff, camEMid.sy_eff, camEMid.sz_eff, pMid_ref) == 1);
    CHECK(ws_reproject_edge(&camEB, 400.0f, &camEA, 400.0f, pB_edge, 2.5f, 3000.0f, rp_edge) == 1);
    CHECK(nearf(rp_edge[0], pA_ref[0], 1.0f) && nearf(rp_edge[1], pA_ref[1], 1.0f) && nearf(rp_edge[2], pA_ref[2], 1.0f));
    float dA_edge = -rp_edge[2], dB_edge = -pB_edge[2], dLerp = 0.5f * dA_edge + 0.5f * dB_edge;
    float pHalf[3] = {
        (0.5f * rp_edge[0] * dA_edge + 0.5f * pB_edge[0] * dB_edge) / dLerp,
        (0.5f * rp_edge[1] * dA_edge + 0.5f * pB_edge[1] * dB_edge) / dLerp,
        -dLerp
    };
    CHECK(nearf(pHalf[0], pMid_ref[0], 20.0f) && nearf(pHalf[2], pMid_ref[2], 20.0f));
    CHECK(fabsf(pHalf[0] - pMid_ref[0]) < 0.05f * fabsf(pB_edge[0] - pA_ref[0]));

    // Profundidade perto da camera (-5) aceita com z_min=2.5; sprites (0) e z=-2 rejeitados; salto excessivo rejeitado
    float near_ok[3] = { 10.0f, -5.0f, -5.0f }, spr0[3] = { 10.0f, 10.0f, 0.0f }, spr2[3] = { 10.0f, 10.0f, -2.0f }, rp_fail[3];
    CHECK(ws_reproject_edge(&camEB, 400.0f, &camEA, 400.0f, near_ok, 2.5f, 3000.0f, rp_fail) == 1);
    CHECK(ws_reproject_edge(&camEB, 400.0f, &camEA, 400.0f, spr0, 2.5f, 3000.0f, rp_fail) == 0);
    CHECK(ws_reproject_edge(&camEB, 400.0f, &camEA, 400.0f, spr2, 2.5f, 3000.0f, rp_fail) == 0);
    CHECK(ws_reproject_edge(&camEB, 400.0f, &camEA, 400.0f, pB_edge, 2.5f, 1.0f, rp_fail) == 0);

    printf("test_worldspace: %d/%d verificacoes ok\n", g_run - g_fail, g_run);
    return g_fail != 0;
}
