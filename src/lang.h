// Escolha do idioma pelas falas do CD (pura, testada em tests/test_lang.c)
#ifndef LANG_H
#define LANG_H
// avail = números das pastas de SPEECH no disco (n), reg = idioma do registro (-1 = sem). Fica o do registro se o
// disco tem as falas dele; senão o menor do disco (o PT-BR só tem 05). -1 = nada no disco (o registro fica).
int lang_pick(const int *avail, int n, int reg);
#endif
