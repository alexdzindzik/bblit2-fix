// Lógica pura do menu overlay ao vivo (sem dependências de SO/OpenGL)
#include "overlay.h"
#include <stdio.h>
#include <string.h>

static const OV_ITEM k_items[OV_ITEM_COUNT] = {
    /* Aba 0: ILUMINACAO */
    { OV_TAB_LIGHT, OV_LIGHT_ON,        "Iluminacao Cartoon", "lighting", "enabled",          OV_TOGGLE,    0,     1,    1,     1, "" },
    { OV_TAB_LIGHT, OV_LIGHT_PRESET,    "Perfil de Luz",      "lighting", "preset",           OV_CHOICE,    0,     6,    1,     0, "" },
    { OV_TAB_LIGHT, OV_LIGHT_AZIM,      "Direcao do Sol",     "lighting", "sun_azimuth",      OV_ANGLE,     0,   359,    5,   225, " deg" },
    { OV_TAB_LIGHT, OV_LIGHT_ELEV,      "Altura do Sol",      "lighting", "sun_elevation",    OV_SLIDER,   10,    85,    2,    48, " deg" },
    { OV_TAB_LIGHT, OV_LIGHT_SUN_STR,   "Forca do Sol",       "lighting", "sun_strength",     OV_SLIDER,    0,   100,    5,    70, "%" },
    { OV_TAB_LIGHT, OV_LIGHT_SHADOWS,   "Sombras Reais",      "lighting", "shadows",          OV_SLIDER,    0,   100,    5,    70, "%" },
    { OV_TAB_LIGHT, OV_LIGHT_SM_RADIUS, "Raio das Sombras",   "lighting", "shadow_radius",    OV_SLIDER, 1000,  6000,  200,  1800, "" },
    { OV_TAB_LIGHT, OV_LIGHT_SCENERY_SH,"Sombras do Cenario", "lighting", "scenery_shadows",  OV_TOGGLE,    0,     1,    1,     0, "" },
    { OV_TAB_LIGHT, OV_LIGHT_HIDE_BLOB, "Ocultar Sombra PS1", "lighting", "hide_blob_shadow", OV_TOGGLE,    0,     1,    1,     1, "" },
    { OV_TAB_LIGHT, OV_LIGHT_EMIS,      "Luzes Emissivas",    "lighting", "emissive_lights",  OV_SLIDER,    0,   100,    5,    65, "%" },
    { OV_TAB_LIGHT, OV_LIGHT_WATER,     "Reflexos na Agua",   "lighting", "water_effects",    OV_SLIDER,    0,   100,    5,    60, "%" },
    { OV_TAB_LIGHT, OV_LIGHT_GOLD,      "Brilho no Ouro",     "lighting", "gold_sheen",       OV_SLIDER,    0,   100,    5,    40, "%" },
    { OV_TAB_LIGHT, OV_LIGHT_SPEC,      "Brilho Especular",   "lighting", "specular",         OV_SLIDER,    0,   100,    5,    30, "%" },
    { OV_TAB_LIGHT, OV_LIGHT_FOG,       "Neblina",            "lighting", "fog",              OV_SLIDER,    0,   100,    5,    35, "%" },
    { OV_TAB_LIGHT, OV_LIGHT_FOG_START, "Neblina Inicio",     "lighting", "fog_start",        OV_SLIDER,  500, 10000,  250,  2400, "" },
    { OV_TAB_LIGHT, OV_LIGHT_FOG_END,   "Neblina Fim",        "lighting", "fog_end",          OV_SLIDER, 4000, 30000, 1000, 16000, "" },
    { OV_TAB_LIGHT, OV_PBR_ON,          "Evolucao PBR",       "pbr",      "enabled",          OV_TOGGLE,    0,     1,    1,     1, "" },
    { OV_TAB_LIGHT, OV_PBR_NORM,        "Forca Normal PBR",   "pbr",      "normal_strength",  OV_SLIDER,    0,   150,    5,    75, "%" },
    { OV_TAB_LIGHT, OV_PBR_ROUGH,       "Escala Rugosidade",  "pbr",      "roughness_scale",  OV_SLIDER,   50,   200,    5,   100, "%" },
    { OV_TAB_LIGHT, OV_PBR_AO,          "AO de Textura PBR",  "pbr",      "ao_strength",      OV_SLIDER,    0,   100,    5,    55, "%" },
    { OV_TAB_LIGHT, OV_PBR_SKY,         "Skybox HD por Era",  "pbr",      "skybox_hd",        OV_SLIDER,    0,   100,   10,   100, "%" },
    { OV_TAB_LIGHT, OV_PBR_SSR,         "Reflexo Agua (SSR)", "pbr",      "water_ssr",        OV_SLIDER,    0,   100,    5,    75, "%" },

    /* Aba 1: VISUAL */
    { OV_TAB_VISUAL, OV_FOV,            "Campo de Visao (FOV)", "video",  "fov",              OV_SLIDER,   75,   140,    5,   100, "%" },
    { OV_TAB_VISUAL, OV_TOON_OUTLINE,   "Contorno Cartoon",     "toon",   "outline",          OV_TOGGLE,    0,     1,    1,     1, "" },
    { OV_TAB_VISUAL, OV_TOON_WIDTH,     "Espessura Contorno",   "toon",   "outline_width",    OV_SLIDER,    1,     6,    1,     2, " px" },
    { OV_TAB_VISUAL, OV_TOON_STRENGTH,  "Forca Contorno",       "toon",   "outline_strength", OV_SLIDER,    0,   100,    5,    85, "%" },
    { OV_TAB_VISUAL, OV_TOON_VOLUME,    "Volume 3D",            "toon",   "volume",           OV_SLIDER,    0,   100,    5,    60, "%" },
    { OV_TAB_VISUAL, OV_TOON_RIM,       "Brilho de Borda (Rim)","toon",   "rim",              OV_SLIDER,    0,   100,    5,    30, "%" },
    { OV_TAB_VISUAL, OV_TOON_BOUNCE,    "Luz Rebatida",         "toon",   "bounce_light",     OV_SLIDER,    0,   100,    5,    40, "%" },
    { OV_TAB_VISUAL, OV_FX_ON,          "Pos-Processamento",    "postfx", "enabled",          OV_TOGGLE,    0,     1,    1,     1, "" },
    { OV_TAB_VISUAL, OV_FX_BLOOM,       "Bloom",                "postfx", "bloom",            OV_SLIDER,    0,   100,    5,    25, "%" },
    { OV_TAB_VISUAL, OV_FX_BLOOM_THR,   "Limiar do Bloom",      "postfx", "bloom_threshold",  OV_SLIDER,   30,   100,    5,    70, "%" },
    { OV_TAB_VISUAL, OV_FX_SHARPEN,     "Nitidez (CAS)",        "postfx", "sharpen",          OV_SLIDER,    0,   100,    5,    40, "%" },
    { OV_TAB_VISUAL, OV_FX_SATURATION,  "Saturacao",            "postfx", "saturation",       OV_SLIDER,   50,   200,    5,   110, "%" },
    { OV_TAB_VISUAL, OV_FX_CONTRAST,    "Contraste",            "postfx", "contrast",         OV_SLIDER,   50,   150,    5,   105, "%" },
    { OV_TAB_VISUAL, OV_FX_BRIGHTNESS,  "Brilho (Gama)",        "postfx", "brightness",       OV_SLIDER,   50,   200,    5,   100, "%" },
    { OV_TAB_VISUAL, OV_FX_VIGNETTE,    "Vinheta",              "postfx", "vignette",         OV_SLIDER,    0,   100,    5,    20, "%" },

    /* Aba 2: CONTROLE */
    { OV_TAB_PAD, OV_PAD_ANALOG,        "Analogico 360 Nativo", "pad", "analog_stick",           OV_TOGGLE,   0,   1,  1,   1, "" },
    { OV_TAB_PAD, OV_PAD_DEADZONE,      "Zona Morta Esq.",      "pad", "analog_deadzone",        OV_SLIDER,   0,  50,  1,  15, "%" },
    { OV_TAB_PAD, OV_PAD_CURVE,         "Curva Analogico Esq.", "pad", "analog_curve",           OV_SLIDER, 100, 250,  5, 135, "%" },
    { OV_TAB_PAD, OV_PAD_RUMBLE,        "Vibracao (Rumble)",    "pad", "rumble",                 OV_SLIDER,   0, 100,  5, 100, "%" },
    { OV_TAB_PAD, OV_CAM_ANALOG,        "Camera Analogica Dir.","pad", "analog_camera",          OV_TOGGLE,   0,   1,  1,   1, "" },
    { OV_TAB_PAD, OV_CAM_SENS,          "Sensibilidade Camera", "pad", "camera_sensitivity",     OV_SLIDER,  30, 250,  5, 110, "%" },
    { OV_TAB_PAD, OV_CAM_DEADZONE,      "Zona Morta Camera",    "pad", "camera_deadzone",        OV_SLIDER,   0,  50,  1,  15, "%" },
    { OV_TAB_PAD, OV_CAM_CURVE,         "Curva Camera",         "pad", "camera_curve",           OV_SLIDER, 100, 250,  5, 140, "%" },
    { OV_TAB_PAD, OV_CAM_VERT,          "Altura Camera (Eixo Y)","pad","camera_vertical",        OV_TOGGLE,   0,   1,  1,   1, "" },
    { OV_TAB_PAD, OV_CAM_INV_Y,         "Inverter Eixo Y",      "pad", "invert_camera_y",        OV_TOGGLE,   0,   1,  1,   0, "" },
    { OV_TAB_PAD, OV_CAM_INV_STICK,     "Inverter Giro Stick",  "pad", "invert_camera_stick",    OV_TOGGLE,   0,   1,  1,   1, "" },
    { OV_TAB_PAD, OV_CAM_INV_TRIG,      "Inverter Gatilhos",    "pad", "invert_camera_triggers", OV_TOGGLE,   0,   1,  1,   1, "" },

    /* Aba 3: SISTEMA */
    { OV_TAB_SYS, OV_SYS_SHOW_FPS,      "Mostrar FPS",          "hud",   "show_fps",             OV_TOGGLE,   0,   1,  1,   0, "" },
    { OV_TAB_SYS, OV_SYS_FPS,           "FPS Alvo",             "video", "fps",                  OV_CHOICE,   0, 360,  1,   0, " FPS" },
    { OV_TAB_SYS, OV_SYS_HUD_SHADOW,    "Sombra do HUD",        "hud",   "shadow",               OV_SLIDER,   0, 100,  5,  45, "%" },
    { OV_TAB_SYS, OV_SYS_DOUBLE_SIDED,  "Modelos Dupla Face",   "video", "double_sided_models",  OV_TOGGLE,   0,   1,  1,   1, "" },
    { OV_TAB_SYS, OV_SYS_BORDERLESS,    "Tela Sem Bordas",      "video", "borderless",           OV_TOGGLE,   0,   1,  1,   1, "" },
    { OV_TAB_SYS, OV_SYS_MONITOR,       "Monitor",              "video", "monitor",              OV_CHOICE,   0,   8,  1,   0, "" },
    { OV_TAB_SYS, OV_SYS_PHOTO_HUD,     "Modo Foto (Sem HUD)",  NULL,    NULL,                   OV_TOGGLE,   0,   1,  1,   0, "" },
    { OV_TAB_SYS, OV_SYS_PHOTO_FREEZE,  "Congelar Cena (Foto)", NULL,    NULL,                   OV_TOGGLE,   0,   1,  1,   0, "" },
};

static const char *const k_tab_names[OV_TAB_COUNT] = {
    "ILUMINACAO", "VISUAL", "CONTROLE", "SISTEMA"
};

static const int k_fps_presets[] = { 0, 30, 60, 90, 120, 144, 165, 240 };
enum { FPS_PRESET_N = (int)(sizeof k_fps_presets / sizeof *k_fps_presets) };

// Consultas de presets de FPS mantidas publicas para os testes unitarios em tests/test_overlay.c.
int ov_fps_preset_count(void) { return FPS_PRESET_N; }
int ov_fps_preset_at(int idx) {
    if (idx < 0 || idx >= FPS_PRESET_N) return 0;
    return k_fps_presets[idx];
}

int ov_fps_preset_nearest(int fps) {
    if (fps <= 0) return 0;
    int best = 1, best_d = 1000000;
    for (int i = 1; i < FPS_PRESET_N; i++) {
        int d = k_fps_presets[i] - fps;
        if (d < 0) d = -d;
        if (d < best_d) { best_d = d; best = i; }
    }
    return best;
}

int ov_fps_preset_step(int fps, int dir) {
    if (!dir) return fps;
    if (fps > 0) {
        /* se for um valor intermediario do .ini (ex: 75), anda para o vizinho direto na direcao pedida */
        if (dir > 0) {
            for (int i = 1; i < FPS_PRESET_N; i++) {
                if (k_fps_presets[i] > fps) return k_fps_presets[i];
            }
            return k_fps_presets[FPS_PRESET_N - 1];
        } else {
            for (int i = FPS_PRESET_N - 1; i >= 1; i--) {
                if (k_fps_presets[i] < fps) return k_fps_presets[i];
            }
            return 0;
        }
    }
    int idx = ov_fps_preset_nearest(fps);
    idx += (dir > 0) ? 1 : -1;
    if (idx < 0) idx = 0;
    if (idx >= FPS_PRESET_N) idx = FPS_PRESET_N - 1;
    return k_fps_presets[idx];
}

void ov_format_fps_value(int val, int monitor_hz, char *buf, int cap) {
    if (!buf || cap <= 0) return;
    if (val <= 0) {
        if (monitor_hz > 0) snprintf(buf, (size_t)cap, "Monitor (%d)", monitor_hz);
        else snprintf(buf, (size_t)cap, "Monitor");
    } else {
        snprintf(buf, (size_t)cap, "%d FPS", val);
    }
}

static const char *const k_light_preset_names[7] = {
    "Auto (Era)", "Manual", "Padrao", "Templo", "Arabe", "Viking", "Transilvania"
};

void ov_format_light_preset(int val, const char *era_name, char *buf, int cap) {
    if (!buf || cap <= 0) return;
    if (val < 0 || val >= 7) val = 0;
    if (val == 0 && era_name && era_name[0]) {
        snprintf(buf, (size_t)cap, "Auto (%s)", era_name);
        return;
    }
    snprintf(buf, (size_t)cap, "%s", k_light_preset_names[val]);
}

void ov_format_monitor_value(int val, int mon_count, char *buf, int cap) {
    if (!buf || cap <= 0) return;
    if (val <= 0) {
        snprintf(buf, (size_t)cap, "Auto (Principal)");
        return;
    }
    if (mon_count > 0 && val > mon_count) val = mon_count;
    snprintf(buf, (size_t)cap, "Monitor %d", val);
}

void ov_era_badge_color(int era, float rgb[3]) {
    if (!rgb) return;
    switch (era) {
    case 0: rgb[0] = 0.58f; rgb[1] = 0.88f; rgb[2] = 0.44f; break; /* Granwich */
    case 1: rgb[0] = 0.98f; rgb[1] = 0.80f; rgb[2] = 0.30f; break; /* Asteca */
    case 2: rgb[0] = 0.96f; rgb[1] = 0.58f; rgb[2] = 0.24f; break; /* Templo */
    case 3: rgb[0] = 0.50f; rgb[1] = 0.86f; rgb[2] = 0.98f; break; /* Viking */
    case 4: rgb[0] = 0.98f; rgb[1] = 0.72f; rgb[2] = 0.34f; break; /* Arabe */
    case 5: rgb[0] = 0.72f; rgb[1] = 0.56f; rgb[2] = 0.98f; break; /* Transilv. */
    default: rgb[0] = 0.80f; rgb[1] = 0.88f; rgb[2] = 0.98f; break;
    }
}

static void clamp_scroll(OV_STATE *st, int count) {
    int vis = st->visible_rows > 0 ? st->visible_rows : 10;
    if (st->cursor < 0) st->cursor = 0;
    if (st->cursor >= count) st->cursor = count > 0 ? count - 1 : 0;
    if (st->cursor < st->scroll) st->scroll = st->cursor;
    if (st->cursor >= st->scroll + vis) st->scroll = st->cursor - vis + 1;
    int max_scroll = count > vis ? count - vis : 0;
    if (st->scroll > max_scroll) st->scroll = max_scroll;
    if (st->scroll < 0) st->scroll = 0;
}

static void start_close(OV_STATE *st, unsigned now_ms) {
    st->open = 0;
    unsigned blk = now_ms + 220u;
    st->close_block_until = blk ? blk : 1u;
    st->nav_dir = 0;
    st->adj_dir = 0;
}

void ov_init(OV_STATE *st) {
    if (!st) return;
    memset(st, 0, sizeof *st);
    st->visible_rows = 10;
}

const OV_ITEM *ov_all_items(int *count) {
    if (count) *count = OV_ITEM_COUNT;
    return k_items;
}

int ov_tab_items(int tab, const OV_ITEM **out, int max_out) {
    int n = 0;
    for (int i = 0; i < OV_ITEM_COUNT; i++) {
        if (k_items[i].tab == tab) {
            if (out && n < max_out) out[n] = &k_items[i];
            n++;
        }
    }
    return n;
}

const char *ov_tab_name(int tab) {
    if (tab < 0 || tab >= OV_TAB_COUNT) return "";
    return k_tab_names[tab];
}

// Restaura todas as opcoes para o padrao (mantida publica para tests/test_overlay.c).
void ov_defaults_all(OV_VALUES *v) {
    if (!v) return;
    for (int i = 0; i < OV_ITEM_COUNT; i++) v->val[i] = k_items[i].def_v;
}

void ov_defaults_tab(int tab, OV_VALUES *v) {
    if (!v) return;
    for (int i = 0; i < OV_ITEM_COUNT; i++) {
        if (k_items[i].tab == tab) v->val[i] = k_items[i].def_v;
    }
    ov_clamp_values(v);
}

void ov_clamp_values(OV_VALUES *v) {
    if (!v) return;
    for (int i = 0; i < OV_ITEM_COUNT; i++) {
        const OV_ITEM *it = &k_items[i];
        if (it->kind == OV_ANGLE) {
            int a = v->val[i] % 360;
            if (a < 0) a += 360;
            v->val[i] = a;
        } else if (it->kind == OV_TOGGLE) {
            v->val[i] = v->val[i] ? 1 : 0;
        } else if (it->kind == OV_CHOICE) {
            if (i == OV_SYS_FPS) {
                int f = v->val[i];
                if (f != 0) {
                    if (f < 30) f = 30;
                    if (f > 360) f = 360;
                }
                v->val[i] = f;
            } else {
                if (v->val[i] < it->min_v) v->val[i] = it->min_v;
                if (v->val[i] > it->max_v) v->val[i] = it->max_v;
            }
        } else {
            if (v->val[i] < it->min_v) v->val[i] = it->min_v;
            if (v->val[i] > it->max_v) v->val[i] = it->max_v;
        }
    }
    if (v->val[OV_LIGHT_FOG_END] < v->val[OV_LIGHT_FOG_START] + 500) {
        v->val[OV_LIGHT_FOG_END] = v->val[OV_LIGHT_FOG_START] + 500;
        if (v->val[OV_LIGHT_FOG_END] > k_items[OV_LIGHT_FOG_END].max_v)
            v->val[OV_LIGHT_FOG_END] = k_items[OV_LIGHT_FOG_END].max_v;
    }
}

void ov_format_value(const OV_ITEM *it, int val, char *buf, int cap) {
    if (!buf || cap <= 0) return;
    if (!it) { buf[0] = 0; return; }
    if (it->kind == OV_TOGGLE) {
        snprintf(buf, (size_t)cap, "%s", val ? "LIGADO" : "DESLIGADO");
    } else if (it->kind == OV_CHOICE && it->id == OV_SYS_FPS) {
        ov_format_fps_value(val, 0, buf, cap);
    } else if (it->kind == OV_CHOICE && it->id == OV_LIGHT_PRESET) {
        ov_format_light_preset(val, NULL, buf, cap);
    } else if (it->kind == OV_CHOICE && it->id == OV_SYS_MONITOR) {
        ov_format_monitor_value(val, 0, buf, cap);
    } else {
        snprintf(buf, (size_t)cap, "%d%s", val, it->unit ? it->unit : "");
    }
}

void ov_set_toast(OV_STATE *st, const char *msg, int ok, unsigned now_ms) {
    if (!st) return;
    if (msg) {
        snprintf(st->toast, sizeof st->toast, "%s", msg);
    } else {
        st->toast[0] = 0;
    }
    st->toast_ok = ok ? 1 : 0;
    unsigned until = now_ms + 2500u;
    st->toast_until = until ? until : 1u;
}

int ov_blocks_game_input(const OV_STATE *st, unsigned now_ms) {
    if (!st) return 0;
    if (st->open || st->combo_latch) return 1;
    if (st->close_block_until != 0 && (int)(st->close_block_until - now_ms) > 0) return 1;
    return 0;
}

static int apply_delta(const OV_STATE *st, OV_VALUES *v, const OV_ITEM *it, int dir, int fast) {
    int prev = v->val[it->id];
    if (it->kind == OV_TOGGLE) {
        v->val[it->id] = prev ? 0 : 1;
        return v->val[it->id] != prev;
    }
    if (it->kind == OV_CHOICE && it->id == OV_SYS_FPS) {
        v->val[it->id] = ov_fps_preset_step(prev, dir);
        return v->val[it->id] != prev;
    }
    if (it->kind == OV_CHOICE && (it->id == OV_LIGHT_PRESET || it->id == OV_SYS_MONITOR)) {
        int hi = it->max_v;
        if (it->id == OV_SYS_MONITOR && st && st->monitor_count > 0 && st->monitor_count <= it->max_v)
            hi = st->monitor_count;
        int n = hi - it->min_v + 1;
        int np = prev + (dir >= 0 ? 1 : -1);
        if (np < it->min_v) np += n;
        if (np > hi) np -= n;
        v->val[it->id] = np;
        return v->val[it->id] != prev;
    }
    int step = it->step * (fast && it->step * 2 <= (it->max_v - it->min_v) ? 2 : 1);
    if (step < 1) step = 1;
    int changed = 0;
    if (it->kind == OV_ANGLE) {
        int a = (prev + dir * step) % 360;
        if (a < 0) a += 360;
        v->val[it->id] = a;
        changed = v->val[it->id] != prev;
    } else {
        int nv = prev + dir * step;
        if (nv < it->min_v) nv = it->min_v;
        if (nv > it->max_v) nv = it->max_v;
        v->val[it->id] = nv;
        ov_clamp_values(v);
        changed = v->val[it->id] != prev;
    }
    if (changed && v->val[OV_LIGHT_PRESET] != 1) {
        int id = it->id;
        if (id == OV_LIGHT_AZIM || id == OV_LIGHT_ELEV || id == OV_LIGHT_SUN_STR ||
            id == OV_LIGHT_SHADOWS || id == OV_LIGHT_EMIS || id == OV_LIGHT_WATER ||
            id == OV_LIGHT_GOLD || id == OV_LIGHT_SPEC || id == OV_LIGHT_FOG ||
            id == OV_LIGHT_FOG_START || id == OV_LIGHT_FOG_END) {
            v->val[OV_LIGHT_PRESET] = 1;
        }
    }
    return changed;
}

void ov_step(OV_STATE *st, OV_VALUES *v, const OV_INPUT *in, unsigned now_ms, OV_ACTIONS *act) {
    if (act) memset(act, 0, sizeof *act);
    if (!st || !v || !in) return;

    if (st->close_block_until != 0 && (int)(st->close_block_until - now_ms) <= 0)
        st->close_block_until = 0;
    if (st->toast_until != 0 && (int)(st->toast_until - now_ms) <= 0) {
        st->toast_until = 0;
        st->toast[0] = 0;
    }

    int edge_key = in->key_toggle && !st->prev_key_toggle;
    st->prev_key_toggle = in->key_toggle ? 1 : 0;

    int combo_now = in->pad_back && in->pad_start;
    int edge_combo = combo_now && !st->combo_latch;
    if (edge_combo) st->combo_latch = 1;
    if (st->combo_latch && !in->pad_back && !in->pad_start) st->combo_latch = 0;

    int e_tab_prev = in->tab_prev && !st->prev_tab_prev;
    int e_tab_next = in->tab_next && !st->prev_tab_next;
    int e_accept   = in->accept   && !st->prev_accept;
    int e_cancel   = in->cancel   && !st->prev_cancel;
    int e_save     = in->save     && !st->prev_save;
    int e_reset    = in->reset    && !st->prev_reset;
    st->prev_tab_prev = in->tab_prev ? 1 : 0;
    st->prev_tab_next = in->tab_next ? 1 : 0;
    st->prev_accept   = in->accept   ? 1 : 0;
    st->prev_cancel   = in->cancel   ? 1 : 0;
    st->prev_save     = in->save     ? 1 : 0;
    st->prev_reset    = in->reset    ? 1 : 0;

    if (edge_key || edge_combo) {
        if (st->open) {
            start_close(st, now_ms);
        } else {
            st->open = 1;
            st->close_block_until = 0;
            st->nav_dir = 0;
            st->adj_dir = 0;
            const OV_ITEM *list[OV_ITEM_COUNT];
            int n = ov_tab_items(st->tab, list, OV_ITEM_COUNT);
            clamp_scroll(st, n);
        }
        if (act) act->toggled_open = 1;
        return;
    }

    if (!st->open) {
        st->nav_dir = 0;
        st->adj_dir = 0;
        return;
    }

    if (e_cancel) {
        start_close(st, now_ms);
        if (act) act->toggled_open = 1;
        return;
    }

    if (e_tab_prev || e_tab_next) {
        int dir = e_tab_next ? 1 : -1;
        st->tab = (st->tab + dir + OV_TAB_COUNT) % OV_TAB_COUNT;
        st->cursor = 0;
        st->scroll = 0;
        st->nav_dir = 0;
        st->adj_dir = 0;
        return;
    }

    const OV_ITEM *list[OV_ITEM_COUNT];
    int count = ov_tab_items(st->tab, list, OV_ITEM_COUNT);
    if (count <= 0) return;
    clamp_scroll(st, count);

    int nav = in->down ? 1 : in->up ? -1 : 0;
    int nav_fire = 0;
    if (nav == 0) {
        st->nav_dir = 0;
    } else if (nav != st->nav_dir) {
        st->nav_dir = nav;
        st->nav_next_ms = now_ms + 320u;
        nav_fire = 1;
    } else if ((int)(now_ms - st->nav_next_ms) >= 0) {
        st->nav_next_ms = now_ms + 95u;
        nav_fire = 1;
    }
    if (nav_fire) {
        st->cursor = (st->cursor + nav + count) % count;
        clamp_scroll(st, count);
    }

    const OV_ITEM *cur = list[st->cursor];
    int adj = in->right ? 1 : in->left ? -1 : 0;
    int adj_fire = 0;
    if (adj == 0) {
        st->adj_dir = 0;
    } else if (adj != st->adj_dir) {
        st->adj_dir = adj;
        st->adj_next_ms = now_ms + 280u;
        adj_fire = 1;
    } else if ((int)(now_ms - st->adj_next_ms) >= 0) {
        st->adj_next_ms = now_ms + 70u;
        adj_fire = 1;
    }

    int changed = 0;
    if (adj_fire) {
        changed |= apply_delta(st, v, cur, adj, in->fast);
    }
    if (e_accept && (cur->kind == OV_TOGGLE || cur->kind == OV_CHOICE)) {
        changed |= apply_delta(st, v, cur, 1, 0);
    }
    if (e_reset) {
        ov_defaults_tab(st->tab, v);
        changed = 1;
        ov_set_toast(st, "Padroes da aba restaurados", 0, now_ms);
    }
    if (e_save && act) {
        act->save_ini = 1;
    }
    if (changed && act) {
        act->changed = 1;
    }
}

// Zera o medidor de FPS (mantida publica para tests/test_overlay.c).
void ov_fps_init(OV_FPS_METER *m) {
    if (!m) return;
    memset(m, 0, sizeof *m);
}

void ov_fps_sample(OV_FPS_METER *m, float dt_ms, unsigned now_ms) {
    if (!m || !(dt_ms > 0.0f) || dt_ms >= 1000.0f) return;
    m->dt[m->head] = dt_ms;
    m->head = (m->head + 1) % OV_FPS_WIN;
    if (m->count < OV_FPS_WIN) m->count++;
    if (m->count < 4) return;
    if (m->ready && (unsigned)(now_ms - m->last_update_ms) < 250u) return;

    /* Limita a janela aos ultimos ~1000 ms (min 8 quadros, se disponiveis) */
    float win[OV_FPS_WIN];
    int n = 0;
    float sum = 0.0f;
    for (int i = 0; i < m->count; i++) {
        int idx = (m->head - 1 - i + OV_FPS_WIN) % OV_FPS_WIN;
        float d = m->dt[idx];
        win[n++] = d;
        sum += d;
        if (n >= 8 && sum >= 1000.0f) break;
    }
    float avg_ms = sum / (float)n;
    /* Ordenacao decrescente para calcular 1% low */
    for (int i = 1; i < n; i++) {
        float key = win[i];
        int j = i - 1;
        while (j >= 0 && win[j] < key) {
            win[j + 1] = win[j];
            j--;
        }
        win[j + 1] = key;
    }
    int k = (n + 99) / 100;
    if (k < 1) k = 1;
    float wsum = 0.0f;
    for (int i = 0; i < k; i++) wsum += win[i];
    float low_ms = wsum / (float)k;

    m->disp_ms = avg_ms;
    m->disp_fps = avg_ms > 0.001f ? 1000.0f / avg_ms : 0.0f;
    m->disp_low1 = low_ms > 0.001f ? 1000.0f / low_ms : 0.0f;
    m->last_update_ms = now_ms;
    m->ready = 1;
}
