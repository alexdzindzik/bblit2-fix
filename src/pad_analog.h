// Decodificação analógica 360° proporcional e máquina de vibração PS1 DualShock.
// Puro C11: sem Windows.h nem OpenGL.
#ifndef PAD_ANALOG_H
#define PAD_ANALOG_H

// Bits de direção no pad interno de bblit2.exe (out_pad[0..3], verificados em FUN_00460f10 e FUN_00461090)
#define PAD_DIR_UP    0x1000u
#define PAD_DIR_RIGHT 0x2000u
#define PAD_DIR_DOWN  0x4000u
#define PAD_DIR_LEFT  0x8000u
#define PAD_DIR_MASK  0xF000u

// Converte eixo XInput (-32768..32767) para byte PS1 DualShock (0..255, centro 128).
// invert != 0 inverte o eixo (usado em Y: XInput +Y = cima, PS1 Y = 0 cima / 255 baixo).
unsigned char pad_analog_ps1_byte(int axis, int invert);

// Decodifica analógico 16-bit XInput (lx, ly; +X direita, +Y cima) com zona morta circular radial
// (deadzone_pct: 0..50) e curva de resposta (curve_pct: 100..250, 100=linear, 135=suave).
// Devolve 1 se fora da zona morta, 0 se no centro.
// Preenche *out_sx e *out_sy em [-127, +127] (+X direita, +Y cima) e *out_dir_mask (PAD_DIR_*).
int pad_analog_stick(int lx, int ly, int deadzone_pct, int curve_pct,
                     signed char *out_sx, signed char *out_sy, unsigned short *out_dir_mask);

// Registradores de vibração PS1 DualShock do motor (0x4d2bc3..0x4d2bc9 por jogador, passo 10 bytes).
typedef struct {
    unsigned char small_timer; // +0 (0x4d2bc3): quadros restantes do motor leve (alta freq.)
    unsigned char large_timer; // +1 (0x4d2bc4): quadros restantes do motor pesado (baixa freq.)
    unsigned char large_power; // +2 (0x4d2bc5): intensidade 0..255
    unsigned char large_ramp;  // +3 (0x4d2bc6): se != 0, atenua linearmente power * timer / ramp
    unsigned char small_out;   // +4 (0x4d2bc7): saída 0 ou 1
    unsigned char large_out;   // +5 (0x4d2bc8): saída 0..255
    unsigned char pattern;     // +6 (0x4d2bc9): se != 0, índice em pat_table (0x4d28e0)
} PAD_RUMBLE_REG;

// Avança 1 tick da máquina de vibração PS1 (fiel a FUN_00460da0) e converte para motores XInput (0..65535).
// active == 0 (pausa, cena, sem foco ou desligado) zera temporizadores e motores.
void pad_rumble_step(PAD_RUMBLE_REG *r, const unsigned char *pat_table, int active, int strength_pct,
                     unsigned short *out_left, unsigned short *out_right);

#endif
