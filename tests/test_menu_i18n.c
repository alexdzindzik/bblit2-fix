// Testes de equivalencia de menus nos 7 idiomas internacionais (src/menu_i18n.c)
#include <stdio.h>
#include "../src/menu_i18n.h"

static int g_fail, g_run;
#define CHECK(c) do { g_run++; if (!(c)) { g_fail++; printf("FALHOU %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

int main(void) {
    // 1. Nulos, vazios e igualdade direta/trim/case CP1252
    CHECK(menu_i18n_eq(NULL, "Voltar") == 0);
    CHECK(menu_i18n_eq("Voltar", NULL) == 0);
    CHECK(menu_i18n_eq("", "") == 0);
    CHECK(menu_i18n_eq("Voltar", "Voltar") == 1);
    CHECK(menu_i18n_eq("  Voltar \t", "voltar") == 1);
    CHECK(menu_i18n_eq("Configura\xe7\xe3o", "CONFIGURA\xc7\xc3O") == 1);

    // 2. Todos os 7 idiomas do menu principal, configuracao, carregar e som
    static const char *const one[] = { "1 Player", "1 Joueur", "1 Spieler", "1 jugador", "1 giocatore", "1 speler" };
    for (int i = 0; i < 6; i++) CHECK(menu_i18n_eq("1 jogador", one[i]) == 1);
    static const char *const cfg[] = { "Configuration", "Konfiguration", "Configurar", "Configurazione", "Configuratie" };
    for (int i = 0; i < 5; i++) CHECK(menu_i18n_eq("Configura\xe7\xe3o", cfg[i]) == 1);
    static const char *const back[] = { "Back", "Retour", "Zur\xfc" "ck", "Retroceder", "Indietro", "Terug" };
    for (int i = 0; i < 6; i++) CHECK(menu_i18n_eq("Voltar", back[i]) == 1);
    static const char *const load[] = { "Load Game", "Charger une partie", "Spiel laden", "Cargar partida", "Carica partita", "Spel laden" };
    for (int i = 0; i < 6; i++) CHECK(menu_i18n_eq("Carregar Jogo", load[i]) == 1);
    CHECK(menu_i18n_eq("Suprimir", "Delete") == 1 && menu_i18n_eq("Suprimir", "L\xf6schen") == 1);
    CHECK(menu_i18n_eq("Carregar", "Laden") == 1 && menu_i18n_eq("Carregar", "Load") == 1);
    CHECK(menu_i18n_eq("M\xfasica", "Music") == 1 && menu_i18n_eq("Efeitos Sonoros", "Geluidseffecten") == 1);

    // 3. Video e controles (trim de espaco duplo do menu.men e caixa CP1252)
    CHECK(menu_i18n_eq("Com Placa 3D", "With 3D Card") == 1 && menu_i18n_eq("Sem Placa 3D", "Ohne 3D-Karte") == 1);
    CHECK(menu_i18n_eq("M\xe9" "dio", "Medium") == 1 && menu_i18n_eq("Brilho", "Brightness") == 1);
    CHECK(menu_i18n_eq("Alto", "\xc9lev\xe9") == 1 && menu_i18n_eq("Alto", "\xe9lev\xe9") == 1);
    CHECK(menu_i18n_eq("Mudar de Her\xf3i", "Helden Wechseln  ") == 1);
    CHECK(menu_i18n_eq("C\xe2mera para a esquerda", "Cam\xe9ra gauche") == 1);
    CHECK(menu_i18n_eq("C\xe2mera para a direita", "Cam\xe9ra Droite") == 1);
    CHECK(menu_i18n_eq("Ponta dos p\xe9s / Careta", "Sneak / Pull a face") == 1);
    CHECK(menu_i18n_eq("Vis\xe3o Primeira Pessoa", "Ego-Perspektive") == 1);
    CHECK(menu_i18n_eq("Jogador configurar:", "Einstellungen f\xfcr:") == 1);
    CHECK(menu_i18n_eq("Tipo de controle:", "Type de contr\xf4le:") == 1);

    // 4. Isolamento entre grupos com intersecao parcial ("Bas" e "Basso")
    CHECK(menu_i18n_eq("Baixo", "Bas") == 1 && menu_i18n_eq("Recuar", "Bas") == 1);
    CHECK(menu_i18n_eq("Baixo", "Basso") == 1 && menu_i18n_eq("Recuar", "Basso") == 1);
    CHECK(menu_i18n_eq("Baixo", "Recuar") == 0);
    CHECK(menu_i18n_eq("1 jogador", "2 jogadores") == 0 && menu_i18n_eq("Load", "Load Game") == 0);

    printf("test_menu_i18n: %d/%d verificacoes ok\n", g_run - g_fail, g_run);
    return g_fail != 0;
}
