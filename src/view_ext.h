#pragma once

#define VIEW_FAR_MAX 64000

// Calcula novo par de corte (a, b) para a distancia de visao:
//   draw_dist: 0 = maximo (VIEW_FAR_MAX = 64000), ou 50..800 (%)
//   terrain_max_lod: 1 = forca a = b para desativar troca de malha de terreno simplificada
// Retorna 1 se houve alteracao em relacao ao (a, b) original, 0 caso contrario.
int view_cut_compute(int a, int b, int draw_dist, int terrain_max_lod, int *out_a, int *out_b);

// Calcula a distancia focal K da projecao para o FOV em % (75..140; >100 amplia o FOV).
int view_fov_k(int orig_k, int fov_pct);

// Escala g_kx base (4096 em 4:3, 4096*w43/w em widescreen) pelo FOV em % (75..140).
int view_frustum_kx(int base_kx, int fov_pct);

// Escala a distancia bruta do objeto pelo multiplicador g_klod (256 = 100%; 0 = sempre LOD 0 / sem pop-in).
unsigned int view_lod_dist(unsigned int raw_dist, int klod);
