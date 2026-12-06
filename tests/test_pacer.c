// Testes dos horários dos quadros extras (rodam no Linux): bash build.sh
#include <stdio.h>
#include "../src/pacer.h"

static int g_fail, g_run;
#define CHECK(c) do { g_run++; if (!(c)) { g_fail++; printf("FALHOU %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

static const long long F = 10000000, TPF = 10000000 / 30, M = 20000;   // QPC de 10 MHz, 2 ms de margem

static int extras_in_tick(long long g0, long long period, long long start) {   // quantos quadros extras num tick
    int n = 0; long long after = start, t;
    while ((t = pacer_next(g0, period, start, after, start + TPF, M)) >= 0) { n++; after = t; }
    return n;
}

static void test_period(void) {
    CHECK(pacer_period(F, 60) == 166667);
    CHECK(pacer_period(F, 120) == 83333);
    CHECK(pacer_period(F, 144) == 69444);
}
static void test_60_one_extra(void) {
    long long g0 = 1000000, p = pacer_period(F, 60);
    CHECK(pacer_next(g0, p, g0, g0, g0 + TPF, M) == g0 + 166667);
    CHECK(pacer_next(g0, p, g0, g0 + 166667, g0 + TPF, M) == -1);
    CHECK(extras_in_tick(g0, p, g0) == 1);
}
static void test_120_three_extra(void) {
    long long g0 = 1000000, p = pacer_period(F, 120);
    CHECK(extras_in_tick(g0, p, g0) == 3);
    CHECK(extras_in_tick(g0, p, g0 + 7 * TPF) == 3);
}
static void test_144_average(void) {
    long long g0 = 1000000, p = pacer_period(F, 144);
    int total = 0;
    for (int k = 0; k < 300; k++) total += 1 + extras_in_tick(g0, p, g0 + k * TPF);   // 1 = o quadro do jogo
    CHECK(total >= 1437 && total <= 1443);                                           // 10 s a 144 por segundo
}
static void test_margin(void) {
    long long g0 = 1000000, p = pacer_period(F, 60);
    CHECK(pacer_next(g0, p, g0, g0, g0 + TPF, 200000) == -1);    // margem grande: o ponto cairia perto demais do fim
}
static void test_late(void) {
    long long g0 = 1000000, p = pacer_period(F, 60);
    CHECK(pacer_next(g0, p, g0, g0 + TPF + 5, g0 + TPF, M) == -1);   // já passou do fim do tick
}

static void test_fps(void) {   // 30 = desligado; 0 = taxa do monitor (60..240); 31..360 = o valor; o resto = 30
    CHECK(pacer_fps(30, 144) == 30); CHECK(pacer_fps(0, 144) == 144); CHECK(pacer_fps(0, 60) == 60);
    CHECK(pacer_fps(0, 0) == 60); CHECK(pacer_fps(0, 1) == 60); CHECK(pacer_fps(0, 50) == 60); CHECK(pacer_fps(0, 360) == 240);
    CHECK(pacer_fps(144, 60) == 144); CHECK(pacer_fps(75, 75) == 75); CHECK(pacer_fps(360, 60) == 360);
    CHECK(pacer_fps(-5, 144) == 30); CHECK(pacer_fps(10, 144) == 30); CHECK(pacer_fps(500, 144) == 30);
}

// qualidade automática: só conta janela lenta dentro da fase (estado 1; 2 são os menus)
static void test_slow_window(void) {
    CHECK(pacer_slow_window(1, 1, PACER_STATE_LEVEL, 1, 20.0) == 1);
    CHECK(pacer_slow_window(1, 1, 2, 1, 20.0) == 0);        // menus
    CHECK(pacer_slow_window(1, 1, 5, 1, 20.0) == 0);        // carga
    CHECK(pacer_slow_window(1, 1, 4, 1, 20.0) == 0);        // vídeo
    CHECK(pacer_slow_window(0, 1, 1, 1, 20.0) == 0);        // auto_quality=0
    CHECK(pacer_slow_window(1, 0, 1, 1, 20.0) == 0);        // jogo sem foco
    CHECK(pacer_slow_window(1, 1, 1, 0, 20.0) == 0);        // sem FBO: nada a reduzir
    CHECK(pacer_slow_window(1, 1, 1, 1, 8.0) == 1);
    CHECK(pacer_slow_window(1, 1, 1, 1, 7.9) == 0);         // travada (carga, alt-tab), não lentidão
    CHECK(pacer_slow_window(1, 1, 1, 1, 26.4) == 1);
    CHECK(pacer_slow_window(1, 1, 1, 1, 26.5) == 0);
}

// cenas no ritmo do PS1: os quatro valores do tempo do jogo (0x415560) com o tick esticado
static void test_cutscene_ticks(void) {
    PACER_TICK base = { TPF, -TPF, TPF / 2, -30 * TPF }, out;
    pacer_tick_scale(&base, 100, &out);                     // 100% = o jogo original
    CHECK(out.period == TPF && out.neg_period == -TPF && out.half == TPF / 2 && out.neg_30 == -30 * TPF);
    pacer_tick_scale(&base, 50, &out);                      // 50% = 15 ticks por segundo: tudo em dobro
    CHECK(out.period == 2 * TPF && out.neg_period == -2 * TPF && out.half == TPF && out.neg_30 == -60 * TPF);
    pacer_tick_scale(&base, 75, &out);
    CHECK(out.period == TPF * 100 / 75 && out.neg_period == -out.period && out.half == out.period / 2 && out.neg_30 == -30 * out.period);
    pacer_tick_scale(&base, 0, &out);                       // fora da faixa: fica o original
    CHECK(out.period == TPF);
    pacer_tick_scale(&base, 150, &out);                     // acelerar não: no máximo 100%
    CHECK(out.period == TPF);
    pacer_tick_scale(&base, 10, &out);                      // no mínimo 25% (4 vezes mais lento)
    CHECK(out.period == 4 * TPF);
}

int main(void) {
    test_cutscene_ticks();
    test_slow_window();
    test_fps();
    test_period();
    test_60_one_extra();
    test_120_three_extra();
    test_144_average();
    test_margin();
    test_late();
    printf("%d/%d verificações ok\n", g_run - g_fail, g_run);
    return g_fail != 0;
}
