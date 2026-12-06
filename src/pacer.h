// Horários dos quadros extras dentro de um tick do jogo (60 fps, etapa 1). Puro, em unidades de QPC.
#ifndef PACER_H
#define PACER_H

// QPC por quadro: freq / fps, arredondado.
long long pacer_period(long long freq, int fps);
// Próximo quadro extra: o primeiro ponto da grade g0 + m·period que é > after e cai em
// [start + period/2, end − max(margin, period/2)). O quadro do próprio jogo (na troca de tick) ocupa o lugar do
// ponto da grade mais próximo dele, por isso meio período de folga nas pontas; assim a média fica em fps.
// Devolve −1 se não houver.
long long pacer_next(long long g0, long long period, long long start, long long after, long long end, long long margin);

// fps do ini -> fps usado: 30 = desligado (o jogo original); 0 = taxa do monitor, entre 60 e 240 (monitor que
// informa 0 ou 1 Hz, o padrão do driver, conta como 60); 31 a 360 = o próprio valor; qualquer outro = 30.
int pacer_fps(int cfg_fps, int monitor_hz);

// Estado do jogo em 0x4d0800, visto no log ("frontend: estado"): 10 e 4 vídeos de abertura, 2 menus, 5 e 6 carga,
// 1 dentro da fase (também na troca de fase pelo jogo), 11 saindo dela.
#define PACER_STATE_LEVEL 1
// Qualidade automática: esta janela de ~2 s conta como lenta? Só dentro da fase, com o jogo em foco, o FBO ativo
// (é o antisserrilhado dele que se reduz) e fps em [8, 26.5): abaixo de 8 é travada (carga, alt-tab), não lentidão.
int pacer_slow_window(int auto_quality, int focused, int game_state, int fbo_ok, double fps);

// Tempo do tick do jogo, calculado em 0x415560 (QPC): [0x639af0] período, [0x639b20] −período, [0x639ad8] meio
// período (folga da espera) e [0x639af8] −30 períodos (atraso que faz o jogo desistir de alcançar o relógio).
typedef struct { long long period, neg_period, half, neg_30; } PACER_TICK;
// Os quatro valores para o jogo rodar a pct% dos ticks por segundo originais (25 a 100; fora disso, 100 ou 25).
void pacer_tick_scale(const PACER_TICK *base, int pct, PACER_TICK *out);

#endif
