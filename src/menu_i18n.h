// Equivalencia de nomes dos menus nos 7 idiomas da edicao internacional (CP1252 de menu.men).
// Puro C11: sem OpenGL nem Windows.
#ifndef MENU_I18N_H
#define MENU_I18N_H

// Devolve 1 se 'a' e 'b' forem iguais (ignorando espacos nas pontas e maiusculas/minusculas CP1252)
// ou pertencerem ao mesmo grupo canonico de itens do menu.men nos 7 idiomas.
int menu_i18n_eq(const char *a, const char *b);

#endif
