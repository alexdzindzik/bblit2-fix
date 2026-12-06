// diag: quando registrar o jogo parado e quais valores da pilha parecem endereços de retorno
#include <stdio.h>
#include <stdint.h>
#include "../src/diag.h"

static int ok, bad;
#define CHECK(c) do { if (c) ok++; else { bad++; printf("FALHOU linha %d: %s\n", __LINE__, #c); } } while (0)

static int fake_code(uint32_t v, void *ctx) { (void)ctx; return v >= 0x00400000 && v < 0x00500000; }

int main(void) {
    // parado: avisa aos 4, 8, 16, 30 e 60 s, depois a cada minuto
    CHECK(!diag_stall_report(0));
    CHECK(!diag_stall_report(3));
    CHECK(diag_stall_report(4));
    CHECK(!diag_stall_report(5));
    CHECK(diag_stall_report(8));
    CHECK(diag_stall_report(16));
    CHECK(diag_stall_report(30));
    CHECK(diag_stall_report(60));
    CHECK(!diag_stall_report(61));
    CHECK(diag_stall_report(120));
    CHECK(diag_stall_report(180));
    CHECK(!diag_stall_report(150));

    // pilha: só os valores que caem em código, na ordem, até o máximo
    uint32_t stk[] = { 0x12, 0x00401000, 0x7fff0000, 0x00402000, 0x00403000, 0, 0x00404000 };
    uint32_t out[8];
    int n = diag_ret_addrs(stk, 7, fake_code, NULL, out, 8);
    CHECK(n == 4);
    CHECK(out[0] == 0x00401000 && out[1] == 0x00402000 && out[2] == 0x00403000 && out[3] == 0x00404000);
    n = diag_ret_addrs(stk, 7, fake_code, NULL, out, 2);
    CHECK(n == 2 && out[1] == 0x00402000);
    CHECK(diag_ret_addrs(stk, 0, fake_code, NULL, out, 8) == 0);
    CHECK(diag_ret_addrs(NULL, 7, fake_code, NULL, out, 8) == 0);

    // pool de nós do jogo: entradas de 0x78 bytes; bit 0 da palavra +4 LIGADO = livre (0x460880 liga, 0x460970 zera)
    static uint8_t pool[0x78 * 5];
    for (int i = 0; i < 5; i++) pool[0x78 * i + 4] = 1;                      // recém-iniciado: tudo livre
    CHECK(diag_pool_used(pool, 5, 0x78, 4) == 0);
    pool[0x78 * 1 + 4] = 0; pool[0x78 * 3 + 4] = 0; pool[0x78 * 4 + 4] = 2;  // 2 tem o bit 0 desligado: em uso
    CHECK(diag_pool_used(pool, 5, 0x78, 4) == 3);
    CHECK(diag_pool_used(pool, 3, 0x78, 4) == 1);
    pool[0x78 * 0 + 5] = 1;                                                  // byte alto não decide
    CHECK(diag_pool_used(pool, 5, 0x78, 4) == 3);
    CHECK(diag_pool_used(NULL, 5, 0x78, 4) == -1);
    CHECK(diag_pool_used(pool, 0, 0x78, 4) == -1);

    // fases de cena: CCERACUT (67) e CCINTRO..CREDITS (83..93); o resto é jogo ou menu
    CHECK(diag_is_cutscene(67));
    CHECK(diag_is_cutscene(83) && diag_is_cutscene(85) && diag_is_cutscene(93));
    CHECK(!diag_is_cutscene(66) && !diag_is_cutscene(68) && !diag_is_cutscene(82) && !diag_is_cutscene(94));
    CHECK(!diag_is_cutscene(-1) && !diag_is_cutscene(4) && !diag_is_cutscene(16));

    // fala: bytes do buffer de som -> segundos (frequência do buffer x bytes por quadro de som)
    CHECK(diag_audio_secs(176400, 44100, 4) > 0.999 && diag_audio_secs(176400, 44100, 4) < 1.001);
    CHECK(diag_audio_secs(176400, 22050, 4) > 1.999 && diag_audio_secs(176400, 22050, 4) < 2.001);
    CHECK(diag_audio_secs(0, 22050, 4) == 0.0);
    CHECK(diag_audio_secs(1000, 0, 4) < 0 && diag_audio_secs(1000, 22050, 0) < 0);   // sem formato: -1

    printf("%d/%d verificações ok\n", ok, ok + bad);
    return bad != 0;
}
