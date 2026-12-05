// Escolha do idioma pelas falas do CD (pura, testada em tests/test_lang.c)
#include "lang.h"
#include <stddef.h>

int lang_pick(const int *avail, int n, int reg) {
    if (!avail || n <= 0) return -1;
    int low = avail[0];
    for (int i = 0; i < n; i++) {
        if (avail[i] == reg) return reg;
        if (avail[i] < low) low = avail[i];
    }
    return low;
}
