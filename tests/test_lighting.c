// Testes do shadow map em espaco de mundo e sombreamento Wind Waker HD (src/lighting.c)
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "../src/worldspace.h"
#include "../src/lighting.h"

static GR_CMD L_cmd[512];
static int L_n;

static void lput(unsigned op, unsigned u0, unsigned u1, double a, double b, double c, double d) {
    GR_CMD *k = &L_cmd[L_n++];
    memset(k, 0, sizeof *k);
    k->op = op; k->u[0] = u0; k->u[1] = u1;
    k->d[0] = a; k->d[1] = b; k->d[2] = c; k->d[3] = d;
}

static void emit_vtx(float vx, float vy, float z, float K, float sx, float sy) {
    double D = z >= 0.0f ? (double)(z + 1.0f) : (double)(-z);
    lput(GR_VERTEX, 0, 0, vx * K * sx / D, vy * K * sy / D, z, 1.0);
}

static void emit_tri_at(float cx, float cy, float cz, float half, float r, float g, float b, float a) {
    lput(GR_COLOR, 0, 0, r, g, b, a);
    lput(GR_BEGIN, 4, 0, 0, 0, 0, 0);
    emit_vtx(cx - half, cy, cz, 400.0f, 3.75f, 6.0f);
    emit_vtx(cx + half, cy, cz, 400.0f, 3.75f, 6.0f);
    emit_vtx(cx, cy + half, cz, 400.0f, 3.75f, 6.0f);
    lput(GR_END, 0, 0, 0, 0, 0, 0);
}

static void emit_quad_at(float cx, float cy, float cz, float half, float r, float g, float b, float a) {
    lput(GR_COLOR, 0, 0, r, g, b, a);
    lput(GR_BEGIN, 7, 0, 0, 0, 0, 0);
    emit_vtx(cx - half, cy - half, cz, 400.0f, 3.75f, 6.0f);
    emit_vtx(cx + half, cy - half, cz, 400.0f, 3.75f, 6.0f);
    emit_vtx(cx + half, cy + half, cz, 400.0f, 3.75f, 6.0f);
    emit_vtx(cx - half, cy + half, cz, 400.0f, 3.75f, 6.0f);
    lput(GR_END, 0, 0, 0, 0, 0, 0);
}

static int g_fail, g_run;
#define CHECK(c) do { g_run++; if (!(c)) { g_fail++; printf("FALHOU %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

static int nearf(float a, float b, float eps) { return fabsf(a - b) <= eps; }

static void build_cam(float yaw_deg, const int pos[3], WS_CAM *out) {
    double a = yaw_deg * 3.14159265358979323846 / 180.0;
    double c = cos(a), s = sin(a);
    short r[9] = {
        (short)lround(3.75 * c * 4096.0), 0, (short)lround(3.75 * s * 4096.0),
        0, (short)lround(-6.0 * 4096.0), 0,
        (short)lround(s * 4096.0), 0, (short)lround(-c * 4096.0)
    };
    int o[3] = { -pos[0], -pos[1], -pos[2] };
    ws_cam_extract(r, o, out);
}

static void mul_mat4_pt(const float m[16], const float p[3], float out[3]) {
    out[0] = m[0] * p[0] + m[4] * p[1] + m[8]  * p[2] + m[12];
    out[1] = m[1] * p[0] + m[5] * p[1] + m[9]  * p[2] + m[13];
    out[2] = m[2] * p[0] + m[6] * p[1] + m[10] * p[2] + m[14];
}

int main(void) {
    WS_CAM cam;
    int pos[3] = { 0, -500, 0 };
    build_cam(0.0f, pos, &cam);

    // 1. Parametros invalidos falham com seguranca
    LIGHT_FRAME lf;
    CHECK(light_build_frame(NULL, 225.0f, 48.0f, 2600.0f, 1170.0f, 12000.0f, 2048, &lf) == 0);
    CHECK(light_build_frame(&cam, 225.0f, 48.0f, 0.0f, 1170.0f, 12000.0f, 2048, &lf) == 0);
    CHECK(light_build_frame(&cam, 225.0f, 48.0f, 2600.0f, 1170.0f, 12000.0f, 0, &lf) == 0);

    // 2. Telhado acima do chao em mundo Y-down vence o depth test do shadow map (ndc_z menor)
    CHECK(light_build_frame(&cam, 225.0f, 48.0f, 2600.0f, 1000.0f, 12000.0f, 2048, &lf) == 1);
    CHECK(lf.valid == 1 && lf.texel_world > 2.0f && lf.texel_world < 3.0f);

    float roof_w[3] = { 100.0f, -600.0f, 1000.0f };   // Y-down: -600 eh alto (acima do chao)
    float ground_w[3] = { 100.0f, 0.0f, 1000.0f };
    float roof_v[3], ground_v[3], roof_ndc[3], ground_ndc[3];
    ws_world_to_view_pos(&cam, roof_w, roof_v);
    ws_world_to_view_pos(&cam, ground_w, ground_v);
    mul_mat4_pt(lf.light_mat, roof_v, roof_ndc);
    mul_mat4_pt(lf.light_mat, ground_v, ground_ndc);
    CHECK(roof_ndc[2] < ground_ndc[2]);               // telhado mais perto do sol => z_ndc menor para GL_LESS

    // 3. Direcao do sol em vista acompanha rotacao da camera de 90 graus mantendo altura
    WS_CAM cam90; LIGHT_FRAME lf90;
    build_cam(90.0f, pos, &cam90);
    CHECK(light_build_frame(&cam90, 225.0f, 48.0f, 2600.0f, 1000.0f, 12000.0f, 2048, &lf90) == 1);
    CHECK(nearf(lf.sun_view[1], lf90.sun_view[1], 1e-3f));
    float d0 = lf.sun_view[0] * lf90.sun_view[0] + lf.sun_view[2] * lf90.sun_view[2];
    // Horizontal components rotated 90 deg -> horizontal dot product ~ 0
    CHECK(fabsf(d0) < 0.05f);

    // 4. Sombreamento cartoon Wind Waker HD: identidade em 0/0, frente quente, sombra azulada fria, rim na borda
    float base[3] = { 0.8f, 0.8f, 0.8f }, out[3], lit[3], dark[3], grazed[3];
    float L[3] = { 0.0f, 0.6f, 0.8f }, up[3] = { 0.0f, 1.0f, 0.0f };
    float n_lit[3] = { 0.0f, 0.6f, 0.8f }, n_dark[3] = { 0.0f, -0.6f, -0.8f }, v[3] = { 0.0f, 0.0f, 1.0f };
    float n_edge[3] = { 0.99f, 0.0f, 0.141f };

    light_shade_cartoon(base, n_lit, v, L, up, 0.0f, 0.0f, out);
    CHECK(nearf(out[0], 0.8f, 1e-5f) && nearf(out[1], 0.8f, 1e-5f) && nearf(out[2], 0.8f, 1e-5f));

    light_shade_cartoon(base, n_lit, v, L, up, 0.8f, 0.0f, lit);
    light_shade_cartoon(base, n_dark, v, L, up, 0.8f, 0.0f, dark);
    CHECK(lit[0] > dark[0] && lit[0] >= lit[2]);       // lado do sol mais claro e quente
    CHECK(dark[2] > dark[0] + 0.05f);                  // lado da sombra puxado para azul frio do ceu

    light_shade_cartoon(base, n_edge, v, L, up, 0.6f, 0.9f, grazed);
    light_shade_cartoon(base, n_edge, v, L, up, 0.6f, 0.0f, out);
    CHECK(grazed[0] > out[0] && grazed[1] > out[1] && grazed[2] > out[2]);   // rim light clareia silhueta
    CHECK(grazed[0] <= 1.0f && grazed[1] <= 1.0f && grazed[2] <= 1.0f);

    // 5. Luzes dinamicas por emissivo aditivo (Etapa 2)
    LIGHT_PT pts[LIGHT_MAX_PTS];
    // Triangulo e quad aditivos em 3D + itens descartaveis (nao aditivo, z=0, atras da camera, enorme, apos clear do HUD)
    L_n = 0;
    lput(GR_ENABLE, 0x0BE2, 0, 0, 0, 0, 0);
    lput(GR_BLENDFUNC, 0x0302, 1 /* GL_ONE */, 0, 0, 0, 0);
    emit_tri_at(100.0f, 50.0f, -600.0f, 30.0f, 1.0f, 0.5f, 0.0f, 1.0f);
    emit_quad_at(-400.0f, -80.0f, -900.0f, 45.0f, 0.2f, 0.6f, 1.0f, 1.0f);
    // Nao aditivo: fora
    lput(GR_BLENDFUNC, 0x0302, 0x0303 /* GL_ONE_MINUS_SRC_ALPHA */, 0, 0, 0, 0);
    emit_quad_at(500.0f, 0.0f, -500.0f, 30.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    // Volta aditivo mas fora dos limites (z=0, atras da camera, span > 1200)
    lput(GR_BLENDFUNC, 0x0302, 1, 0, 0, 0, 0);
    emit_tri_at(0.0f, 0.0f, 0.0f, 20.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    emit_tri_at(0.0f, 0.0f, 5.0f, 20.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    emit_quad_at(0.0f, 0.0f, -500.0f, 1500.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    // Apos glClear(GL_DEPTH_BUFFER_BIT) do HUD: fora
    lput(GR_CLEAR, 0x0100, 0, 0, 0, 0, 0);
    emit_quad_at(0.0f, 0.0f, -300.0f, 30.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    int npt = light_collect_emissives(L_cmd, L_n, NULL, 400.0f, 3.75f, 6.0f, 1.0f, pts, LIGHT_MAX_PTS);
    CHECK(npt == 2);
    int has_orange = 0, has_blue = 0;
    for (int k = 0; k < npt; k++) {
        if (nearf(pts[k].col[0], 1.0f, 1e-3f) && nearf(pts[k].col[1], 0.5f, 1e-3f) && nearf(pts[k].col[2], 0.0f, 1e-3f)) has_orange = 1;
        if (nearf(pts[k].col[2], 1.0f, 1e-3f) && nearf(pts[k].col[1], 0.6f, 1e-3f) && nearf(pts[k].col[0], 0.2f, 1e-3f)) has_blue = 1;
    }
    CHECK(has_orange && has_blue);

    // Agrupamento de particulas proximas (< 220 u) em um unico foco
    L_n = 0;
    lput(GR_ENABLE, 0x0BE2, 0, 0, 0, 0, 0);
    lput(GR_BLENDFUNC, 0x0302, 1, 0, 0, 0, 0);
    emit_quad_at(200.0f, 0.0f, -800.0f, 30.0f, 1.0f, 0.4f, 0.1f, 1.0f);
    emit_quad_at(260.0f, 20.0f, -820.0f, 30.0f, 1.0f, 0.6f, 0.2f, 1.0f);
    npt = light_collect_emissives(L_cmd, L_n, NULL, 400.0f, 3.75f, 6.0f, 1.0f, pts, LIGHT_MAX_PTS);
    CHECK(npt == 1 && pts[0].radius >= 260.0f && pts[0].radius <= 750.0f);

    // Respeita limite cap e prioriza mais proximos/intensos
    L_n = 0;
    lput(GR_ENABLE, 0x0BE2, 0, 0, 0, 0, 0);
    lput(GR_BLENDFUNC, 0x0302, 1, 0, 0, 0, 0);
    for (int k = 0; k < 12; k++) {
        emit_quad_at(0.0f, 0.0f, -400.0f - k * 300.0f, 35.0f, 1.0f, 0.7f, 0.2f, 1.0f);
    }
    npt = light_collect_emissives(L_cmd, L_n, NULL, 400.0f, 3.75f, 6.0f, 1.0f, pts, 4);
    CHECK(npt == 4 && fabsf(pts[0].pos[2]) < fabsf(pts[3].pos[2]));

    // 6. Deteccao automatica de era por caminho .BZE e indice de fase (tabela 0x4cddc8)
    CHECK(light_era_from_bze("..\\BZE\\GRANNY.BZE;1") == LIGHT_ERA_DEFAULT);
    CHECK(light_era_from_bze("..\\bze\\zoo.bze") == LIGHT_ERA_DEFAULT);
    CHECK(light_era_from_bze("..\\BZE\\FWCA01.BZE;1") == LIGHT_ERA_DEFAULT);
    CHECK(light_era_from_bze("..\\BZE\\AZCA01.BZE;1") == LIGHT_ERA_AZTEC_OUT);
    CHECK(light_era_from_bze("..\\BZE\\AZR01.BZE;1") == LIGHT_ERA_AZTEC_TEMPLE);
    CHECK(light_era_from_bze("..\\BZE\\AZQ01.BZE;1") == LIGHT_ERA_AZTEC_TEMPLE);
    CHECK(light_era_from_bze("..\\BZE\\AZBOSS01.BZE;1") == LIGHT_ERA_AZTEC_TEMPLE);
    CHECK(light_era_from_bze("..\\BZE\\AZCASG03.BZE;1") == LIGHT_ERA_AZTEC_TEMPLE);
    CHECK(light_era_from_bze("..\\BZE\\VICA01.BZE;1") == LIGHT_ERA_VIKING);
    CHECK(light_era_from_bze("..\\BZE\\ARCA02.BZE;1") == LIGHT_ERA_ARABIAN);
    CHECK(light_era_from_bze("..\\BZE\\TRCA01.BZE;1") == LIGHT_ERA_TRANSYLVANIA);
    CHECK(light_era_from_bze("..\\BZE\\LOADING.BZE;1") == -1);
    CHECK(light_era_from_bze("..\\BZE\\TITLE.BZE;1") == -1);
    CHECK(light_era_from_bze("..\\BZE\\CCINTRO.BZE;1") == -1);
    CHECK(light_era_from_bze("..\\BZE\\MUSIC.XA;1") == -1);

    CHECK(light_era_from_level(4) == LIGHT_ERA_DEFAULT);
    CHECK(light_era_from_level(6) == LIGHT_ERA_AZTEC_OUT);
    CHECK(light_era_from_level(7) == LIGHT_ERA_AZTEC_TEMPLE);
    CHECK(light_era_from_level(12) == LIGHT_ERA_AZTEC_TEMPLE);
    CHECK(light_era_from_level(13) == LIGHT_ERA_AZTEC_TEMPLE);
    CHECK(light_era_from_level(15) == LIGHT_ERA_AZTEC_TEMPLE);
    CHECK(light_era_from_level(17) == LIGHT_ERA_VIKING);
    CHECK(light_era_from_level(28) == LIGHT_ERA_ARABIAN);
    CHECK(light_era_from_level(55) == LIGHT_ERA_TRANSYLVANIA);
    CHECK(light_era_from_level(0) == -1 && light_era_from_level(1) == -1);
    CHECK(light_era_from_level(83) == -1 && light_era_from_level(-1) == -1);

    // 7. Perfis de iluminacao e tingimento cartoon por era
    LIGHT_PROFILE prof, manual;
    memset(&manual, 0, sizeof manual);
    manual.sun_azim = 180; manual.sun_elev = 50; manual.sun_str = 66;
    manual.shadows = 77; manual.emis = 55; manual.water = 44;
    manual.gold = 33; manual.spec = 22; manual.fog = 11;
    manual.fog_start = 2000; manual.fog_end = 9000;

    light_profile_for_preset(LIGHT_PRESET_AUTO, LIGHT_ERA_AZTEC_TEMPLE, &manual, &prof);
    CHECK(prof.sun_str <= 40 && prof.emis >= 85);

    light_profile_for_preset(LIGHT_PRESET_ARABIAN, LIGHT_ERA_DEFAULT, &manual, &prof);
    CHECK(prof.sun_tint[0] > prof.sun_tint[2]);

    light_profile_for_preset(LIGHT_PRESET_TRANSYLVANIA, LIGHT_ERA_DEFAULT, &manual, &prof);
    CHECK(prof.sun_tint[2] > prof.sun_tint[0]);

    light_profile_for_preset(LIGHT_PRESET_VIKING, LIGHT_ERA_DEFAULT, &manual, &prof);
    CHECK(prof.fog >= 40 && prof.water >= 70);

    light_profile_for_preset(LIGHT_PRESET_DEFAULT, LIGHT_ERA_TRANSYLVANIA, &manual, &prof);
    CHECK(prof.sun_azim == 225 && prof.sun_str == 70);

    light_profile_for_preset(LIGHT_PRESET_MANUAL, LIGHT_ERA_AZTEC_TEMPLE, &manual, &prof);
    CHECK(prof.sun_azim == 180 && prof.shadows == 77 && prof.sun_tint[0] > 1.0f);

    float neu[3], warm[3], cool[3];
    light_shade_cartoon_tinted(base, n_lit, v, L, up, 0.8f, 0.0f, NULL, NULL, neu);
    CHECK(nearf(neu[0], lit[0], 1e-5f) && nearf(neu[1], lit[1], 1e-5f) && nearf(neu[2], lit[2], 1e-5f));
    LIGHT_PROFILE p_arab, p_tran;
    light_profile_for_era(LIGHT_ERA_ARABIAN, &p_arab);
    light_profile_for_era(LIGHT_ERA_TRANSYLVANIA, &p_tran);
    light_shade_cartoon_tinted(base, n_lit, v, L, up, 0.8f, 0.0f, p_arab.sun_tint, p_arab.shadow_tint, warm);
    light_shade_cartoon_tinted(base, n_lit, v, L, up, 0.8f, 0.0f, p_tran.sun_tint, p_tran.shadow_tint, cool);
    CHECK(warm[0] > cool[0] && cool[2] > warm[2]);
    CHECK(p_tran.sun_tint[0] < 0.60f && p_tran.sun_tint[2] > p_tran.sun_tint[0] && p_tran.fog_tint[0] < 0.20f);
    CHECK(p_tran.shadow_tint[2] > p_tran.shadow_tint[0] && p_tran.shadow_tint[0] >= 0.15f);
    CHECK(cool[1] > 0.60f);

    // 8. Nevoa atmosferica gotica estritamente na Transilvania (sem vazamento)
    LIGHT_GOTHIC_FOG gf;
    CHECK(light_gothic_fog_for_state(LIGHT_PRESET_AUTO, LIGHT_ERA_TRANSYLVANIA, 68, &gf) == 1);
    CHECK(gf.enabled == 1 && nearf(gf.fog_start, 950.0f, 1e-3f) && nearf(gf.fog_end, 5000.0f, 1e-3f) && gf.fog_density > 0.50f);
    CHECK(light_gothic_fog_for_state(LIGHT_PRESET_TRANSYLVANIA, LIGHT_ERA_DEFAULT, 68, &gf) == 1 && gf.enabled == 1);
    CHECK(light_gothic_fog_for_state(LIGHT_PRESET_AUTO, LIGHT_ERA_DEFAULT, 35, &gf) == 0 && gf.enabled == 0 && nearf(gf.fog_density, 0.0f, 1e-5f));
    CHECK(light_gothic_fog_for_state(LIGHT_PRESET_AUTO, LIGHT_ERA_AZTEC_OUT, 32, &gf) == 0 && gf.enabled == 0);
    CHECK(light_gothic_fog_for_state(LIGHT_PRESET_AUTO, LIGHT_ERA_AZTEC_TEMPLE, 22, &gf) == 0 && gf.enabled == 0);
    CHECK(light_gothic_fog_for_state(LIGHT_PRESET_AUTO, LIGHT_ERA_VIKING, 48, &gf) == 0 && gf.enabled == 0);
    CHECK(light_gothic_fog_for_state(LIGHT_PRESET_AUTO, LIGHT_ERA_ARABIAN, 38, &gf) == 0 && gf.enabled == 0);
    CHECK(light_gothic_fog_for_state(LIGHT_PRESET_MANUAL, LIGHT_ERA_TRANSYLVANIA, 68, &gf) == 0 && gf.enabled == 0);
    CHECK(light_gothic_fog_for_state(LIGHT_PRESET_AUTO, LIGHT_ERA_TRANSYLVANIA, 0, &gf) == 0 && gf.enabled == 0);

    // 9. Registro das janelas e portas emissivas da Transilvania
    for (int i = 0; i < LIGHT_TR_EMIS_COUNT; i++) {
        unsigned long long h = light_tr_emis_hash(i);
        CHECK(h != 0ULL && light_tr_emis_slot(h) == i);
    }
    CHECK(light_tr_emis_hash(-1) == 0ULL && light_tr_emis_hash(LIGHT_TR_EMIS_COUNT) == 0ULL);
    CHECK(light_tr_emis_slot(0ULL) == -1);
    CHECK(light_tr_emis_slot(0xd1236ccb87b10a75ULL) == -1);
    CHECK(light_tr_emis_slot(0x3681cdecf06a4bc1ULL) == -1);

    printf("test_lighting: %d/%d verificacoes ok\n", g_run - g_fail, g_run);
    return g_fail != 0;
}
