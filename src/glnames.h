// Nomes fixos de objetos do OpenGL que o mod cria (altos, para não cruzar com os do jogo). Cada faixa tem base e
// quantidade; as faixas não podem se sobrepor (tests/test_toon.c confere).
#ifndef GLNAMES_H
#define GLNAMES_H
#define GLN_FX_BASE     0x7B1B0100u   // pós-processamento: interna, tela, bloom A, bloom B (FX_N)
#define GLN_FX_N        4u
#define GLN_TOON_BASE   0x7B1B0110u   // contorno: máscara, profundidade do pré-passe, profundidade da cena; sombras de
#define GLN_TOON_N      6u            // contato: 2; luz rebatida: cor da cena em meia resolução
#define GLN_MEDAL_BASE  0x7B1B0120u   // HUD novo: um medalhão por personagem
#define GLN_MEDAL_N     2u
#define GLN_MENU_BASE   0x7B1B0128u   // menus da Opção 1: fita do título e cenoura do cursor
#define GLN_MENU_N      2u
#define GLN_VA_BASE     0x7B1B0130u   // 0.15: cópia da cena para o ajuste do menu Vídeo no fim da cena
#define GLN_VA_N        1u
#define GLN_POWER_BASE  0x7B1B0134u   // 0.15.1: barra do poder, 2 molduras (uma por personagem) + 2 preenchimentos azuis
#define GLN_POWER_N     4u
#define GLN_LIGHT_BASE   0x7B1B0140u   // 0.20: shadow map (0) + cópia da cena fallback (1)
#define GLN_LIGHT_N      2u
#define GLN_OVERLAY_BASE 0x7B1B0148u   // 0.21: atlas da fonte do menu overlay in-game
#define GLN_OVERLAY_N    1u
#define GLN_TR_EMIS_BASE 0x7B1B0150u   // 0.24: mapas emissivos das janelas/portas da Transilvania
#define GLN_TR_EMIS_N    16u
#define GLN_PBR_GBUF_BASE 0x7B1B0160u  // 0.25: G-Buffer PBR (norm, mat, depth, sky reservado)
#define GLN_PBR_GBUF_N    4u
#define GLN_SHADOW_BASE 0x7B1B0200u   // sombras do HUD (sh_make), uma por textura do HUD
#define GLN_SHADOW_N    0x1000u
#define GLN_PBR_TEX_BASE 0x7B1B2000u  // 0.25: pares de texturas PBR (_n.bmp e _r.bmp, ate 2048 pares)
#define GLN_PBR_TEX_N    0x1000u
#endif
