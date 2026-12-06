// Transição das cenas como no PS1 (scene_fade=1): na troca de fase em que entra ou sai uma cena (CC*), a última
// imagem escurece em 1 s (no PS1, o tempo do CD carregando) e a fase seguinte clareia a partir do preto em mais 1 s.
// E a fala que o roteiro manda parar antes do fim do áudio termina durante o escurecimento. Contas puras, testadas em
// tests/test_transicao.c.
#ifndef TRANSICAO_H
#define TRANSICAO_H

#define TR_FADE_S 1.0   // segundos para fechar e para abrir

// 1 se a troca da fase old (-1 = nenhuma em jogo) para new envolve uma cena; *close = escurecer a imagem da fase que
// sai (só se havia fase em jogo), *open = clarear a que entra
int tr_scene_change(int old_level, int new_level, int *close, int *open);

// preto por cima da imagem, de 0 (nada) a 1 (preto), t segundos depois de começar a fechar ou a abrir
double tr_close_alpha(double t);
double tr_open_alpha(double t);

// Fala que o roteiro mandou parar: quantos segundos ainda deixar tocar (0 = parar agora). Só fala mono, com o arquivo
// já todo lido (o resto está no buffer), e só se faltar no máximo max_s. O áudio de verdade ocupa metade do fim que
// o jogo calcula (end_bytes): cada amostra mono vai num lado do quadro estéreo, mas a conta do jogo conta as duas.
double tr_speech_left(unsigned played_bytes, unsigned end_bytes, int mono, int file_read, unsigned freq,
                      unsigned align, double max_s);

#endif
