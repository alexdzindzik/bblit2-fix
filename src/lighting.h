// Iluminação Cartoon Moderna (estilo Wind Waker HD) + Shadow Map + luzes emissivas em espaço de mundo.
// Puro C11: sem OpenGL nem Windows.
#ifndef LIGHTING_H
#define LIGHTING_H

#include "worldspace.h"
#include "toon.h"

typedef struct {
    float light_mat[16]; // matriz column-major OpenGL: P_view (isotrópico) -> NDC do shadow map [-1, +1]^3
    float sun_view[3];   // vetor unitário PARA o sol em espaço de vista
    float up_view[3];    // vetor unitário PARA cima (0, -1, 0 em mundo) em espaço de vista
    float texel_world;   // tamanho de 1 texel do shadow map em unidades do mundo
    int valid;
} LIGHT_FRAME;

// Monta a projeção ortográfica do sol centrada em focus_dist à frente da câmera e travada na grade de texels do
// mundo (evita tremulação das sombras ao andar). Devolve 1 em sucesso, 0 se cam/parâmetros inválidos.
int light_build_frame(const WS_CAM *cam, float sun_azim_deg, float sun_elev_deg,
                      float shadow_radius, float focus_dist, float depth_half,
                      int shadow_res, LIGHT_FRAME *out);

// Sombreamento estilizado estilo Wind Waker HD para personagens e objetos:
// banda cartoon suave (frente quente do sol vs sombra fria azulada do céu) + rim light 3D nas bordas.
// c: cor original RGB; n: normal unitária; v: direção ao observador; L: direção ao sol; up: cima do mundo.
// volume e rim em [0, 1]. Mantida publica como versao de referencia para testes unitarios (tests/test_lighting.c).
void light_shade_cartoon(const float c[3], const float n[3], const float v[3],
                         const float L[3], const float up[3], float volume, float rim, float out[3]);

typedef enum {
    LIGHT_ERA_DEFAULT = 0,      // Granwich / Hub / Futuro
    LIGHT_ERA_AZTEC_OUT = 1,    // Asteca exterior / chefe
    LIGHT_ERA_AZTEC_TEMPLE = 2, // Templos e interiores astecas
    LIGHT_ERA_VIKING = 3,       // Era Viking
    LIGHT_ERA_ARABIAN = 4,      // Era Arabe
    LIGHT_ERA_TRANSYLVANIA = 5, // Transilvania
    LIGHT_ERA_COUNT = 6
} LIGHT_ERA;

typedef enum {
    LIGHT_PRESET_AUTO = 0,         // Auto (Era)
    LIGHT_PRESET_MANUAL = 1,       // Manual (valores do INI / sliders)
    LIGHT_PRESET_DEFAULT = 2,      // Padrao (Granwich)
    LIGHT_PRESET_TEMPLE = 3,       // Templo (Asteca interior)
    LIGHT_PRESET_ARABIAN = 4,      // Arabe
    LIGHT_PRESET_VIKING = 5,       // Viking
    LIGHT_PRESET_TRANSYLVANIA = 6, // Transilvania
    LIGHT_PRESET_COUNT = 7
} LIGHT_PRESET;

typedef struct {
    int sun_azim, sun_elev, sun_str, shadows, emis, water, gold, spec, fog, fog_start, fog_end;
    float sun_tint[3];
    float shadow_tint[3];
    float fog_tint[3];
} LIGHT_PROFILE;

#define LIGHT_GOTHIC_FOG_START   950.0f
#define LIGHT_GOTHIC_FOG_END     5000.0f
#define LIGHT_GOTHIC_FOG_DENSITY 0.66f
#define LIGHT_GOTHIC_FOG_HEIGHT  0.40f
#define LIGHT_GOTHIC_FOG_R       0.15f
#define LIGHT_GOTHIC_FOG_G       0.14f
#define LIGHT_GOTHIC_FOG_B       0.28f

typedef struct {
    int enabled;
    float fog_start;
    float fog_end;
    float fog_density;
    float height_falloff;
    float color[3];
} LIGHT_GOTHIC_FOG;

int light_era_from_bze(const char *path);
int light_era_from_level(int level_num);
const char *light_era_name(int era);
void light_profile_for_era(int era, LIGHT_PROFILE *out);
void light_profile_for_preset(int preset, int era, const LIGHT_PROFILE *manual, LIGHT_PROFILE *out);
int light_gothic_fog_for_state(int preset, int era, int fog_pct, LIGHT_GOTHIC_FOG *out);
void light_shade_cartoon_tinted(const float c[3], const float n[3], const float v[3],
                                const float L[3], const float up[3], float volume, float rim,
                                const float sun_tint[3], const float sh_tint[3], float out[3]);

#define LIGHT_TR_EMIS_COUNT 7
int light_tr_emis_slot(unsigned long long hash);
unsigned long long light_tr_emis_hash(int slot);

#define LIGHT_MAX_PTS 8

typedef struct {
    float pos[3];    // posição em espaço de vista isotrópico
    float radius;    // raio de alcance da luz em unidades do mundo
    float col[3];    // cor RGB normalizada
    float intensity; // força [0..1]
} LIGHT_PT;

// Extrai luzes dinâmicas 3D a partir dos emissores aditivos (tochas, chamas, portais, magias) da lista gravada.
// Agrupa partículas próximas em até LIGHT_MAX_PTS focos ordenados por relevância na tela.
int light_collect_emissives(const GR_CMD *cmd, int n, const TOON_SRC *src,
                            float K, float sx_eff, float sy_eff, float sz_eff,
                            LIGHT_PT *out, int cap);

#endif
