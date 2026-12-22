// Menu overlay ao vivo dentro do jogo (puro C11, sem Windows/OpenGL; testado em tests/test_overlay.c)
#ifndef OVERLAY_H
#define OVERLAY_H

typedef enum {
    OV_TAB_LIGHT = 0,
    OV_TAB_VISUAL = 1,
    OV_TAB_PAD = 2,
    OV_TAB_SYS = 3,
    OV_TAB_COUNT = 4
} OV_TAB;

typedef enum {
    OV_TOGGLE = 0,
    OV_SLIDER = 1,
    OV_ANGLE = 2,
    OV_CHOICE = 3
} OV_KIND;

typedef enum {
    /* Aba 0: ILUMINACAO */
    OV_LIGHT_ON = 0,
    OV_LIGHT_PRESET,
    OV_LIGHT_AZIM,
    OV_LIGHT_ELEV,
    OV_LIGHT_SUN_STR,
    OV_LIGHT_SHADOWS,
    OV_LIGHT_SM_RADIUS,
    OV_LIGHT_SCENERY_SH,
    OV_LIGHT_HIDE_BLOB,
    OV_LIGHT_EMIS,
    OV_LIGHT_WATER,
    OV_LIGHT_GOLD,
    OV_LIGHT_SPEC,
    OV_LIGHT_FOG,
    OV_LIGHT_FOG_START,
    OV_LIGHT_FOG_END,
    OV_PBR_ON,
    OV_PBR_NORM,
    OV_PBR_ROUGH,
    OV_PBR_AO,
    OV_PBR_SKY,
    OV_PBR_SSR,

    /* Aba 1: VISUAL */
    OV_FOV,
    OV_TOON_OUTLINE,
    OV_TOON_WIDTH,
    OV_TOON_STRENGTH,
    OV_TOON_VOLUME,
    OV_TOON_RIM,
    OV_TOON_BOUNCE,
    OV_FX_ON,
    OV_FX_BLOOM,
    OV_FX_BLOOM_THR,
    OV_FX_SHARPEN,
    OV_FX_SATURATION,
    OV_FX_CONTRAST,
    OV_FX_BRIGHTNESS,
    OV_FX_VIGNETTE,

    /* Aba 2: CONTROLE */
    OV_PAD_ANALOG,
    OV_PAD_DEADZONE,
    OV_PAD_CURVE,
    OV_PAD_RUMBLE,
    OV_CAM_ANALOG,
    OV_CAM_SENS,
    OV_CAM_DEADZONE,
    OV_CAM_CURVE,
    OV_CAM_VERT,
    OV_CAM_INV_Y,
    OV_CAM_INV_STICK,
    OV_CAM_INV_TRIG,

    /* Aba 3: SISTEMA */
    OV_SYS_SHOW_FPS,
    OV_SYS_FPS,
    OV_SYS_HUD_SHADOW,
    OV_SYS_DOUBLE_SIDED,
    OV_SYS_BORDERLESS,
    OV_SYS_MONITOR,
    OV_SYS_PHOTO_HUD,
    OV_SYS_PHOTO_FREEZE,

    OV_ITEM_COUNT
} OV_ID;

typedef struct {
    int tab;
    int id;
    const char *label;
    const char *ini_sec;
    const char *ini_key;
    int kind;
    int min_v, max_v, step, def_v;
    const char *unit;
} OV_ITEM;

typedef struct {
    int val[OV_ITEM_COUNT];
} OV_VALUES;

typedef struct {
    int key_toggle;          /* Insert ou F1 */
    int pad_back, pad_start; /* combo Select + Start */
    int up, down, left, right;
    int tab_prev, tab_next;  /* LB/RB, Q/E, Tab */
    int accept, cancel;      /* A/Enter/Space, B/Esc */
    int save, reset;         /* X/F5, Y/R */
    int fast;                /* LT/RT ou Shift -> passo 2x */
} OV_INPUT;

typedef struct {
    int changed;
    int save_ini;
    int toggled_open;
} OV_ACTIONS;

typedef struct {
    int open;
    int tab;
    int cursor;
    int scroll;
    int visible_rows;
    int combo_latch;
    int prev_key_toggle;
    int prev_tab_prev, prev_tab_next;
    int prev_accept, prev_cancel, prev_save, prev_reset;
    int nav_dir, adj_dir;
    unsigned nav_next_ms, adj_next_ms;
    unsigned close_block_until;
    int monitor_count;
    char toast[96];
    unsigned toast_until;
    int toast_ok;
} OV_STATE;

#define OV_FPS_WIN 256

typedef struct {
    float dt[OV_FPS_WIN];
    int head, count;
    unsigned last_update_ms;
    float disp_fps;
    float disp_low1;
    float disp_ms;
    int ready;
} OV_FPS_METER;

void ov_init(OV_STATE *st);
const OV_ITEM *ov_all_items(int *count);
int ov_tab_items(int tab, const OV_ITEM **out, int max_out);
const char *ov_tab_name(int tab);
// Restauracao global de padroes (mantida publica para os testes unitarios em tests/test_overlay.c).
void ov_defaults_all(OV_VALUES *v);
void ov_defaults_tab(int tab, OV_VALUES *v);
void ov_clamp_values(OV_VALUES *v);
void ov_format_value(const OV_ITEM *it, int val, char *buf, int cap);
void ov_set_toast(OV_STATE *st, const char *msg, int ok, unsigned now_ms);
int ov_blocks_game_input(const OV_STATE *st, unsigned now_ms);
void ov_step(OV_STATE *st, OV_VALUES *v, const OV_INPUT *in, unsigned now_ms, OV_ACTIONS *act);

// Consultas da tabela de presets de FPS (mantidas publicas para os testes unitarios em tests/test_overlay.c).
int ov_fps_preset_count(void);
int ov_fps_preset_at(int idx);
int ov_fps_preset_nearest(int fps);
int ov_fps_preset_step(int fps, int dir);
void ov_format_fps_value(int val, int monitor_hz, char *buf, int cap);
void ov_format_light_preset(int val, const char *era_name, char *buf, int cap);
void ov_format_monitor_value(int val, int mon_count, char *buf, int cap);
void ov_era_badge_color(int era, float rgb[3]);

// Inicializador do medidor de FPS (mantido publico para os testes unitarios em tests/test_overlay.c).
void ov_fps_init(OV_FPS_METER *m);
void ov_fps_sample(OV_FPS_METER *m, float dt_ms, unsigned now_ms);

#endif
