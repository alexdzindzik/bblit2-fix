// Camera analogica proporcional (3a pessoa horizontal/vertical) e mira twin-stick em 1a pessoa.
#include <math.h>
#include <stddef.h>
#include "cam_analog.h"

static double clampd(double x, double lo, double hi) {
    return x < lo ? lo : x > hi ? hi : x;
}

static int clampi(int x, int lo, int hi) {
    return x < lo ? lo : x > hi ? hi : x;
}

int cam_analog_yaw_delta(int rx, int deadzone_pct, int sens_pct, int curve_pct, int invert_x) {
    int dzp = clampi(deadzone_pct, 0, 50);
    int sens = clampi(sens_pct, 30, 250);
    int crv = clampi(curve_pct, 100, 250);

    double nx = clampd((double)rx / 32767.0, -1.0, 1.0);
    double ax = fabs(nx);
    double dz = (double)dzp / 100.0;

    if (ax <= dz || ax <= 1e-6) return 0;

    double m = clampd((ax - dz) / (1.0 - dz), 0.0, 1.0);
    double out = pow(m, (double)crv / 100.0);
    int mag = (int)lround(out * (double)CAM_YAW_STEP_BASE * ((double)sens / 100.0));
    if (mag < 1024) mag = 1024;

    if (invert_x) return nx > 0.0 ? mag : -mag;
    return nx > 0.0 ? -mag : mag;
}

int cam_analog_yaw_apply(int cur_vel, int delta, int buttons_lr) {
    if (delta == 0) {
        if (!buttons_lr && cur_vel > -4097 && cur_vel < 4096) return 0;
        return cur_vel;
    }
    return cur_vel + delta;
}

int cam_analog_height_step(int cur_height, int ry, int deadzone_pct, int sens_pct, int curve_pct, int invert_y, int reset) {
    if (reset) return CAM_HEIGHT_DEFAULT;

    int dzp = clampi(deadzone_pct, 0, 50);
    int sens = clampi(sens_pct, 30, 250);
    int crv = clampi(curve_pct, 100, 250);

    double ny = clampd((double)ry / 32767.0, -1.0, 1.0);
    double ay = fabs(ny);
    double dz = (double)dzp / 100.0;

    if (ay <= dz || ay <= 1e-6) return clampi(cur_height, CAM_HEIGHT_MIN, CAM_HEIGHT_MAX);

    double m = clampd((ay - dz) / (1.0 - dz), 0.0, 1.0);
    double out = pow(m, (double)crv / 100.0);
    int step = (int)lround(out * 14.0 * ((double)sens / 100.0));
    if (step < 1) step = 1;

    int dir = invert_y ? (ny > 0.0 ? 1 : -1) : (ny > 0.0 ? -1 : 1);
    return clampi(cur_height + dir * step, CAM_HEIGHT_MIN, CAM_HEIGHT_MAX);
}

void cam_analog_aim_blend(signed char orig_sx, signed char orig_sy, int rx, int ry,
                          int deadzone_pct, int sens_pct, int curve_pct, int invert_y,
                          signed char *out_sx, signed char *out_sy) {
    int dzp = clampi(deadzone_pct, 0, 50);
    int sens = clampi(sens_pct, 30, 250);
    int crv = clampi(curve_pct, 100, 250);

    double nx = clampd((double)rx / 32767.0, -1.0, 1.0);
    double ny = clampd((double)ry / 32767.0, -1.0, 1.0);
    double r = hypot(nx, ny);
    double dz = (double)dzp / 100.0;

    if (r <= dz || r <= 1e-6) {
        if (out_sx) *out_sx = orig_sx;
        if (out_sy) *out_sy = orig_sy;
        return;
    }

    double r_norm = clampd((r - dz) / (1.0 - dz), 0.0, 1.0);
    double r_out = pow(r_norm, (double)crv / 100.0);
    double scale = 127.0 * ((double)sens / 100.0);
    double ux = nx / r;
    double uy = (invert_y ? -ny : ny) / r;

    int ax = (int)lround(ux * r_out * scale);
    int ay = (int)lround(uy * r_out * scale);
    if (ax == 0 && ay == 0) {
        if (fabs(ux) >= fabs(uy)) ax = ux >= 0.0 ? 1 : -1;
        else ay = uy >= 0.0 ? 1 : -1;
    }

    if (out_sx) *out_sx = (signed char)clampi((int)orig_sx + ax, -127, 127);
    if (out_sy) *out_sy = (signed char)clampi((int)orig_sy + ay, -127, 127);
}
