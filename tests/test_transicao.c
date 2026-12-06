// transicao: quando fechar e abrir a tela nas cenas, o preto ao longo do tempo e quanto da fala ainda deixar tocar
#include <stdio.h>
#include "../src/transicao.h"

static int ok, bad;
#define CHECK(c) do { if (c) ok++; else { bad++; printf("FALHOU linha %d: %s\n", __LINE__, #c); } } while (0)
#define NEAR(a, b) ((a) - (b) < 1e-6 && (b) - (a) < 1e-6)

int main(void) {
    int c, o;
    // luta contra o chefe (27) -> cena da vovó (67): fecha a luta e abre a cena
    CHECK(tr_scene_change(27, 67, &c, &o) == 1 && c == 1 && o == 1);
    // cena -> fase de jogo: fecha a cena e abre a fase
    CHECK(tr_scene_change(67, 27, &c, &o) == 1 && c == 1 && o == 1);
    // chegada na era (84) -> castelo (6)
    CHECK(tr_scene_change(84, 6, &c, &o) == 1 && c == 1 && o == 1);
    // menu (nenhuma fase em jogo) -> abertura (83): não há imagem para fechar, só abre
    CHECK(tr_scene_change(-1, 83, &c, &o) == 1 && c == 0 && o == 1);
    // fase -> fase, sem cena: nada muda
    CHECK(tr_scene_change(6, 7, &c, &o) == 0 && c == 0 && o == 0);
    CHECK(tr_scene_change(-1, 4, &c, &o) == 0 && c == 0 && o == 0);
    CHECK(tr_scene_change(4, 4, &c, &o) == 0);

    // fechar: 0 -> 1 em TR_FADE_S; abrir: 1 -> 0
    CHECK(NEAR(tr_close_alpha(0), 0) && NEAR(tr_close_alpha(0.5), 0.5) && NEAR(tr_close_alpha(1.0), 1));
    CHECK(NEAR(tr_close_alpha(2.0), 1) && NEAR(tr_close_alpha(-1), 0));
    CHECK(NEAR(tr_open_alpha(0), 1) && NEAR(tr_open_alpha(0.25), 0.75) && NEAR(tr_open_alpha(1.0), 0));
    CHECK(NEAR(tr_open_alpha(3.0), 0) && NEAR(tr_open_alpha(-1), 1));

    // fala do chefe viking: fim calculado 2482144 bytes (28,14 s a 22050 Hz x 4), áudio de verdade 1241072 (14,07 s);
    // o roteiro parou aos 13,39 s (1181000 bytes): faltam 0,68 s
    double l = tr_speech_left(1181000, 2482144, 1, 1, 22050, 4, 1.5);
    CHECK(l > 0.67 && l < 0.69);
    CHECK(tr_speech_left(1181000, 2482144, 0, 1, 22050, 4, 1.5) == 0);     // estéreo (música): não mexe
    CHECK(tr_speech_left(1181000, 2482144, 1, 0, 22050, 4, 1.5) == 0);     // arquivo ainda sendo lido: para
    CHECK(tr_speech_left(100000, 2482144, 1, 1, 22050, 4, 1.5) == 0);      // falta muito (cena pulada): para
    CHECK(tr_speech_left(1241072, 2482144, 1, 1, 22050, 4, 1.5) == 0);     // já acabou
    CHECK(tr_speech_left(1300000, 2482144, 1, 1, 22050, 4, 1.5) == 0);     // passou do fim
    CHECK(tr_speech_left(1181000, 2482144, 1, 1, 0, 4, 1.5) == 0);         // sem formato
    CHECK(tr_speech_left(1181000, 2482144, 1, 1, 22050, 0, 1.5) == 0);

    printf("%d/%d verificações ok\n", ok, ok + bad);
    return bad != 0;
}
