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
// volume e rim em [0, 1].
void light_shade_cartoon(const float c[3], const float n[3], const float v[3],
                         const float L[3], const float up[3], float volume, float rim, float out[3]);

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
