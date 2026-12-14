// Testes do menu overlay ao vivo (rodados no Linux/MinGW via build.sh)
#include <stdio.h>
#include <string.h>
#include "../src/overlay.h"

static int g_fail, g_run;
#define CHECK(c) do { g_run++; if (!(c)) { g_fail++; printf("FALHOU %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

static void test_catalog_metadata(void) {
    int n = 0;
    const OV_ITEM *items = ov_all_items(&n);
    CHECK(n == OV_ITEM_COUNT && n == 40);
    for (int i = 0; i < n; i++) {
        CHECK(items[i].id == i);
        CHECK(items[i].tab >= 0 && items[i].tab < OV_TAB_COUNT);
        CHECK(items[i].label && items[i].label[0]);
        CHECK(items[i].ini_sec && items[i].ini_sec[0]);
        CHECK(items[i].ini_key && items[i].ini_key[0]);
        CHECK(items[i].step > 0);
        CHECK(items[i].min_v <= items[i].def_v && items[i].def_v <= items[i].max_v);
    }
    const OV_ITEM *tab0[OV_ITEM_COUNT], *tab1[OV_ITEM_COUNT], *tab2[OV_ITEM_COUNT];
    CHECK(ov_tab_items(OV_TAB_LIGHT, tab0, OV_ITEM_COUNT) == 14);
    CHECK(ov_tab_items(OV_TAB_VISUAL, tab1, OV_ITEM_COUNT) == 14);
    CHECK(ov_tab_items(OV_TAB_PAD, tab2, OV_ITEM_COUNT) == 12);
    CHECK(strcmp(ov_tab_name(OV_TAB_LIGHT), "ILUMINACAO") == 0);
    CHECK(strcmp(ov_tab_name(OV_TAB_VISUAL), "VISUAL") == 0);
    CHECK(strcmp(ov_tab_name(OV_TAB_PAD), "CONTROLE") == 0);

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
}

static void test_combo_select_start_and_block(void) {
    OV_STATE st; OV_VALUES v; OV_INPUT in; OV_ACTIONS act;
    ov_init(&st); ov_defaults_all(&v);

    /* Back chega 50 ms antes de Start -> ao completar o combo abre e trava combo_latch */
    memset(&in, 0, sizeof in); in.pad_back = 1;
    ov_step(&st, &v, &in, 1000, &act);
    CHECK(!st.open && !act.toggled_open && !ov_blocks_game_input(&st, 1000));

    in.pad_start = 1;
    ov_step(&st, &v, &in, 1050, &act);
    CHECK(st.open && act.toggled_open && st.combo_latch && ov_blocks_game_input(&st, 1050));

    /* Segurar Select+Start nao re-dispara; soltar apenas Start ainda mantem combo_latch */
    ov_step(&st, &v, &in, 1100, &act);
    CHECK(st.open && !act.toggled_open && st.combo_latch);
    in.pad_start = 0;
    ov_step(&st, &v, &in, 1150, &act);
    CHECK(st.open && st.combo_latch && ov_blocks_game_input(&st, 1150));

    /* Start volta enquanto Back ainda estava segurado -> nao fecha antes de soltar ambos */
    in.pad_start = 1;
    ov_step(&st, &v, &in, 1180, &act);
    CHECK(st.open && !act.toggled_open && st.combo_latch);

    /* Solta os dois -> combo_latch limpa */
    in.pad_back = 0; in.pad_start = 0;
    ov_step(&st, &v, &in, 1220, &act);
    CHECK(st.open && !st.combo_latch);

    /* Start chega 40 ms antes de Back -> fecha o menu e bloqueia input do jogo por 220 ms */
    in.pad_start = 1;
    ov_step(&st, &v, &in, 1300, &act);
    CHECK(st.open);
    in.pad_back = 1;
    ov_step(&st, &v, &in, 1340, &act);
    CHECK(!st.open && act.toggled_open && st.combo_latch);
    CHECK(ov_blocks_game_input(&st, 1340));

    in.pad_back = 0; in.pad_start = 0;
    ov_step(&st, &v, &in, 1400, &act);
    CHECK(!st.combo_latch && ov_blocks_game_input(&st, 1500)); /* 1500 < 1340 + 220 */
    CHECK(!ov_blocks_game_input(&st, 1560));                  /* 1560 >= 1340 + 220 */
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

    /* Abre overlay */
    memset(&in, 0, sizeof in); in.key_toggle = 1;
    ov_step(&st, &v, &in, 100, &act);
    in.key_toggle = 0;
    ov_step(&st, &v, &in, 120, &act);

    /* Abas circulares: 0 -> 2 -> 0 -> 1 */
    in.tab_prev = 1; ov_step(&st, &v, &in, 140, &act); CHECK(st.tab == OV_TAB_PAD && st.cursor == 0 && st.scroll == 0);
    in.tab_prev = 0; ov_step(&st, &v, &in, 160, &act);
    in.tab_next = 1; ov_step(&st, &v, &in, 180, &act); CHECK(st.tab == OV_TAB_LIGHT);
    in.tab_next = 0; ov_step(&st, &v, &in, 200, &act);

    /* Scroll com 14 itens e visible_rows = 10: descer ate o item 13 (Fog End) faz scroll == 4 */
    unsigned t = 300;
    for (int k = 0; k < 13; k++) {
        in.down = 1; ov_step(&st, &v, &in, t, &act); t += 20;
        in.down = 0; ov_step(&st, &v, &in, t, &act); t += 20;
    }
    CHECK(st.cursor == 13 && st.scroll == 4);

    /* Navegar para Neblina Inicio (cursor 12) e subir alem de Neblina Fim respeita fog_end >= fog_start + 500 */
    v.val[OV_LIGHT_FOG_END] = 4000;
    in.up = 1; ov_step(&st, &v, &in, t, &act); t += 20;
    in.up = 0; ov_step(&st, &v, &in, t, &act); t += 20;
    CHECK(st.cursor == 12);
    v.val[OV_LIGHT_FOG_START] = 3750;
    in.right = 1; ov_step(&st, &v, &in, t, &act); t += 20; /* fog_start = 4000 -> fog_end ajustado >= 4500 */
    CHECK(act.changed && v.val[OV_LIGHT_FOG_START] == 4000 && v.val[OV_LIGHT_FOG_END] >= 4500);
    in.right = 0; ov_step(&st, &v, &in, t, &act); t += 20;

    /* Direcao do Sol (cursor 1): wrap 0 <-> 355 + passo 2x + auto-repeat */
    in.down = 0;
    for (int k = 0; k < 11; k++) {
        in.up = 1; ov_step(&st, &v, &in, t, &act); t += 20;
        in.up = 0; ov_step(&st, &v, &in, t, &act); t += 20;
    }
    CHECK(st.cursor == 1);
    v.val[OV_LIGHT_AZIM] = 0;
    in.left = 1; ov_step(&st, &v, &in, t, &act);
    CHECK(act.changed && v.val[OV_LIGHT_AZIM] == 355);
    /* Sem atingir 280 ms nao repete */
    ov_step(&st, &v, &in, t + 150, &act);
    CHECK(!act.changed && v.val[OV_LIGHT_AZIM] == 355);
    /* Depois de 280 ms com fast=1 decrementa 10 */
    in.fast = 1;
    ov_step(&st, &v, &in, t + 280, &act);
    CHECK(act.changed && v.val[OV_LIGHT_AZIM] == 345);
    in.left = 0; in.fast = 0;
    ov_step(&st, &v, &in, t + 320, &act);

    /* Wrap 355 + 5 -> 0 */
    v.val[OV_LIGHT_AZIM] = 355;
    in.right = 1; ov_step(&st, &v, &in, t + 360, &act);
    CHECK(act.changed && v.val[OV_LIGHT_AZIM] == 0);
    in.right = 0; ov_step(&st, &v, &in, t + 380, &act);

    /* Toggle via accept e via right no item 0 */
    in.up = 1; ov_step(&st, &v, &in, t + 400, &act);
    in.up = 0; ov_step(&st, &v, &in, t + 420, &act);
    CHECK(st.cursor == 0 && v.val[OV_LIGHT_ON] == 1);
    in.accept = 1; ov_step(&st, &v, &in, t + 440, &act);
    CHECK(act.changed && v.val[OV_LIGHT_ON] == 0);
    in.accept = 0; ov_step(&st, &v, &in, t + 460, &act);
    in.right = 1; ov_step(&st, &v, &in, t + 480, &act);
    CHECK(act.changed && v.val[OV_LIGHT_ON] == 1);
    in.right = 0; ov_step(&st, &v, &in, t + 500, &act);

    /* Save e Reset de aba sem afetar outra aba */
    v.val[OV_FOV] = 120;         /* aba VISUAL */
    v.val[OV_LIGHT_FOG] = 90;    /* aba LIGHT */
    in.save = 1; ov_step(&st, &v, &in, t + 520, &act);
    CHECK(act.save_ini);
    in.save = 0; ov_step(&st, &v, &in, t + 540, &act);

    in.reset = 1; ov_step(&st, &v, &in, t + 560, &act);
    CHECK(act.changed && v.val[OV_LIGHT_FOG] == 35 && v.val[OV_FOV] == 120 && st.toast[0] != 0);
    CHECK(ov_blocks_game_input(&st, t + 560));
    in.reset = 0; ov_step(&st, &v, &in, t + 3200, &act);
    CHECK(st.toast[0] == 0);
}

int main(void) {
    test_catalog_metadata();
    test_combo_select_start_and_block();
    test_keyboard_toggle_and_cancel_block();
    test_tabs_scroll_and_adjustments();
    printf("test_overlay: %d/%d verificacoes ok\n", g_run - g_fail, g_run);
    return g_fail != 0;
}
