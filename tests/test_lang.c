// Testes da escolha do idioma (rodam no Linux, antes da compilação da DLL): bash build.sh
#include <stdio.h>
#include "../src/lang.h"

static int g_fail, g_run;
#define CHECK(c) do { g_run++; if (!(c)) { g_fail++; printf("FALHOU %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

int main(void) {
    const int br[] = { 5 };                          // disco PT-BR: só SPEECH\05
    CHECK(lang_pick(br, 1, 0) == 5);                 // registro em inglês: falas em português
    CHECK(lang_pick(br, 1, 5) == 5);
    CHECK(lang_pick(br, 1, -1) == 5);                // sem registro
    const int intl[] = { 0, 1, 2, 3, 4, 5 };         // disco internacional, 6 idiomas
    CHECK(lang_pick(intl, 6, 0) == 0);
    CHECK(lang_pick(intl, 6, 1) == 1);               // francês escolhido na instalação continua francês
    CHECK(lang_pick(intl, 6, 3) == 3);
    CHECK(lang_pick(intl, 6, -1) == 0);              // sem registro: o primeiro do disco
    CHECK(lang_pick(intl, 6, 9) == 0);               // idioma sem falas no disco: o primeiro
    const int odd[] = { 4, 2 };                      // ordem da listagem não importa: o menor
    CHECK(lang_pick(odd, 2, 1) == 2);
    CHECK(lang_pick(odd, 2, 4) == 4);
    CHECK(lang_pick(NULL, 0, 1) == -1);              // nada encontrado: não mexe no registro
    printf("%d/%d verificações ok\n", g_run - g_fail, g_run);
    return g_fail ? 1 : 0;
}
