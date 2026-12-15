// Conversão entre o espaço de vista (toon_view) e o espaço de mundo do bblit2.exe.
// Puro C11: sem OpenGL nem Windows.
// Convenções verificadas no bblit2.exe (FUN_00406280, FUN_00405820, FUN_00404c30, FUN_00408d00):
//   - o[0..2] (0x639ea0) = -cam_pos_world
//   - r[0..8] (0x639e60, short 4.12, por linhas) = rotação mundo->vista com escalas sx/sy nas linhas 0 e 1:
//       linha 0 = +X_view (direita), linha 1 = +Y_view (cima), linha 2 = +Z_view (para a câmera, frente = -Z)
//   - No mundo do jogo (PS1 GTE), o eixo vertical "para cima" é -Y (câmera nivelada tem linha 1 = (0, -1, 0)).
#ifndef WORLDSPACE_H
#define WORLDSPACE_H

typedef struct {
    float r[9];                   // matriz ortonormal 3x3 (por linhas) mundo -> vista (+X dir, +Y cima, +Z câmera)
    float pos[3];                 // posição da câmera no mundo (-o[0..2])
    float sx_eff, sy_eff, sz_eff; // comprimentos das linhas da matriz (para desprojetar com proporção 1:1)
    int valid;                    // 1 se a base for não-degenerada e ortonormalizada; 0 caso contrário
} WS_CAM;

// Extrai base ortonormal, escalas de tela e posição da câmera a partir de 0x639e60 (short 4.12) e 0x639ea0 (int[3]).
// Devolve 1 se out->valid == 1, 0 se matriz degenerada ou espelhada.
int ws_cam_extract(const short r_412[9], const int o[3], WS_CAM *out);

// Interpola duas câmeras de ticks consecutivos (alpha em [0, 1]) para manter a sombra e a luz suaves acima de 30 FPS.
// Em cortes de câmera (giro/salto brusco), usa b diretamente sem borrar. Devolve out->valid.
int ws_cam_lerp(const WS_CAM *a, const WS_CAM *b, float alpha, WS_CAM *out);

// Desprojeta um ponto do GL do jogo (x_scr, y_scr, z_gl) para o espaço de vista isotrópico (1:1 em mundo).
void ws_unproject_view(float x_scr, float y_scr, float z_gl, float K, float sx_eff, float sy_eff, float sz_eff, float out_v[3]);

// Projeta ponto do espaço de vista isotrópico de volta para coordenadas GL do jogo (inverso de ws_unproject_view).
// Devolve 1 se estiver à frente da câmera (z_gl < -2), 0 caso contrário.
int ws_project_view(const float v[3], float K, float sx_eff, float sy_eff, float sz_eff, float out_scr[3]);

// Reprojeta um ponto 3D da tela de cam_from para a tela de cam_to mantendo a posição fixa no mundo.
// Devolve 1 se válido em ambas as câmeras (z_gl < -2), 0 caso contrário.
int ws_reproject_screen(const WS_CAM *cam_from, float K_from, const WS_CAM *cam_to, float K_to,
                        const float p_from[3], float out_to[3]);

// Reprojeta um vértice 3D recém-entrado pela borda da tela entre cam_from (B) e cam_to (A),
// validando profundidade mínima (z_gl < -max(z_min, 2)), salto máximo em Z e finitude.
int ws_reproject_edge(const WS_CAM *cam_from, float K_from, const WS_CAM *cam_to, float K_to,
                      const float p_from[3], float z_min, float max_dz, float out_to[3]);

// Converte direção do mundo para o espaço de vista (toon_view).
void ws_world_to_view_dir(const WS_CAM *cam, const float wdir[3], float vdir[3]);

// Converte direção do espaço de vista (toon_view) para o espaço de mundo.
void ws_view_to_world_dir(const WS_CAM *cam, const float vdir[3], float wdir[3]);

// Converte ponto do espaço de vista (toon_view) para coordenadas de mundo: w = pos + R^T * v.
void ws_view_to_world_pos(const WS_CAM *cam, const float vpos[3], float wpos[3]);

// Converte ponto do espaço de mundo para coordenadas de vista: v = R * (w - pos).
void ws_world_to_view_pos(const WS_CAM *cam, const float wpos[3], float vpos[3]);

// Vetor unitário apontando PARA o sol no espaço de mundo (Y-down: cima = -Y).
// azim_deg: ângulo no plano horizontal (X, Z) em graus; elev_deg: elevação acima do horizonte em graus (-90..90).
void ws_sun_from_angles(float azim_deg, float elev_deg, float out[3]);

#endif
