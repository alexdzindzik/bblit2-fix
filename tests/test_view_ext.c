#include <assert.h>
#include <stdio.h>
#include "../src/view_ext.h"

int main(void) {
    int a = 0, b = 0;

    // 1. draw_distance=400 agora tambem escala fases com b=32000 (bug antigo b < 0x7d00 ignorava 32000)
    assert(view_cut_compute(11500, 32000, 400, 0, &a, &b) == 1);
    assert(a == 46000 && b == VIEW_FAR_MAX);

    // 2. draw_distance=0 leva b ate VIEW_FAR_MAX (64000) mantendo proporcao de a se terrain_max_lod=0
    assert(view_cut_compute(16000, 32000, 0, 0, &a, &b) == 1);
    assert(a == 32000 && b == VIEW_FAR_MAX);

    // 3. terrain_max_lod=1 forca a == b (evita troca de malha do terreno) mesmo com draw_distance=100
    assert(view_cut_compute(11500, 32000, 100, 1, &a, &b) == 1);
    assert(a == 32000 && b == 32000);

    // Combinacao maxima: draw_distance=0 + terrain_max_lod=1 -> 64000 / 64000
    assert(view_cut_compute(11500, 32000, 0, 1, &a, &b) == 1);
    assert(a == VIEW_FAR_MAX && b == VIEW_FAR_MAX);

    // Original puro (draw_distance=100, terrain_max_lod=0) nao altera
    assert(view_cut_compute(11500, 32000, 100, 0, &a, &b) == 0);
    assert(a == 11500 && b == 32000);

    // Entradas invalidas / fora de faixa permanecem intactas
    assert(view_cut_compute(100, 0, 0, 1, &a, &b) == 0 && a == 100 && b == 0);
    assert(view_cut_compute(100, 40000, 200, 1, &a, &b) == 0 && a == 100 && b == 40000);

    // Reducao (50%) funciona abaixo de 100%
    assert(view_cut_compute(10000, 20000, 50, 0, &a, &b) == 1);
    assert(a == 5000 && b == 10000);

    // 4. Ajuste de FOV (K inversamente proporcional ao FOV)
    assert(view_fov_k(512, 100) == 512);
    assert(view_fov_k(512, 128) == 400);
    assert(view_fov_k(512, 80) == 640);
    assert(view_fov_k(512, 50) == view_fov_k(512, 75));    // clamp minimo 75
    assert(view_fov_k(512, 200) == view_fov_k(512, 140));  // clamp maximo 140
    assert(view_fov_k(1, 140) >= 1);

    // 5. Frustum g_kx escala na mesma razao de K (100 / fov) para nao cortar objetos nas bordas
    assert(view_frustum_kx(3072, 100) == 3072);
    assert(view_frustum_kx(3072, 120) == 2560);
    assert(view_frustum_kx(4096, 80) == 5120);

    // 6. LOD sem pop-in (klod=0 -> distancia efetiva 0) e escalonamento normal
    assert(view_lod_dist(5000u, 0) == 0u);
    assert(view_lod_dist(5000u, 256) == 5000u);
    assert(view_lod_dist(5000u, 512) == 2500u);
    assert(view_lod_dist(5000u, 2560) == 500u);

    printf("test_view_ext: ok\n");
    return 0;
}
