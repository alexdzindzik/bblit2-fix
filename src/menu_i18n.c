// Equivalencia de nomes dos menus nos 7 idiomas da edicao internacional (ver menu_i18n.h).
#include "menu_i18n.h"
#include <stddef.h>
#include <string.h>

static unsigned char i18n_lower(unsigned char c) {
    if (c >= 'A' && c <= 'Z') return (unsigned char)(c + ('a' - 'A'));
    if ((c >= 0xC0 && c <= 0xD6) || (c >= 0xD8 && c <= 0xDE)) return (unsigned char)(c + 0x20);
    return c;
}

static const char *i18n_trim(const char *s, size_t *len) {
    while (*s == ' ' || *s == '\t') s++;
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\t')) n--;
    *len = n;
    return s;
}

static int i18n_ci_trim_eq(const char *a, const char *b) {
    size_t na, nb;
    a = i18n_trim(a, &na);
    b = i18n_trim(b, &nb);
    if (na != nb || na == 0) return 0;
    for (size_t i = 0; i < na; i++) {
        if (i18n_lower((unsigned char)a[i]) != i18n_lower((unsigned char)b[i])) return 0;
    }
    return 1;
}

// Grupos canonicos extraidos diretamente das 7 colunas (EN, FR, DE, ES, IT, PT-BR, NL) de menu.men.
// Variantes repetidas (ex.: Bas / Basso em DETAIL_LOW e ACT_DOWN) permanecem isoladas por grupo:
// dois termos so equivalem quando pertencem simultaneamente a um mesmo grupo.
static const char *const G_ONE_PLAYER[] = {
    "1 Player", "1 Joueur", "1 Spieler", "1 jugador", "1 giocatore", "1 jogador", "1 speler", NULL
};
static const char *const G_TWO_PLAYER[] = {
    "2 Players", "2 Joueurs", "2 Spieler", "2 jugadores", "2 giocatori", "2 jogadores", "2 spelers", NULL
};
static const char *const G_CONFIG[] = {
    "Configuration", "Konfiguration", "Configurar", "Configurazione", "Configura\xe7\xe3o", "Configuratie", NULL
};
static const char *const G_LOAD_GAME[] = {
    "Load Game", "Charger une partie", "Spiel laden", "Cargar partida", "Carica partita", "Carregar Jogo", "Spel laden", NULL
};
static const char *const G_QUIT[] = {
    "Quit", "Quitter", "Ende", "Salir", "Esci", "Sair", "Stoppen", NULL
};
static const char *const G_CONTROLS[] = {
    "Controls", "Commandes", "Steuerung", "Controles", "Controlli", "Besturing", NULL
};
static const char *const G_VIDEO[] = {
    "Video", "Vid\xe9o", "Grafik", "V\xed" "deo", "Beeld", NULL
};
static const char *const G_SOUND[] = {
    "Sound", "Son", "Sonido", "Sonoro", "Som", "Geluid", NULL
};
static const char *const G_LANGUAGE[] = {
    "Language", "Langue", "Sprache", "Idioma", "Lingua", "Linguaggio", "L\xedngua", "Taal", NULL
};
static const char *const G_BACK[] = {
    "Back", "Retour", "Zur\xfc" "ck", "Retroceder", "Indietro", "Voltar", "Terug", NULL
};
static const char *const G_DELETE[] = {
    "Delete", "Effacer", "L\xf6schen", "Borrar", "Elimina", "Suprimir", "Vegen", NULL
};
static const char *const G_LOAD_BTN[] = {
    "Load", "Charger", "Laden", "Cargar", "Carica", "Carregar", NULL
};
static const char *const G_MUSIC[] = {
    "Music", "Musique", "Musik", "M\xfasica", "Musica", "Muziek", NULL
};
static const char *const G_SFX[] = {
    "Sound effects", "Effets Sonores", "Soundeffekte", "Efectos de sonido", "Effetti sonori", "Efeitos Sonoros", "Geluidseffecten", NULL
};
static const char *const G_RENDER_3D[] = {
    "With 3D Card", "Avec Carte 3D", "Mit 3D-Karte", "Con Tarjeta 3D", "Con scheda 3D", "Com Placa 3D", "Met 3D-kaart", NULL
};
static const char *const G_RENDER_SW[] = {
    "Without 3D Card", "Sans Carte 3D", "Ohne 3D-Karte", "Sin Tarjeta 3D", "Senza scheda 3D", "Sem Placa 3D", "Zonder 3D-kaart", NULL
};
static const char *const G_DETAIL_LOW[] = {
    "Low", "Bas", "Niedrig", "Bajo", "Basso", "Baixo", "Laag", NULL
};
static const char *const G_DETAIL_MED[] = {
    "Medium", "Moyen", "Mittel", "Medio", "M\xe9" "dio", NULL
};
static const char *const G_DETAIL_HIGH[] = {
    "High", "\xc9lev\xe9", "Hoch", "Alto", "Hoog", NULL
};
static const char *const G_BRIGHTNESS[] = {
    "Brightness", "Luminosit\xe9", "Helligkeit", "Brillo", "Luminosit\xe0", "Brilho", "Helderheid", NULL
};
static const char *const G_ACT_RUN[] = {
    "Run", "Courir", "Rennen", "Correr", "Esegui", NULL
};
static const char *const G_ACT_DOWN[] = {
    "Down", "Bas", "Runter", "Abajo", "Basso", "Recuar", "Omlaag", NULL
};
static const char *const G_ACT_LEFT[] = {
    "Left", "Gauche", "Links", "Izquierda", "Sinistra", "Esquerda", NULL
};
static const char *const G_ACT_RIGHT[] = {
    "Right", "Droite", "Rechts", "Derecha", "Destra", "Direita", NULL
};
static const char *const G_ACT_JUMP[] = {
    "Jump", "Sauter", "Springen", "Saltar", "Salta", NULL
};
static const char *const G_ACT_KICK[] = {
    "Kick / Spin", "Attaque", "Treten", "Patada", "Calcia", "Chutar", "Schoppen", NULL
};
static const char *const G_ACT_SNEAK[] = {
    "Sneak / Pull a face", "Furtivit\xe9 / Grimace", "Schleichen", "de Puntillas", "Striscia", "Ponta dos p\xe9s / Careta", "Sluipen", NULL
};
static const char *const G_ACT_CALL[] = {
    "Call Bugs/Taz", "Appeler un H\xe9ros", "Helden Rufen", "Llamar al H\xe9roe", "Chiama Eroe", "Chamar Her\xf3i", "Held Roepen", NULL
};
static const char *const G_ACT_SWITCH[] = {
    "Switch player", "Changer de H\xe9ros", "Helden Wechseln", "Cambiar al H\xe9roe", "Cambia Eroe", "Mudar de Her\xf3i", "Held Wisselen", NULL
};
static const char *const G_ACT_ACTION[] = {
    "Action", "Aktion", "Acci\xf3n", "Azione", "A\xe7\xe3o", "Actie", NULL
};
static const char *const G_ACT_FPV[] = {
    "First View", "Vue subjective", "Ego-Perspektive", "Vista en Primera Persona", "Visuale Soggettiva", "Vis\xe3o Primeira Pessoa", "Eerste Persoon", NULL
};
static const char *const G_ACT_CAML[] = {
    "Move Camera Left", "Cam\xe9ra gauche", "Kamera nach links", "C\xe1mara hacia la izquierda", "Telecamera verso sinistra", "C\xe2mera para a esquerda", "Camera naar links", NULL
};
static const char *const G_ACT_CAMR[] = {
    "Move Camera Right", "Cam\xe9ra Droite", "Kamera nach rechts", "C\xe1mara hacia la derecha", "Telecamera verso destra", "C\xe2mera para a direita", "Camera naar rechts", NULL
};
static const char *const G_LBL_PLAYER[] = {
    "Player to configure:", "Joueur \xe0 configurer:", "Einstellungen f\xfcr:", "Jugador a configurar:", "Giocatore da configurare:", "Jogador configurar:", "Instellingen voor:", NULL
};
static const char *const G_LBL_CTRL[] = {
    "Control type:", "Type de contr\xf4le:", "Steuerung ausw\xe4hlen:", "Tipo de mando:", "Tipo di controllo:", "Tipo de controle:", "Besturing:", NULL
};
static const char *const G_OPT_P1[] = {
    "Player one", "Joueur 1", "Spieler 1", "Jugador 1", "Giocatore 1", "Jogador 1", "Speler 1", NULL
};
static const char *const G_OPT_P2[] = {
    "Player two", "Joueur 2", "Spieler 2", "Jugador 2", "Giocatore 2", "Jogador 2", "Speler 2", NULL
};
static const char *const G_OPT_KEYB[] = {
    "Keyboard", "Clavier", "Tastatur", "Teclado", "Tastiera", "Toetsenbord", NULL
};
static const char *const G_OPT_JOY[] = {
    "Joystick", NULL
};

static const char *const *const I18N_GROUPS[] = {
    G_ONE_PLAYER, G_TWO_PLAYER, G_CONFIG, G_LOAD_GAME, G_QUIT,
    G_CONTROLS, G_VIDEO, G_SOUND, G_LANGUAGE, G_BACK,
    G_DELETE, G_LOAD_BTN, G_MUSIC, G_SFX,
    G_RENDER_3D, G_RENDER_SW, G_DETAIL_LOW, G_DETAIL_MED, G_DETAIL_HIGH, G_BRIGHTNESS,
    G_ACT_RUN, G_ACT_DOWN, G_ACT_LEFT, G_ACT_RIGHT, G_ACT_JUMP, G_ACT_KICK, G_ACT_SNEAK,
    G_ACT_CALL, G_ACT_SWITCH, G_ACT_ACTION, G_ACT_FPV, G_ACT_CAML, G_ACT_CAMR,
    G_LBL_PLAYER, G_LBL_CTRL, G_OPT_P1, G_OPT_P2, G_OPT_KEYB, G_OPT_JOY
};

static int group_has(const char *const *grp, const char *s) {
    for (int i = 0; grp[i]; i++) {
        if (i18n_ci_trim_eq(grp[i], s)) return 1;
    }
    return 0;
}

int menu_i18n_eq(const char *a, const char *b) {
    if (!a || !b || !*a || !*b) return 0;
    if (i18n_ci_trim_eq(a, b)) return 1;
    for (size_t i = 0; i < sizeof I18N_GROUPS / sizeof I18N_GROUPS[0]; i++) {
        if (group_has(I18N_GROUPS[i], a) && group_has(I18N_GROUPS[i], b)) return 1;
    }
    return 0;
}
