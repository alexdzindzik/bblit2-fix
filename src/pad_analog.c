// Decodificação analógica 360° proporcional e máquina de vibração PS1 DualShock (ver pad_analog.h).
#include <math.h>
#include <stddef.h>
#include "pad_analog.h"

static double clampd(double x, double lo, double hi) {
    return x < lo ? lo : x > hi ? hi : x;
}

static int clampi(int x, int lo, int hi) {
    return x < lo ? lo : x > hi ? hi : x;
}

unsigned char pad_analog_ps1_byte(int axis, int invert) {
    double v = clampd((double)axis / 32767.0, -1.0, 1.0);
    if (invert) v = -v;
    int b = (int)lround(128.0 + v * 127.0);
    return (unsigned char)clampi(b, 0, 255);
}

int pad_analog_stick(int lx, int ly, int deadzone_pct, int curve_pct,
                     signed char *out_sx, signed char *out_sy, unsigned short *out_dir_mask) {
    int dzp = clampi(deadzone_pct, 0, 50);
    int crv = clampi(curve_pct, 100, 250);

    double nx = clampd((double)lx / 32767.0, -1.0, 1.0);
    double ny = clampd((double)ly / 32767.0, -1.0, 1.0);
    double r = hypot(nx, ny);
    double dz = (double)dzp / 100.0;

    if (r <= dz || r <= 1e-6) {
        if (out_sx) *out_sx = 0;
        if (out_sy) *out_sy = 0;
        if (out_dir_mask) *out_dir_mask = 0;
        return 0;
    }

    double r_norm = clampd((r - dz) / (1.0 - dz), 0.0, 1.0);
    double r_out = pow(r_norm, (double)crv / 100.0);
    double ux = nx / r;
    double uy = ny / r;

    int isx = clampi((int)lround(ux * r_out * 127.0), -127, 127);
    int isy = clampi((int)lround(uy * r_out * 127.0), -127, 127);

    // Garante resposta mínima de 1 unidade logo após sair da zona morta
    if (isx == 0 && isy == 0) {
        if (fabs(ux) >= fabs(uy)) isx = ux >= 0.0 ? 1 : -1;
        else isy = uy >= 0.0 ? 1 : -1;
    }

    unsigned short mask = 0;
    if (isx < 0) mask |= PAD_DIR_LEFT;
    else if (isx > 0) mask |= PAD_DIR_RIGHT;
    if (isy > 0) mask |= PAD_DIR_UP;
    else if (isy < 0) mask |= PAD_DIR_DOWN;

    if (out_sx) *out_sx = (signed char)isx;
    if (out_sy) *out_sy = (signed char)isy;
    if (out_dir_mask) *out_dir_mask = mask;
    return 1;
}

void pad_rumble_step(PAD_RUMBLE_REG *r, const unsigned char *pat_table, int active, int strength_pct,
                     unsigned short *out_left, unsigned short *out_right) {
    int sp = clampi(strength_pct, 0, 100);
    if (!r) {
        if (out_left) *out_left = 0;
        if (out_right) *out_right = 0;
        return;
    }

    if (!active || sp == 0) {
        r->small_timer = 0;
        r->large_timer = 0;
        r->small_out = 0;
        r->large_out = 0;
        if (out_left) *out_left = 0;
        if (out_right) *out_right = 0;
        return;
    }

    if (r->small_timer == 0) {
        r->small_out = 0;
    } else {
        r->small_timer--;
        r->small_out = 1;
    }

    if (r->large_timer == 0) {
        r->large_out = 0;
    } else {
        r->large_timer--;
        if (r->pattern != 0 && pat_table != NULL) {
            r->large_out = pat_table[r->pattern];
        } else if (r->large_ramp == 0) {
            r->large_out = r->large_power;
        } else {
            r->large_out = (unsigned char)(((unsigned)r->large_power * (unsigned)r->large_timer) / (unsigned)r->large_ramp);
        }
    }

    unsigned left = ((unsigned)r->large_out * 257u * (unsigned)sp) / 100u;
    if (left > 65535u) left = 65535u;
    unsigned right = r->small_out ? ((65535u * (unsigned)sp) / 100u) : 0u;

    if (out_left) *out_left = (unsigned short)left;
    if (out_right) *out_right = (unsigned short)right;
}
