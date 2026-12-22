// Testes do menu overlay ao vivo (rodados no Linux/MinGW via build.sh)
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "../src/overlay.h"

static int g_fail, g_run;
#define CHECK(c) do { g_run++; if (!(c)) { g_fail++; printf("FALHOU %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

static void test_catalog_metadata(void) {
    int n = 0;
    const OV_ITEM *items = ov_all_items(&n);
    CHECK(n == OV_ITEM_COUNT && n == 57 && OV_TAB_COUNT == 4);
    for (int i = 0; i < n; i++) {
        CHECK(items[i].id == i);
        CHECK(items[i].tab >= 0 && items[i].tab < OV_TAB_COUNT);
        CHECK(items[i].label && items[i].label[0]);
        if (i == OV_SYS_PHOTO_HUD || i == OV_SYS_PHOTO_FREEZE) {
            CHECK(items[i].ini_sec == NULL && items[i].ini_key == NULL);
        } else {
            CHECK(items[i].ini_sec && items[i].ini_sec[0]);
            CHECK(items[i].ini_key && items[i].ini_key[0]);
        }
        CHECK(items[i].step > 0);
        CHECK(items[i].min_v <= items[i].def_v && items[i].def_v <= items[i].max_v);
    }
    const OV_ITEM *tab0[OV_ITEM_COUNT], *tab1[OV_ITEM_COUNT], *tab2[OV_ITEM_COUNT], *tab3[OV_ITEM_COUNT];
    CHECK(ov_tab_items(OV_TAB_LIGHT, tab0, OV_ITEM_COUNT) == 22);
    CHECK(ov_tab_items(OV_TAB_VISUAL, tab1, OV_ITEM_COUNT) == 15);
    CHECK(ov_tab_items(OV_TAB_PAD, tab2, OV_ITEM_COUNT) == 12);
    CHECK(ov_tab_items(OV_TAB_SYS, tab3, OV_ITEM_COUNT) == 8);
    CHECK(strcmp(items[OV_SYS_DOUBLE_SIDED].ini_sec, "video") == 0);
    CHECK(strcmp(items[OV_SYS_DOUBLE_SIDED].ini_key, "double_sided_models") == 0);
    CHECK(items[OV_SYS_DOUBLE_SIDED].def_v == 1);
    CHECK(strcmp(items[OV_LIGHT_PRESET].ini_sec, "lighting") == 0);
    CHECK(strcmp(items[OV_LIGHT_PRESET].ini_key, "preset") == 0);
    CHECK(items[OV_LIGHT_PRESET].def_v == 0);
    CHECK(strcmp(items[OV_LIGHT_HIDE_BLOB].ini_sec, "lighting") == 0);
    CHECK(strcmp(items[OV_LIGHT_HIDE_BLOB].ini_key, "hide_blob_shadow") == 0);
    CHECK(items[OV_LIGHT_HIDE_BLOB].def_v == 1);
    CHECK(strcmp(items[OV_PBR_ON].ini_sec, "pbr") == 0 && strcmp(items[OV_PBR_ON].ini_key, "enabled") == 0 && items[OV_PBR_ON].def_v == 1);
    CHECK(strcmp(items[OV_PBR_NORM].ini_sec, "pbr") == 0 && strcmp(items[OV_PBR_NORM].ini_key, "normal_strength") == 0 && items[OV_PBR_NORM].def_v == 75);
    CHECK(strcmp(items[OV_PBR_ROUGH].ini_sec, "pbr") == 0 && strcmp(items[OV_PBR_ROUGH].ini_key, "roughness_scale") == 0 && items[OV_PBR_ROUGH].def_v == 100);
    CHECK(strcmp(items[OV_PBR_AO].ini_sec, "pbr") == 0 && strcmp(items[OV_PBR_AO].ini_key, "ao_strength") == 0 && items[OV_PBR_AO].def_v == 55);
    CHECK(strcmp(items[OV_PBR_SKY].ini_sec, "pbr") == 0 && strcmp(items[OV_PBR_SKY].ini_key, "skybox_hd") == 0 && items[OV_PBR_SKY].def_v == 100);
    CHECK(strcmp(items[OV_PBR_SSR].ini_sec, "pbr") == 0 && strcmp(items[OV_PBR_SSR].ini_key, "water_ssr") == 0 && items[OV_PBR_SSR].def_v == 75);
    CHECK(strcmp(ov_tab_name(OV_TAB_LIGHT), "ILUMINACAO") == 0);
    CHECK(strcmp(ov_tab_name(OV_TAB_VISUAL), "VISUAL") == 0);
    CHECK(strcmp(ov_tab_name(OV_TAB_PAD), "CONTROLE") == 0);
    CHECK(strcmp(ov_tab_name(OV_TAB_SYS), "SISTEMA") == 0);

    OV_VALUES v; ov_defaults_all(&v);
    char buf[64];
    ov_format_value(&items[OV_LIGHT_ON], v.val[OV_LIGHT_ON], buf, sizeof buf);
    CHECK(strcmp(buf, "LIGADO") == 0);
    ov_format_value(&items[OV_LIGHT_SCENERY_SH], v.val[OV_LIGHT_SCENERY_SH], buf, sizeof buf);
    CHECK(strcmp(buf, "DESLIGADO") == 0);
    ov_format_value(&items[OV_LIGHT_AZIM], v.val[OV_LIGHT_AZIM], buf, sizeof buf);
    CHECK(strcmp(buf, "225 deg") == 0);
    ov_format_value(&items[OV_FOV], v.val[OV_FOV], buf, sizeof buf);
    CHECK(strcmp(buf, "100%") == 0);
    ov_format_value(&items[OV_SYS_DOUBLE_SIDED], v.val[OV_SYS_DOUBLE_SIDED], buf, sizeof buf);
    CHECK(strcmp(buf, "LIGADO") == 0);
    ov_format_value(&items[OV_SYS_FPS], v.val[OV_SYS_FPS], buf, sizeof buf);
    CHECK(strcmp(buf, "Monitor") == 0);
    ov_format_value(&items[OV_LIGHT_PRESET], v.val[OV_LIGHT_PRESET], buf, sizeof buf);
    CHECK(strcmp(buf, "Auto (Era)") == 0);
    ov_format_light_preset(0, "Templo", buf, sizeof buf);
    CHECK(strcmp(buf, "Auto (Templo)") == 0);
    ov_format_light_preset(1, "Templo", buf, sizeof buf);
    CHECK(strcmp(buf, "Manual") == 0);
    ov_format_value(&items[OV_LIGHT_HIDE_BLOB], v.val[OV_LIGHT_HIDE_BLOB], buf, sizeof buf);
    CHECK(strcmp(buf, "LIGADO") == 0);

    CHECK(strcmp(items[OV_FX_BLOOM_THR].ini_sec, "postfx") == 0);
    CHECK(strcmp(items[OV_FX_BLOOM_THR].ini_key, "bloom_threshold") == 0);
    CHECK(items[OV_FX_BLOOM_THR].def_v == 70 && items[OV_FX_BLOOM_THR].min_v == 30 && items[OV_FX_BLOOM_THR].max_v == 100);
    ov_format_value(&items[OV_FX_BLOOM_THR], v.val[OV_FX_BLOOM_THR], buf, sizeof buf);
    CHECK(strcmp(buf, "70%") == 0);

    CHECK(strcmp(items[OV_SYS_BORDERLESS].ini_sec, "video") == 0);
    CHECK(strcmp(items[OV_SYS_BORDERLESS].ini_key, "borderless") == 0);
    CHECK(items[OV_SYS_BORDERLESS].def_v == 1);
    ov_format_value(&items[OV_SYS_BORDERLESS], v.val[OV_SYS_BORDERLESS], buf, sizeof buf);
    CHECK(strcmp(buf, "LIGADO") == 0);

    CHECK(strcmp(items[OV_SYS_MONITOR].ini_sec, "video") == 0);
    CHECK(strcmp(items[OV_SYS_MONITOR].ini_key, "monitor") == 0);
    CHECK(items[OV_SYS_MONITOR].def_v == 0);
    ov_format_value(&items[OV_SYS_MONITOR], v.val[OV_SYS_MONITOR], buf, sizeof buf);
    CHECK(strcmp(buf, "Auto (Principal)") == 0);
    ov_format_monitor_value(2, 2, buf, sizeof buf);
    CHECK(strcmp(buf, "Monitor 2") == 0);
    ov_format_monitor_value(5, 2, buf, sizeof buf);
    CHECK(strcmp(buf, "Monitor 2") == 0);

    for (int e = 0; e < 6; e++) {
        float rgb[3] = { 0, 0, 0 };
        ov_era_badge_color(e, rgb);
        CHECK(rgb[0] > 0.1f && rgb[1] > 0.1f && rgb[2] > 0.1f);
    }
}

static void test_combo_select_start_and_block(void) {
    OV_STATE st; OV_VALUES v; OV_INPUT in; OV_ACTIONS act;
    ov_init(&st); ov_defaults_all(&v);

    memset(&in, 0, sizeof in); in.pad_back = 1;
    ov_step(&st, &v, &in, 1000, &act);
    CHECK(!st.open && !act.toggled_open && !ov_blocks_game_input(&st, 1000));

    in.pad_start = 1;
    ov_step(&st, &v, &in, 1050, &act);
    CHECK(st.open && act.toggled_open && st.combo_latch && ov_blocks_game_input(&st, 1050));

    ov_step(&st, &v, &in, 1100, &act);
    CHECK(st.open && !act.toggled_open && st.combo_latch);
    in.pad_start = 0;
    ov_step(&st, &v, &in, 1150, &act);
    CHECK(st.open && st.combo_latch && ov_blocks_game_input(&st, 1150));

    in.pad_start = 1;
    ov_step(&st, &v, &in, 1180, &act);
    CHECK(st.open && !act.toggled_open && st.combo_latch);

    in.pad_back = 0; in.pad_start = 0;
    ov_step(&st, &v, &in, 1220, &act);
    CHECK(st.open && !st.combo_latch);

    in.pad_start = 1;
    ov_step(&st, &v, &in, 1300, &act);
    CHECK(st.open);
    in.pad_back = 1;
    ov_step(&st, &v, &in, 1340, &act);
    CHECK(!st.open && act.toggled_open && st.combo_latch);
    CHECK(ov_blocks_game_input(&st, 1340));

    in.pad_back = 0; in.pad_start = 0;
    ov_step(&st, &v, &in, 1400, &act);
    CHECK(!st.combo_latch && ov_blocks_game_input(&st, 1500));
    CHECK(!ov_blocks_game_input(&st, 1560));
}

static void test_keyboard_toggle_and_cancel_block(void) {
    OV_STATE st; OV_VALUES v; OV_INPUT in; OV_ACTIONS act;
    ov_init(&st); ov_defaults_all(&v);

    memset(&in, 0, sizeof in); in.key_toggle = 1;
    ov_step(&st, &v, &in, 2000, &act);
    CHECK(st.open && act.toggled_open);
    ov_step(&st, &v, &in, 2020, &act);
    CHECK(st.open && !act.toggled_open);
    in.key_toggle = 0;
    ov_step(&st, &v, &in, 2040, &act);

    in.cancel = 1;
    ov_step(&st, &v, &in, 2100, &act);
    CHECK(!st.open && act.toggled_open);
    CHECK(ov_blocks_game_input(&st, 2200));
    CHECK(!ov_blocks_game_input(&st, 2320));
}

static void test_tabs_scroll_and_adjustments(void) {
    OV_STATE st; OV_VALUES v; OV_INPUT in; OV_ACTIONS act;
    ov_init(&st); ov_defaults_all(&v);
    st.visible_rows = 10;

    memset(&in, 0, sizeof in); in.key_toggle = 1;
    ov_step(&st, &v, &in, 100, &act);
    in.key_toggle = 0;
    ov_step(&st, &v, &in, 120, &act);

    /* Abas circulares: 0 -> 3 -> 0 -> 1 -> 2 -> 3 */
    in.tab_prev = 1; ov_step(&st, &v, &in, 140, &act); CHECK(st.tab == OV_TAB_SYS && st.cursor == 0 && st.scroll == 0);
    in.tab_prev = 0; ov_step(&st, &v, &in, 160, &act);
    in.tab_next = 1; ov_step(&st, &v, &in, 180, &act); CHECK(st.tab == OV_TAB_LIGHT);
    in.tab_next = 0; ov_step(&st, &v, &in, 200, &act);

    unsigned t = 300;
    for (int k = 0; k < 15; k++) {
        in.down = 1; ov_step(&st, &v, &in, t, &act); t += 20;
        in.down = 0; ov_step(&st, &v, &in, t, &act); t += 20;
    }
    CHECK(st.cursor == 15 && st.scroll == 6);

    v.val[OV_LIGHT_FOG_END] = 4000;
    in.up = 1; ov_step(&st, &v, &in, t, &act); t += 20;
    in.up = 0; ov_step(&st, &v, &in, t, &act); t += 20;
    CHECK(st.cursor == 14);
    v.val[OV_LIGHT_FOG_START] = 3750;
    in.right = 1; ov_step(&st, &v, &in, t, &act); t += 20;
    CHECK(act.changed && v.val[OV_LIGHT_FOG_START] == 4000 && v.val[OV_LIGHT_FOG_END] >= 4500);
    CHECK(v.val[OV_LIGHT_PRESET] == 1); /* ajuste manual muda perfil para Manual */
    in.right = 0; ov_step(&st, &v, &in, t, &act); t += 20;

    for (int k = 0; k < 12; k++) {
        in.up = 1; ov_step(&st, &v, &in, t, &act); t += 20;
        in.up = 0; ov_step(&st, &v, &in, t, &act); t += 20;
    }
    CHECK(st.cursor == 2);
    v.val[OV_LIGHT_AZIM] = 0;
    in.left = 1; ov_step(&st, &v, &in, t, &act);
    CHECK(act.changed && v.val[OV_LIGHT_AZIM] == 355);
    ov_step(&st, &v, &in, t + 150, &act);
    CHECK(!act.changed && v.val[OV_LIGHT_AZIM] == 355);
    in.fast = 1;
    ov_step(&st, &v, &in, t + 280, &act);
    CHECK(act.changed && v.val[OV_LIGHT_AZIM] == 345);
    in.left = 0; in.fast = 0;
    ov_step(&st, &v, &in, t + 320, &act);

    v.val[OV_LIGHT_AZIM] = 355;
    in.right = 1; ov_step(&st, &v, &in, t + 360, &act);
    CHECK(act.changed && v.val[OV_LIGHT_AZIM] == 0);
    in.right = 0; ov_step(&st, &v, &in, t + 380, &act);

    /* Item 1 = OV_LIGHT_PRESET: cicla 1 -> 0 -> 6 */
    in.up = 1; ov_step(&st, &v, &in, t + 400, &act);
    in.up = 0; ov_step(&st, &v, &in, t + 420, &act);
    CHECK(st.cursor == 1);
    in.left = 1; ov_step(&st, &v, &in, t + 440, &act);
    CHECK(act.changed && v.val[OV_LIGHT_PRESET] == 0);
    in.left = 0; ov_step(&st, &v, &in, t + 460, &act);
    in.left = 1; ov_step(&st, &v, &in, t + 480, &act);
    CHECK(act.changed && v.val[OV_LIGHT_PRESET] == 6);
    in.left = 0; ov_step(&st, &v, &in, t + 500, &act);

    in.up = 1; ov_step(&st, &v, &in, t + 520, &act);
    in.up = 0; ov_step(&st, &v, &in, t + 540, &act);
    CHECK(st.cursor == 0 && v.val[OV_LIGHT_ON] == 1);
    in.accept = 1; ov_step(&st, &v, &in, t + 560, &act);
    CHECK(act.changed && v.val[OV_LIGHT_ON] == 0);
    in.accept = 0; ov_step(&st, &v, &in, t + 580, &act);
    in.right = 1; ov_step(&st, &v, &in, t + 600, &act);
    CHECK(act.changed && v.val[OV_LIGHT_ON] == 1);
    in.right = 0; ov_step(&st, &v, &in, t + 620, &act);

    v.val[OV_FOV] = 120;
    v.val[OV_LIGHT_FOG] = 90;
    in.save = 1; ov_step(&st, &v, &in, t + 640, &act);
    CHECK(act.save_ini);
    in.save = 0; ov_step(&st, &v, &in, t + 660, &act);

    in.reset = 1; ov_step(&st, &v, &in, t + 680, &act);
    CHECK(act.changed && v.val[OV_LIGHT_FOG] == 35 && v.val[OV_FOV] == 120 && st.toast[0] != 0);
    CHECK(ov_blocks_game_input(&st, t + 680));
    in.reset = 0; ov_step(&st, &v, &in, t + 3300, &act);
    CHECK(st.toast[0] == 0);
}

static void test_fps_presets_and_meter(void) {
    CHECK(ov_fps_preset_count() == 8);
    CHECK(ov_fps_preset_at(0) == 0 && ov_fps_preset_at(5) == 144 && ov_fps_preset_at(7) == 240);
    CHECK(ov_fps_preset_step(0, 1) == 30);
    CHECK(ov_fps_preset_step(30, 1) == 60);
    CHECK(ov_fps_preset_step(144, 1) == 165);
    CHECK(ov_fps_preset_step(240, 1) == 240);
    CHECK(ov_fps_preset_step(0, -1) == 0);
    CHECK(ov_fps_preset_step(75, 1) == 90);
    CHECK(ov_fps_preset_step(75, -1) == 60);

    char buf[48];
    ov_format_fps_value(0, 144, buf, sizeof buf);
    CHECK(strcmp(buf, "Monitor (144)") == 0);
    ov_format_fps_value(0, 0, buf, sizeof buf);
    CHECK(strcmp(buf, "Monitor") == 0);
    ov_format_fps_value(120, 144, buf, sizeof buf);
    CHECK(strcmp(buf, "120 FPS") == 0);

    /* Teste de OV_SYS_FPS dentro de ov_step (inclui preservacao de fps=75 no clamp) */
    OV_STATE st; OV_VALUES v; OV_INPUT in; OV_ACTIONS act;
    ov_init(&st); ov_defaults_all(&v);
    v.val[OV_SYS_FPS] = 75;
    ov_clamp_values(&v);
    CHECK(v.val[OV_SYS_FPS] == 75);

    memset(&in, 0, sizeof in); in.key_toggle = 1;
    ov_step(&st, &v, &in, 100, &act);
    in.key_toggle = 0; ov_step(&st, &v, &in, 120, &act);
    in.tab_prev = 1; ov_step(&st, &v, &in, 140, &act); /* aba SISTEMA */
    in.tab_prev = 0; ov_step(&st, &v, &in, 160, &act);
    in.down = 1; ov_step(&st, &v, &in, 180, &act);     /* item OV_SYS_FPS */
    in.down = 0; ov_step(&st, &v, &in, 200, &act);
    in.right = 1; ov_step(&st, &v, &in, 220, &act);
    CHECK(act.changed && v.val[OV_SYS_FPS] == 90);
    in.right = 0; ov_step(&st, &v, &in, 240, &act);

    /* Teste de OV_SYS_MONITOR com monitor_count=2: cicla 0 -> 1 -> 2 -> 0 e 0 -> 2 */
    st.monitor_count = 2;
    in.down = 1; ov_step(&st, &v, &in, 260, &act); /* OV_SYS_HUD_SHADOW */
    in.down = 0; ov_step(&st, &v, &in, 280, &act);
    in.down = 1; ov_step(&st, &v, &in, 300, &act); /* OV_SYS_DOUBLE_SIDED */
    in.down = 0; ov_step(&st, &v, &in, 320, &act);
    in.down = 1; ov_step(&st, &v, &in, 340, &act); /* OV_SYS_BORDERLESS */
    in.down = 0; ov_step(&st, &v, &in, 360, &act);
    in.down = 1; ov_step(&st, &v, &in, 380, &act); /* OV_SYS_MONITOR */
    in.down = 0; ov_step(&st, &v, &in, 400, &act);
    CHECK(st.cursor == 5 && v.val[OV_SYS_MONITOR] == 0);
    in.right = 1; ov_step(&st, &v, &in, 420, &act);
    CHECK(act.changed && v.val[OV_SYS_MONITOR] == 1);
    in.right = 0; ov_step(&st, &v, &in, 440, &act);
    in.right = 1; ov_step(&st, &v, &in, 460, &act);
    CHECK(act.changed && v.val[OV_SYS_MONITOR] == 2);
    in.right = 0; ov_step(&st, &v, &in, 480, &act);
    in.right = 1; ov_step(&st, &v, &in, 500, &act);
    CHECK(act.changed && v.val[OV_SYS_MONITOR] == 0);
    in.right = 0; ov_step(&st, &v, &in, 520, &act);
    in.left = 1; ov_step(&st, &v, &in, 540, &act);
    CHECK(act.changed && v.val[OV_SYS_MONITOR] == 2);

    /* Medidor de FPS + 1% low */
    OV_FPS_METER m; ov_fps_init(&m);
    CHECK(!m.ready);
    unsigned now = 1000;
    for (int i = 0; i < 100; i++) {
        ov_fps_sample(&m, 10.0f, now);
        now += 10;
    }
    CHECK(m.ready);
    CHECK(fabsf(m.disp_fps - 100.0f) < 0.5f);
    CHECK(fabsf(m.disp_low1 - 100.0f) < 0.5f);
    CHECK(fabsf(m.disp_ms - 10.0f) < 0.1f);

    /* Injeta 2 quedas de 50 ms e um stall de 1500 ms (stall ignorado) */
    ov_fps_sample(&m, 50.0f, now + 50);
    ov_fps_sample(&m, 1500.0f, now + 1550); /* deve ser ignorado */
    ov_fps_sample(&m, 50.0f, now + 1850);
    CHECK(m.disp_low1 < 25.0f && m.disp_low1 > 15.0f);
    CHECK(m.disp_fps > 80.0f);
}

int main(void) {
    test_catalog_metadata();
    test_combo_select_start_and_block();
    test_keyboard_toggle_and_cancel_block();
    test_tabs_scroll_and_adjustments();
    test_fps_presets_and_meter();
    printf("test_overlay: %d/%d verificacoes ok\n", g_run - g_fail, g_run);
    return g_fail != 0;
}
