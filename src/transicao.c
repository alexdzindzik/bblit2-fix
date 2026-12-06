#include "transicao.h"
#include "diag.h"

int tr_scene_change(int old_level, int new_level, int *close, int *open) {
    int any = old_level != new_level && (diag_is_cutscene(old_level) || diag_is_cutscene(new_level));
    *close = any && old_level >= 0;
    *open = any;
    return any;
}

static double clamp01(double v) { return v < 0 ? 0 : v > 1 ? 1 : v; }
double tr_close_alpha(double t) { return clamp01(t / TR_FADE_S); }
double tr_open_alpha(double t) { return 1.0 - clamp01(t / TR_FADE_S); }

double tr_speech_left(unsigned played_bytes, unsigned end_bytes, int mono, int file_read, unsigned freq,
                      unsigned align, double max_s) {
    if (!mono || !file_read || !freq || !align) return 0;
    unsigned real_end = end_bytes / 2;
    if (played_bytes >= real_end) return 0;
    double left = (double)(real_end - played_bytes) / ((double)freq * align);
    return left <= max_s ? left : 0;
}
