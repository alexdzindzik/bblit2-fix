// Testes da tradução de endereços (src/addrmap.c), rodam no Linux: bash build.sh
#include <stdio.h>
#include <string.h>
#include "../src/addrmap.h"

static int g_fail, g_run;
#define CHECK(c) do { g_run++; if (!(c)) { g_fail++; printf("FALHOU %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

static const ADDR_SEG S[] = {
    { 0x401000, 0x4013b5, 0 }, { 0x4013c7, 0x401500, -0x11 }, { 0x401500, 0x402000, 0x70 },   // código
    { 0x481000, 0x4cca9c, 0 }, { 0x4d27c0, 0x5e73f4, -0x440 },                                  // dados
};
#define SN ((int)(sizeof S / sizeof S[0]))
static unsigned map(unsigned a) { return addr_map(S, SN, a); }

static void test_map(void) {
    CHECK(addr_map(S, SN, 0x401000) == 0x401000);
    CHECK(addr_map(S, SN, 0x4013b4) == 0x4013b4);
    CHECK(addr_map(S, SN, 0x4013b5) == 0);                  // fim exclusivo, no buraco entre trechos
    CHECK(addr_map(S, SN, 0x4013c7) == 0x4013b6);
    CHECK(addr_map(S, SN, 0x401500) == 0x401570);           // trechos encostados: vale o seguinte
    CHECK(addr_map(S, SN, 0x4d0844) == 0);                  // dado entre trechos: sem tradução
    CHECK(addr_map(S, SN, 0x4d2bd4) == 0x4d2794);
    CHECK(addr_map(S, SN, 0x5e73f4) == 0);
    CHECK(addr_map(S, SN, 0x400fff) == 0 && addr_map(S, SN, 0x700000) == 0);
    CHECK(addr_map(S, 0, 0x401000) == 0 && addr_map(NULL, 0, 0x401000) == 0);
}

static void le32(unsigned char *p, unsigned v) { p[0] = v; p[1] = v >> 8; p[2] = v >> 16; p[3] = v >> 24; }

static void test_code_match(void) {
    unsigned char want[16], have[16];
    // bytes iguais
    memcpy(want, "\x8b\x4c\x24\x04\x8b\x44\x24\x0c", 8); memcpy(have, want, 8);
    CHECK(addr_code_match(have, 0x401570, want, 0x401500, 8, map));
    have[2] = 0x25;                                          // um byte diferente que não é endereço
    CHECK(!addr_code_match(have, 0x401570, want, 0x401500, 8, map));
    // mov al, [0x4d2bd4] (a0 + endereço) -> [0x4d2794] na outra versão; depois "cmp al, 2"
    want[0] = 0xa0; le32(want + 1, 0x4d2bd4); want[5] = 0x3c; want[6] = 0x02;
    have[0] = 0xa0; le32(have + 1, 0x4d2794); have[5] = 0x3c; have[6] = 0x02;
    CHECK(addr_code_match(have, 0x401570, want, 0x401500, 7, map));
    le32(have + 1, 0x4d2798);                               // endereço errado
    CHECK(!addr_code_match(have, 0x401570, want, 0x401500, 7, map));
    le32(have + 1, 0x4d0844);                               // nem traduz
    CHECK(!addr_code_match(have, 0x401570, want, 0x401500, 7, map));
    // call rel32: no brasileiro em 0x4013d0 chama 0x401600; na outra versão (0x4013bf) chama 0x401670
    want[0] = 0xe8; le32(want + 1, 0x401600 - (0x4013d0 + 5));
    have[0] = 0xe8; le32(have + 1, 0x401670 - (0x4013bf + 5));
    CHECK(addr_code_match(have, 0x4013bf, want, 0x4013d0, 5, map));
    le32(have + 1, 0x401600 - (0x4013bf + 5));              // destino sem traduzir: errado
    CHECK(!addr_code_match(have, 0x4013bf, want, 0x4013d0, 5, map));
    // endereço absoluto que só difere no 2º byte: a janela de 4 bytes começa antes da diferença
    want[0] = 0x68; le32(want + 1, 0x4d2bd4); have[0] = 0x68; le32(have + 1, 0x4d2794);
    CHECK(addr_code_match(have, 0x401570, want, 0x401500, 5, map));
    // diferença nos últimos bytes sem espaço para 4: falha
    memcpy(want, "\x90\x90\x90", 3); memcpy(have, "\x90\x90\x91", 3);
    CHECK(!addr_code_match(have, 0x401570, want, 0x401500, 3, map));
    CHECK(addr_code_match(have, 0x401570, want, 0x401500, 0, map));
}

int main(void) {
    test_map(); test_code_match();
    printf("%d/%d verificações ok\n", g_run - g_fail, g_run);
    return g_fail != 0;
}
