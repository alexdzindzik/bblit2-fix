#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "../src/pad_analog.h"

int main(void) {
    // 1. Conversão para byte DualShock PS1 (centro 128; Y invertido)
    assert(pad_analog_ps1_byte(0, 0) == 128);
    assert(pad_analog_ps1_byte(0, 1) == 128);
    assert(pad_analog_ps1_byte(32767, 0) == 255);
    assert(pad_analog_ps1_byte(-32768, 0) == 1);
    assert(pad_analog_ps1_byte(32767, 1) == 1);
    assert(pad_analog_ps1_byte(-32768, 1) == 255);

    // 2. Zona morta circular radial + ausência de trava axial
    signed char sx = 99, sy = 99;
    unsigned short mask = 0xFFFFu;
    assert(pad_analog_stick(0, 0, 15, 135, &sx, &sy, &mask) == 0);
    assert(sx == 0 && sy == 0 && mask == 0);
    // Raio ~14% (dentro de 15%) -> morto
    assert(pad_analog_stick(3200, 3200, 15, 135, &sx, &sy, &mask) == 0);
    assert(sx == 0 && sy == 0 && mask == 0);

    // Inclinação leve fora de eixo: (32767, 6500) não pode travar em Y == 0
    assert(pad_analog_stick(32767, 6500, 15, 100, &sx, &sy, &mask) == 1);
    assert(sx > 100 && sy > 15);
    assert(mask == (PAD_DIR_RIGHT | PAD_DIR_UP));

    // 3. Proporcionalidade e curva de sensibilidade
    signed char sx_low = 0, sy_low = 0, sx_lin = 0, sy_lin = 0, sx_crv = 0, sy_crv = 0;
    unsigned short m2 = 0;
    assert(pad_analog_stick(12000, 0, 15, 100, &sx_low, &sy_low, &m2) == 1);
    assert(pad_analog_stick(32767, 0, 15, 100, &sx_lin, &sy_lin, &m2) == 1);
    assert(sx_low > 0 && sx_low < sx_lin && sx_lin == 127 && sy_low == 0);
    // Em inclinação média (~55%), curva 135 deve ser menor (mais precisa) que linear 100
    signed char mid_lin = 0, mid_crv = 0, dummy = 0;
    assert(pad_analog_stick(18000, 0, 15, 100, &mid_lin, &dummy, &m2) == 1);
    assert(pad_analog_stick(18000, 0, 15, 135, &mid_crv, &dummy, &m2) == 1);
    assert(mid_crv > 0 && mid_crv < mid_lin);
    (void)sx_crv; (void)sy_crv;

    // 4. Micro-inclinação logo após zona morta não colapsa para (0, 0)
    // Raio 15.1% ao longo de X (4948 / 32767 = 0.1510)
    assert(pad_analog_stick(4948, 0, 15, 250, &sx, &sy, &mask) == 1);
    assert(sx >= 1 && sy == 0 && mask == PAD_DIR_RIGHT);

    // 5. Precisão angular de 360° em 16 ângulos
    const double pi = 3.14159265358979323846;
    for (int k = 0; k < 16; k++) {
        double ang = (2.0 * pi * (double)k) / 16.0;
        int lx = (int)lround(cos(ang) * 28000.0);
        int ly = (int)lround(sin(ang) * 28000.0);
        assert(pad_analog_stick(lx, ly, 15, 135, &sx, &sy, &mask) == 1);
        double got_ang = atan2((double)sy, (double)sx);
        double diff = atan2(sin(got_ang - ang), cos(got_ang - ang));
        assert(fabs(diff) < (2.0 * pi / 180.0));   // margem < 2° mesmo com quantização int8 [-127..127]
    }

    // 6. Máquina de vibração PS1 DualShock -> XInput
    PAD_RUMBLE_REG reg;
    memset(&reg, 0, sizeof reg);
    unsigned char pat[16] = { 0 };
    pat[3] = 200;
    unsigned short left = 999, right = 999;

    // Motor leve: 2 ticks
    reg.small_timer = 2;
    pad_rumble_step(&reg, pat, 1, 100, &left, &right);
    assert(reg.small_timer == 1 && reg.small_out == 1 && right == 65535 && left == 0);
    pad_rumble_step(&reg, pat, 1, 100, &left, &right);
    assert(reg.small_timer == 0 && reg.small_out == 1 && right == 65535);
    pad_rumble_step(&reg, pat, 1, 100, &left, &right);
    assert(reg.small_out == 0 && right == 0);

    // Motor pesado constante com escala de 50%
    memset(&reg, 0, sizeof reg);
    reg.large_timer = 2; reg.large_power = 255; reg.large_ramp = 0;
    pad_rumble_step(&reg, pat, 1, 50, &left, &right);
    assert(reg.large_out == 255 && left == (65535u * 50u) / 100u && right == 0);

    // Rampa linear: large_timer=4 -> 3, ramp=4, power=200 => out = 200 * 3 / 4 = 150
    memset(&reg, 0, sizeof reg);
    reg.large_timer = 4; reg.large_power = 200; reg.large_ramp = 4;
    pad_rumble_step(&reg, pat, 1, 100, &left, &right);
    assert(reg.large_timer == 3 && reg.large_out == 150 && left == 150u * 257u);

    // Tabela de padrões: pattern=3 -> pat[3] = 200
    memset(&reg, 0, sizeof reg);
    reg.large_timer = 2; reg.pattern = 3;
    pad_rumble_step(&reg, pat, 1, 100, &left, &right);
    assert(reg.large_out == 200 && left == 200u * 257u);

    // Pausa / sem foco zera tudo
    pad_rumble_step(&reg, pat, 0, 100, &left, &right);
    assert(reg.small_timer == 0 && reg.large_timer == 0 && reg.large_out == 0 && left == 0 && right == 0);

    printf("test_pad_analog: ok\n");
    return 0;
}
