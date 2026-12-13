#pragma once

#define CAM_YAW_STEP_BASE 0x5000
#define CAM_HEIGHT_DEFAULT 400
#define CAM_HEIGHT_MIN 180
#define CAM_HEIGHT_MAX 850

// Delta de velocidade angular horizontal (20.12 fixed-point) para cam[0x39] a partir do stick direito X.
// invert_x != 0 corresponde a invert_camera_stick=1 (direita soma +delta, como K_CAML).
int cam_analog_yaw_delta(int rx, int deadzone_pct, int sens_pct, int curve_pct, int invert_x);

// Aplica delta ao acumulador de velocidade cam[0x39]; limpa residuo inerte (-4096..4095) quando neutro.
int cam_analog_yaw_apply(int cur_vel, int delta, int buttons_lr);

// Atualiza elevacao vertical da camera em 3a pessoa (cam[0x49], padrao 400).
// invert_y=0: stick para cima reduz altura (olha para cima); reset!=0 restaura 400.
int cam_analog_height_step(int cur_height, int ry, int deadzone_pct, int sens_pct, int curve_pct, int invert_y, int reset);

// Combina mira do stick direito (1a pessoa) com o vetor ja lido do stick esquerdo em [-127, 127].
void cam_analog_aim_blend(signed char orig_sx, signed char orig_sy, int rx, int ry,
                          int deadzone_pct, int sens_pct, int curve_pct, int invert_y,
                          signed char *out_sx, signed char *out_sy);
