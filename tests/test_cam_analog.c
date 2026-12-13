#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "../src/cam_analog.h"

int main(void) {
    // 1. Neutralidade na zona morta e simetria com invert_x
    assert(cam_analog_yaw_delta(0, 15, 100, 140, 1) == 0);
    assert(cam_analog_yaw_delta(4800, 15, 100, 140, 1) == 0);   // ~14.6% < 15%
    assert(cam_analog_yaw_delta(-4800, 15, 100, 140, 0) == 0);

    // 2. Deflexao maxima com sensibilidade 100% reproduz +-CAM_YAW_STEP_BASE (+-0x5000)
    assert(cam_analog_yaw_delta(32767, 15, 100, 140, 1) == CAM_YAW_STEP_BASE);
    assert(cam_analog_yaw_delta(-32767, 15, 100, 140, 1) == -CAM_YAW_STEP_BASE);
    assert(cam_analog_yaw_delta(32767, 15, 100, 140, 0) == -CAM_YAW_STEP_BASE);
    assert(cam_analog_yaw_delta(-32767, 15, 100, 140, 0) == CAM_YAW_STEP_BASE);

    // 3. Curva nao-linear: em meio curso, curva=140 deve ser menor que curva=100
    int mid_lin = cam_analog_yaw_delta(18000, 15, 100, 100, 1);
    int mid_crv = cam_analog_yaw_delta(18000, 15, 100, 140, 1);
    assert(mid_crv > 0 && mid_crv < mid_lin);

    // Chute minimo logo apos sair da zona morta
    assert(cam_analog_yaw_delta(5000, 15, 100, 250, 1) == 1024);

    // 4. Limpeza de residuo inerte em cam[0x39] (-4096..4095)
    assert(cam_analog_yaw_apply(4095, 0, 0) == 0);
    assert(cam_analog_yaw_apply(-4096, 0, 0) == 0);
    assert(cam_analog_yaw_apply(4096, 0, 0) == 4096);
    assert(cam_analog_yaw_apply(-4097, 0, 0) == -4097);
    assert(cam_analog_yaw_apply(2000, 0, 1) == 2000);       // botoes segurados nao zeram
    assert(cam_analog_yaw_apply(2000, 1500, 0) == 3500);

    // 5. Altura vertical da camera em 3a pessoa (cam[0x49])
    assert(cam_analog_height_step(400, 0, 15, 100, 140, 0, 0) == 400);
    assert(cam_analog_height_step(720, 0, 15, 100, 140, 0, 1) == CAM_HEIGHT_DEFAULT);
    // invert_y=0: stick para cima (+Y) diminui altura; stick para baixo (-Y) aumenta altura
    int up_h = cam_analog_height_step(400, 32767, 15, 100, 140, 0, 0);
    int dn_h = cam_analog_height_step(400, -32767, 15, 100, 140, 0, 0);
    assert(up_h == 386 && dn_h == 414);
    // invert_y=1 inverte o sentido
    assert(cam_analog_height_step(400, 32767, 15, 100, 140, 1, 0) == 414);
    // Clamps extremos
    assert(cam_analog_height_step(CAM_HEIGHT_MIN, 32767, 15, 250, 100, 0, 0) == CAM_HEIGHT_MIN);
    assert(cam_analog_height_step(CAM_HEIGHT_MAX, -32767, 15, 250, 100, 0, 0) == CAM_HEIGHT_MAX);

    // 6. Mira twin-stick em 1a pessoa (cam_analog_aim_blend)
    signed char sx = 0, sy = 0;
    // Stick direito na zona morta preserva stick esquerdo intacto
    cam_analog_aim_blend(25, -40, 2000, 2000, 15, 100, 140, 0, &sx, &sy);
    assert(sx == 25 && sy == -40);
    // Apenas stick direito atuando
    cam_analog_aim_blend(0, 0, 32767, 0, 15, 100, 140, 0, &sx, &sy);
    assert(sx == 127 && sy == 0);
    // invert_y=1 em Y positivo -> sy negativo
    cam_analog_aim_blend(0, 0, 0, 32767, 15, 100, 140, 1, &sx, &sy);
    assert(sx == 0 && sy == -127);
    // Soma dos dois sticks respeitando saturacao [-127, 127]
    cam_analog_aim_blend(80, -80, 32767, -32767, 15, 100, 140, 0, &sx, &sy);
    assert(sx == 127 && sy == -127);

    printf("test_cam_analog: ok\n");
    return 0;
}
