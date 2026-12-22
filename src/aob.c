// Scanner AoB (Array of Bytes) hibrido v3: ancora codigo + extrai globais em janelas locais por funcao.
#include <string.h>
#include "aob.h"

#define AOB_MAX_PAT 64

// Converte um caractere hexadecimal ('0'..'9', 'a'..'f', 'A'..'F') em 0..15; devolve -1 se invalido.
static int hex_val(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

// Interpreta uma assinatura textual (ex.: "8b 4c ?? 04") em vetores de bytes e mascara.
// Devolve a quantidade de bytes ou -1 se o padrao for invalido/maior que AOB_MAX_PAT.
static int parse_pattern(const char *pattern, unsigned char *bytes, unsigned char *mask) {
    if (!pattern) return -1;
    int n = 0;
    const char *p = pattern;
    while (*p) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
        if (!*p) break;
        if (n >= AOB_MAX_PAT) return -1;
        if (!p[1]) return -1;
        if (p[0] == '?' && p[1] == '?') {
            bytes[n] = 0;
            mask[n] = 0;
        } else {
            int hi = hex_val(p[0]);
            int lo = hex_val(p[1]);
            if (hi < 0 || lo < 0) return -1;
            bytes[n] = (unsigned char)((hi << 4) | lo);
            mask[n] = 1;
        }
        p += 2;
        if (*p && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') return -1;
        n++;
    }
    return n > 0 ? n : -1;
}

// Procura um padrao AoB em buf[0..len). Devolve 1 se unico (gravando base_va + pos + offset em out_va),
// 0 se nao encontrado ou -1 se ambiguo/invalido.
int aob_scan_unique(const unsigned char *buf, size_t len, unsigned base_va, const char *pattern, int offset, unsigned *out_va) {
    if (out_va) *out_va = 0;
    if (!buf || !pattern) return -1;

    unsigned char pat[AOB_MAX_PAT];
    unsigned char mask[AOB_MAX_PAT];
    int m = parse_pattern(pattern, pat, mask);
    if (m <= 0) return -1;
    if (len < (size_t)m) return 0;

    int hits = 0;
    size_t match_pos = 0;
    size_t limit = len - (size_t)m;
    for (size_t i = 0; i <= limit; i++) {
        int ok = 1;
        for (int j = 0; j < m; j++) {
            if (mask[j] && buf[i + (size_t)j] != pat[j]) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            match_pos = i;
            hits++;
            if (hits > 1) return -1;
        }
    }

    if (hits == 0) return 0;
    if (out_va) {
        long long va = (long long)base_va + (long long)match_pos + (long long)offset;
        *out_va = (unsigned)va;
    }
    return 1;
}

// Le um uint32 little-endian em va dentro de buf[0..len) baseado em base_va; devolve 0 se fora dos limites.
unsigned aob_read_u32(const unsigned char *buf, size_t len, unsigned base_va, unsigned va) {
    if (!buf || len < 4 || va < base_va) return 0;
    size_t off = (size_t)(va - base_va);
    if (off > len - 4) return 0;
    return (unsigned)buf[off]
         | ((unsigned)buf[off + 1] << 8)
         | ((unsigned)buf[off + 2] << 16)
         | ((unsigned)buf[off + 3] << 24);
}

// Calcula o endereco de destino de uma instrucao CALL (0xE8) ou JMP (0xE9) rel32 em call_va.
unsigned aob_read_rel32_target(const unsigned char *buf, size_t len, unsigned base_va, unsigned call_va) {
    if (!buf || len < 5 || call_va < base_va) return 0;
    size_t off = (size_t)(call_va - base_va);
    if (off > len - 5) return 0;
    unsigned char op = buf[off];
    if (op != 0xE8u && op != 0xE9u) return 0;
    unsigned raw = aob_read_u32(buf, len, base_va, call_va + 1u);
    int rel = (int)raw;
    return (unsigned)((long long)call_va + 5LL + (long long)rel);
}

// Lista todas as chamadas CALL rel32 dentro de .text que apontam para target_va (ate max_calls em out_calls).
int aob_find_calls_to(const unsigned char *text, size_t text_len, unsigned text_va, unsigned target_va,
                      unsigned *out_calls, int max_calls) {
    if (!text || text_len < 5 || !target_va) return 0;
    int count = 0;
    size_t limit = text_len - 5u;
    for (size_t i = 0; i <= limit; i++) {
        if (text[i] != 0xE8u) continue;
        unsigned cva = text_va + (unsigned)i;
        if (aob_read_rel32_target(text, text_len, text_va, cva) == target_va) {
            if (out_calls && count < max_calls) out_calls[count] = cva;
            count++;
        }
    }
    return count;
}

// Procura um padrao unico em uma janela local [fn_va, fn_va + win_len) e extrai o uint32 em +imm_off.
static unsigned win_scan_u32(const unsigned char *text, size_t text_len, unsigned text_va,
                              unsigned fn_va, size_t win_len, const char *pat, int imm_off, int *globals_ok) {
    if (!text || !fn_va || fn_va < text_va) return 0;
    size_t off = (size_t)(fn_va - text_va);
    if (off >= text_len) return 0;
    size_t avail = text_len - off;
    if (win_len > avail) win_len = avail;
    unsigned site = 0;
    if (aob_scan_unique(text + off, win_len, fn_va, pat, imm_off, &site) != 1) return 0;
    unsigned val = aob_read_u32(text + off, win_len, fn_va, site);
    if (val && globals_ok) (*globals_ok)++;
    return val;
}

// Procura um padrao unico em uma janela local [fn_va, fn_va + win_len) e resolve o CALL/JMP rel32 em +call_off.
static unsigned win_scan_rel32(const unsigned char *text, size_t text_len, unsigned text_va,
                                unsigned fn_va, size_t win_len, const char *pat, int call_off) {
    if (!text || !fn_va || fn_va < text_va) return 0;
    size_t off = (size_t)(fn_va - text_va);
    if (off >= text_len) return 0;
    size_t avail = text_len - off;
    if (win_len > avail) win_len = avail;
    unsigned call_va = 0;
    if (aob_scan_unique(text + off, win_len, fn_va, pat, call_off, &call_va) != 1) return 0;
    return aob_read_rel32_target(text + off, win_len, fn_va, call_va);
}

// Resolve as 29 ancoras de codigo e 47 globais na secao .text do executavel.
// Devolve a quantidade de ancoras de codigo encontradas.
int aob_resolve_anchors(const unsigned char *text, size_t text_len, unsigned text_va, AOB_ANCHORS *out) {
    if (!out) return 0;
    memset(out, 0, sizeof *out);
    if (!text || text_len < 32) return 0;

    unsigned v = 0;
    // 1. SetScreen + globais de widescreen + SetClip
    if (aob_scan_unique(text, text_len, text_va,
            "8b 4c 24 04 8b 44 24 0c 53 55 56 57 8b f9 66 a3 ?? ?? ?? ?? 81 e7 ff ff",
            0, &v) == 1) {
        out->set_screen = v;
        out->matched++;
        out->g_scr_ed0  = win_scan_u32(text, text_len, text_va, v, 0x268, "8b f9 66 a3 ?? ?? ?? ?? 81 e7 ff ff", 4, &out->globals_ok);
        out->g_scr_ec4  = win_scan_u32(text, text_len, text_va, v, 0x268, "54 24 20 66 89 0d ?? ?? ?? ?? 66 89 35", 6, &out->globals_ok);
        out->g_scr_ef0  = win_scan_u32(text, text_len, text_va, v, 0x268, "d9 54 24 14 d9 1d ?? ?? ?? ?? db 44 24 1c", 6, &out->globals_ok);
        out->g_scr_ef4  = win_scan_u32(text, text_len, text_va, v, 0x268, "24 1c d8 f1 d9 1d ?? ?? ?? ?? d9 05", 6, &out->globals_ok);
        out->g_scr_ec8  = win_scan_u32(text, text_len, text_va, v, 0x268, "ee d8 f9 66 89 0d ?? ?? ?? ?? 66 89 35", 6, &out->globals_ok);
        out->g_scr_c054 = win_scan_u32(text, text_len, text_va, v, 0x268, "8b c3 d1 e8 d9 1d ?? ?? ?? ?? db 44 24 1c", 6, &out->globals_ok);
        out->g_scr_bf90 = win_scan_u32(text, text_len, text_va, v, 0x268, "d9 1d ?? ?? ?? ?? db 44 24 1c 8b 15", 2, &out->globals_ok);
        out->g_scr_c050 = win_scan_u32(text, text_len, text_va, v, 0x268, "50 89 0d ?? ?? ?? ?? 89 2d ?? ?? ?? ?? c7 05", 3, &out->globals_ok);
        out->g_scr_bf8c = win_scan_u32(text, text_len, text_va, v, 0x268, "50 89 0d ?? ?? ?? ?? 89 2d ?? ?? ?? ?? c7 05", 9, &out->globals_ok);
        out->g_scr_9f64 = win_scan_u32(text, text_len, text_va, v, 0x268, "89 15 ?? ?? ?? ?? 89 35 ?? ?? ?? ?? e8 ?? ?? ?? ?? 83 c4 10 5f 5e", 2, &out->globals_ok);
        out->set_clip   = win_scan_rel32(text, text_len, text_va, v, 0x268, "89 15 ?? ?? ?? ?? 89 35 ?? ?? ?? ?? e8 ?? ?? ?? ?? 83 c4 10 5f 5e", 12);
        out->g_walk_clip = win_scan_u32(text, text_len, text_va, out->set_clip, 0x80, "2b c2 d1 f8 d9 1d ?? ?? ?? ?? 48 89 44 24 10", 6, &out->globals_ok);
    }

    // 2. SetGeomScreen + K + g_z_sent
    if (aob_scan_unique(text, text_len, text_va,
            "db 44 24 04 8b 4c 24 04 8b c1 89 0d ?? ?? ?? ?? d9 15 ?? ?? ?? ?? d9 05",
            0, &v) == 1) {
        out->set_geom_screen = v;
        out->g_geom_k = aob_read_u32(text, text_len, text_va, v + 18u);
        if (out->g_geom_k) out->globals_ok++;
        out->g_z_sent = win_scan_u32(text, text_len, text_va, v, 0x50, "dd d8 db 44 24 04 d9 1d ?? ?? ?? ?? 75 07", 8, &out->globals_ok);
        out->matched++;
    }

    // 3. SetCut + 16 globais de corte/neblina 64k
    if (aob_scan_unique(text, text_len, text_va,
            "8b 4c 24 04 a1 ?? ?? ?? ?? 56 8b 74 24 0c 3b c8 75 0c 3b 35 ?? ?? ?? ??",
            0, &v) == 1) {
        out->set_cut = v;
        out->matched++;
        out->g_setcut_a = aob_read_u32(text, text_len, text_va, v + 5u);  if (out->g_setcut_a) out->globals_ok++;
        out->g_setcut_b = aob_read_u32(text, text_len, text_va, v + 20u); if (out->g_setcut_b) out->globals_ok++;
        out->g_cut_det  = win_scan_u32(text, text_len, text_va, v, 0x110, "74 31 a1 ?? ?? ?? ?? 83 e8", 3, &out->globals_ok);
        out->g_cut_f54  = win_scan_u32(text, text_len, text_va, v, 0x110, "89 74 24 0c a3 ?? ?? ?? ?? a3 ?? ?? ?? ?? c7 05 ?? ?? ?? ?? 00 00 00 00 d9 e0 d9 15", 5, &out->globals_ok);
        out->g_cut_f60  = win_scan_u32(text, text_len, text_va, v, 0x110, "89 74 24 0c a3 ?? ?? ?? ?? a3 ?? ?? ?? ?? c7 05 ?? ?? ?? ?? 00 00 00 00 d9 e0 d9 15", 10, &out->globals_ok);
        out->g_cut_f48  = win_scan_u32(text, text_len, text_va, v, 0x110, "89 74 24 0c a3 ?? ?? ?? ?? a3 ?? ?? ?? ?? c7 05 ?? ?? ?? ?? 00 00 00 00 d9 e0 d9 15", 16, &out->globals_ok);
        out->g_cut_f44  = win_scan_u32(text, text_len, text_va, v, 0x110, "d9 e0 d9 15 ?? ?? ?? ?? db 44 24 0c c7 05 ?? ?? ?? ?? 00 00 00 00 89 35", 4, &out->globals_ok);
        out->g_cut_f58  = win_scan_u32(text, text_len, text_va, v, 0x110, "d9 e0 d9 15 ?? ?? ?? ?? db 44 24 0c c7 05 ?? ?? ?? ?? 00 00 00 00 89 35", 14, &out->globals_ok);
        out->g_cut_f5c  = win_scan_u32(text, text_len, text_va, v, 0x110, "db 44 24 0c c7 05 ?? ?? ?? ?? 00 00 00 00 89 35 ?? ?? ?? ?? c7 05 ?? ?? ?? ?? 00 00 00 00 c7 05 ?? ?? ?? ?? 00 00 00 00", 16, &out->globals_ok);
        out->g_cut_f14  = win_scan_u32(text, text_len, text_va, v, 0x110, "db 44 24 0c c7 05 ?? ?? ?? ?? 00 00 00 00 89 35 ?? ?? ?? ?? c7 05 ?? ?? ?? ?? 00 00 00 00 c7 05 ?? ?? ?? ?? 00 00 00 00", 22, &out->globals_ok);
        out->g_cut_f2c  = win_scan_u32(text, text_len, text_va, v, 0x110, "db 44 24 0c c7 05 ?? ?? ?? ?? 00 00 00 00 89 35 ?? ?? ?? ?? c7 05 ?? ?? ?? ?? 00 00 00 00 c7 05 ?? ?? ?? ?? 00 00 00 00", 32, &out->globals_ok);
        out->g_cut_f4c  = win_scan_u32(text, text_len, text_va, v, 0x110, "d9 e0 d9 1d ?? ?? ?? ?? a1 ?? ?? ?? ?? 89 35 ?? ?? ?? ?? d9 1d ?? ?? ?? ?? a3 ?? ?? ?? ?? c7 05 ?? ?? ?? ?? 00 00 48 c3", 4, &out->globals_ok);
        out->g_cut_f28  = win_scan_u32(text, text_len, text_va, v, 0x110, "d9 e0 d9 1d ?? ?? ?? ?? a1 ?? ?? ?? ?? 89 35 ?? ?? ?? ?? d9 1d ?? ?? ?? ?? a3 ?? ?? ?? ?? c7 05 ?? ?? ?? ?? 00 00 48 c3", 15, &out->globals_ok);
        out->g_cut_f50  = win_scan_u32(text, text_len, text_va, v, 0x110, "d9 e0 d9 1d ?? ?? ?? ?? a1 ?? ?? ?? ?? 89 35 ?? ?? ?? ?? d9 1d ?? ?? ?? ?? a3 ?? ?? ?? ?? c7 05 ?? ?? ?? ?? 00 00 48 c3", 21, &out->globals_ok);
        out->g_cut_f10  = win_scan_u32(text, text_len, text_va, v, 0x110, "d9 e0 d9 1d ?? ?? ?? ?? a1 ?? ?? ?? ?? 89 35 ?? ?? ?? ?? d9 1d ?? ?? ?? ?? a3 ?? ?? ?? ?? c7 05 ?? ?? ?? ?? 00 00 48 c3", 26, &out->globals_ok);
        out->g_cut_f40  = win_scan_u32(text, text_len, text_va, v, 0x110, "d9 e0 d9 1d ?? ?? ?? ?? a1 ?? ?? ?? ?? 89 35 ?? ?? ?? ?? d9 1d ?? ?? ?? ?? a3 ?? ?? ?? ?? c7 05 ?? ?? ?? ?? 00 00 48 c3", 32, &out->globals_ok);
    }

    // 4-5. ObjRange & ObjLOD
    if (aob_scan_unique(text, text_len, text_va,
            "8b 0e 3b c8 76 10 f6 44 24 18 40 0f 84 ?? ?? ?? ?? c6 44 24",
            0, &v) == 1) {
        out->obj_range = v;
        out->matched++;
    }
    if (aob_scan_unique(text, text_len, text_va,
            "33 c0 8a a3 21 01 00 00 85 c0 0f 84 ?? ?? ?? ?? 8b 3e 3b f8",
            0, &v) == 1) {
        out->obj_lod = v;
        out->matched++;
    }

    // 6. PadPollCall + g_pad_buf1 + globais de PadMain
    if (aob_scan_unique(text, text_len, text_va,
            "02 00 00 56 57 e8 ?? ?? ?? ?? e8 ?? ?? ?? ?? a1 ?? ?? ?? ??",
            5, &v) == 1) {
        out->pad_poll_call = v;
        out->pad_poll_fn = aob_read_rel32_target(text, text_len, text_va, v);
        out->matched++;
        out->g_pad_buf1 = win_scan_u32(text, text_len, text_va, out->pad_poll_fn, 0x40, "56 8b 35 ?? ?? ?? ?? 85 f6", 3, &out->globals_ok);
        out->g_pad_ctx  = win_scan_u32(text, text_len, text_va, v, 0x250, "e8 ?? ?? ?? ?? e8 ?? ?? ?? ?? a1 ?? ?? ?? ?? 38 98", 11, &out->globals_ok);
        out->g_pad_d7a  = win_scan_u32(text, text_len, text_va, v, 0x250, "66 39 1d ?? ?? ?? ?? 0f 85", 3, &out->globals_ok);
        out->g_pad_788  = win_scan_u32(text, text_len, text_va, v, 0x250, "38 1d ?? ?? ?? ?? 0f 85", 2, &out->globals_ok);
        out->g_rmb_reg  = win_scan_u32(text, text_len, text_va, v, 0x250, "88 1d ?? ?? ?? ?? 53 e8", 2, &out->globals_ok);
    }

    // 7. AnalogDecCall
    if (aob_scan_unique(text, text_len, text_va,
            "46 04 66 89 06 e8 ?? ?? ?? ?? 83 c4 10 e9 ?? ?? ?? ??",
            5, &v) == 1) {
        out->analog_dec_call = v;
        out->analog_dec_fn = aob_read_rel32_target(text, text_len, text_va, v);
        out->matched++;
    }

    // 8. CamOrbitCall
    if (aob_scan_unique(text, text_len, text_va,
            "f7 c1 08 0c 01 00 75 0a 56 57 e8 ?? ?? ?? ?? 83 c4 08 81 66",
            10, &v) == 1) {
        out->cam_orbit_call = v;
        out->cam_orbit_fn = aob_read_rel32_target(text, text_len, text_va, v);
        out->matched++;
    }

    // 9. CamUpdateCall + g_paused (0x4d28e9)
    if (aob_scan_unique(text, text_len, text_va,
            "00 3b c7 74 09 50 e8 ?? ?? ?? ?? 83 c4 04 33 c0",
            6, &v) == 1) {
        out->cam_update_call = v;
        out->cam_update_fn = aob_read_rel32_target(text, text_len, text_va, v);
        out->matched++;
        out->g_paused = win_scan_u32(text, text_len, text_va, out->cam_update_fn, 0x4f0, "75 32 80 3d ?? ?? ?? ?? 00 75 29", 4, &out->globals_ok);
    }

    // 10. HUD 3D (validacao cruzada opcional com g_scr_ec4 se presente)
    if (aob_scan_unique(text, text_len, text_va,
            "58 fe ff ff 8b 0d ?? ?? ?? ?? 33 d2 81 e1 ff ff 00 00",
            6, &v) == 1) {
        unsigned ref = aob_read_u32(text, text_len, text_va, v);
        if (!out->g_scr_ec4 || ref == out->g_scr_ec4) {
            out->hud_3d = v;
            out->matched++;
        }
    }

    // 11-13. Frustum 1-3
    if (aob_scan_unique(text, text_len, text_va,
            "00 e9 ?? ?? 00 00 66 8b 36 66 85 f6 0f bf f6 8d 0c f6 7e 14",
            6, &v) == 1) {
        out->frustum1 = v;
        out->matched++;
    }
    if (aob_scan_unique(text, text_len, text_va,
            "18 8b 0f 8b 45 14 66 8b 36 03 d1 83 c4 1c 03 c2 0f bf d6",
            6, &v) == 1) {
        out->frustum2 = v;
        out->matched++;
    }
    if (aob_scan_unique(text, text_len, text_va,
            "57 e8 ?? ?? ?? ?? 8b 0f 83 c4 30 85 c9 7e 24 8b 45 18",
            6, &v) == 1) {
        out->frustum3 = v;
        out->matched++;
    }

    // 14-15. Buffers de primitivas e vertices GL
    if (aob_scan_unique(text, text_len, text_va,
            "fb ff 83 c4 04 68 40 42 0f 00 e8 ?? ?? ?? ?? 8d 88 40 42 0f 00 83 c4 04",
            6, &v) == 1) {
        out->prim_buf = v;
        out->matched++;
    }
    if (aob_scan_unique(text, text_len, text_va,
            "e8 ?? ?? ?? ?? 68 00 17 11 00 a3 ?? ?? ?? ?? e8 ?? ?? ?? ??",
            6, &v) == 1) {
        out->gl_vert_buf = v;
        out->matched++;
    }

    // 16. RumbleFn + todas as chamadas CALL + tabela de padroes (0x4d28e0)
    if (aob_scan_unique(text, text_len, text_va,
            "55 56 8b 74 24 0c 57 81 e6 ff ff 00 00 8b ee c1 e5 04 55 e8",
            0, &v) == 1) {
        out->rumble_fn = v;
        out->matched++;
        out->g_rmb_pat = win_scan_u32(text, text_len, text_va, v, 0x160, "8a 90 ?? ?? ?? ?? 88 56", 2, &out->globals_ok);
        int found = aob_find_calls_to(text, text_len, text_va, v, out->rumble_calls, AOB_MAX_RUMBLE_CALLS);
        out->rumble_ncalls = found < AOB_MAX_RUMBLE_CALLS ? found : AOB_MAX_RUMBLE_CALLS;
    }

    // 17. PacerCall + PacerFn + globais de pacer (tick, QPC, skip)
    if (aob_scan_unique(text, text_len, text_va,
            "e8 ?? ?? ?? ?? 85 c0 75 01 c3 ff 05 ?? ?? ?? ?? e8 ?? ?? ?? ?? b8 01 00 00 00 c3",
            16, &v) == 1) {
        out->pacer_call = v;
        out->matched++;
        out->g_tick_cnt = aob_read_u32(text, text_len, text_va, v - 4u);
        if (out->g_tick_cnt) out->globals_ok++;
        out->pacer_fn = aob_read_rel32_target(text, text_len, text_va, v);
        if (out->pacer_fn) {
            out->g_qpc_tick   = win_scan_u32(text, text_len, text_va, out->pacer_fn, 0x40, "ff d7 8b 0d ?? ?? ?? ?? a1 ?? ?? ?? ??", 4, &out->globals_ok);
            out->g_qpc_last   = win_scan_u32(text, text_len, text_va, out->pacer_fn, 0x40, "ff d7 8b 0d ?? ?? ?? ?? a1 ?? ?? ?? ??", 9, &out->globals_ok);
            out->g_frame_skip = win_scan_u32(text, text_len, text_va, out->pacer_fn, 0xc0, "5e 5d c7 05 ?? ?? ?? ?? 01 00 00 00", 4, &out->globals_ok);
        }
    }

    // 18. WalkFn + RoomFn + chamadas externas da arvore de salas
    if (aob_scan_unique(text, text_len, text_va,
            "56 57 8b 7c 24 0c 8b 47 10 85 c0 0f 84 a0 01 00 00 8b 77 10 8d 46 0a 8d 4e 04 50 51 e8",
            0, &v) == 1) {
        out->walk_fn = v;
        out->matched++;
        out->room_fn = win_scan_rel32(text, text_len, text_va, v, 0x40, "85 c0 75 07 e8 ?? ?? ?? ?? eb 05", 4);
        unsigned tmp[32];
        int total = aob_find_calls_to(text, text_len, text_va, v, tmp, 32);
        int lim = total < 32 ? total : 32;
        for (int i = 0; i < lim && out->walk_ncalls < AOB_MAX_WALK_CALLS; i++) {
            if (tmp[i] < v || tmp[i] >= v + 0x1c0u) out->walk_calls[out->walk_ncalls++] = tmp[i];
        }
        if (out->room_fn) {
            int rtot = aob_find_calls_to(text, text_len, text_va, out->room_fn, out->room_calls, AOB_MAX_ROOM_CALLS);
            out->room_ncalls = rtot < AOB_MAX_ROOM_CALLS ? rtot : AOB_MAX_ROOM_CALLS;
        }
    }

    // 19. CamMat (posicao e matriz de rotacao da camera do tick)
    if (aob_scan_unique(text, text_len, text_va,
            "b9 08 00 00 00 8b f8 50 f3 a5 8b 0d ?? ?? ?? ?? 8b 58 14 8b 78 18 03 d9 8b 70 1c 89 58 14 8b 15 ?? ?? ?? ?? 68 ?? ?? ?? ??",
            0, &v) == 1) {
        out->cam_mat = v;
        out->matched++;
        out->g_cam_pos = aob_read_u32(text, text_len, text_va, v + 12u); if (out->g_cam_pos) out->globals_ok++;
        out->g_cam_rot = aob_read_u32(text, text_len, text_va, v + 37u); if (out->g_cam_rot) out->globals_ok++;
    }

    // 20. PoolReset (ponteiros do pool de vertices do quadro)
    if (aob_scan_unique(text, text_len, text_va,
            "8b 0d ?? ?? ?? ?? a3 ?? ?? ?? ?? a1 ?? ?? ?? ?? 89 0d ?? ?? ?? ?? 8b 0d ?? ?? ?? ?? a3 ?? ?? ?? ?? 33 c0 83 c1 02 a3 ?? ?? ?? ??",
            0, &v) == 1) {
        out->pool_reset = v;
        out->matched++;
        out->g_pool      = aob_read_u32(text, text_len, text_va, v + 2u);  if (out->g_pool) out->globals_ok++;
        out->g_pool_obj  = aob_read_u32(text, text_len, text_va, v + 18u); if (out->g_pool_obj) out->globals_ok++;
        out->g_pool_used = aob_read_u32(text, text_len, text_va, v + 39u); if (out->g_pool_used) out->globals_ok++;
    }

    // 21-24. Chamadores das pecas de malha (MeshA / MeshB com validacao cruzada de destino)
    if (aob_scan_unique(text, text_len, text_va,
            "8b 47 0c 33 d2 51 66 8b 56 10 52 50 e8 ?? ?? ?? ?? 83 c4 0c 8b d8",
            12, &v) == 1) {
        out->mesh_a_edi_call = v;
        out->matched++;
    }
    if (aob_scan_unique(text, text_len, text_va,
            "33 c0 66 8b 47 10 52 50 51 e8 ?? ?? ?? ?? 83 c4 10 c7 05 ?? ?? ?? ?? 00 00 00 00",
            9, &v) == 1) {
        out->mesh_a_esi_call = v;
        out->matched++;
    }
    if (out->mesh_a_edi_call && out->mesh_a_esi_call) {
        unsigned ta = aob_read_rel32_target(text, text_len, text_va, out->mesh_a_edi_call);
        unsigned tb = aob_read_rel32_target(text, text_len, text_va, out->mesh_a_esi_call);
        if (ta && ta == tb) out->mesh_a_fn = ta;
    }
    if (aob_scan_unique(text, text_len, text_va,
            "8d 4e 34 b3 01 51 e8 ?? ?? ?? ?? 8b 56 0c 52 e8 ?? ?? ?? ?? 83 c4 08 8b 36",
            15, &v) == 1) {
        out->mesh_b_list_call = v;
        out->matched++;
    }
    if (aob_scan_unique(text, text_len, text_va,
            "66 a3 ?? ?? ?? ?? 52 e8 ?? ?? ?? ?? 8b 46 0c 50 e8 ?? ?? ?? ?? 83 c4 08 c7 05 ?? ?? ?? ?? 00 00 00 00",
            16, &v) == 1) {
        out->mesh_b_single_call = v;
        out->matched++;
    }
    if (out->mesh_b_list_call && out->mesh_b_single_call) {
        unsigned ta = aob_read_rel32_target(text, text_len, text_va, out->mesh_b_list_call);
        unsigned tb = aob_read_rel32_target(text, text_len, text_va, out->mesh_b_single_call);
        if (ta && ta == tb) out->mesh_b_fn = ta;
    }

    // 25. GameState (0x4d0800)
    if (aob_scan_unique(text, text_len, text_va,
            "c7 05 ?? ?? ?? ?? 01 00 00 00 66 8b 02 50 e8 ?? ?? ?? ?? a1 ?? ?? ?? ?? 83 c4 08 3b c6 75 07 33 c0 5e 83 c4 08 c3",
            20, &v) == 1) {
        out->game_state_site = v;
        out->matched++;
        out->g_game_state = aob_read_u32(text, text_len, text_va, v);
        if (out->g_game_state) out->globals_ok++;
    }

    // 26. SplitScreen (0x4d2bd4)
    if (aob_scan_unique(text, text_len, text_va,
            "0f bf 05 ?? ?? ?? ?? 8a 88 ?? ?? ?? ?? 84 c9 74 05 e8 ?? ?? ?? ?? a0 ?? ?? ?? ?? 3c 01 75 27",
            23, &v) == 1) {
        out->split_scr_site = v;
        out->matched++;
        out->g_players = aob_read_u32(text, text_len, text_va, v);
        if (out->g_players) out->globals_ok++;
    }

    // 27. CullQuadFn (0x41ee40) + chamadas opacas de objetos ([esi+0x66]=4)
    if (aob_scan_unique(text, text_len, text_va,
            "55 8b ec 83 ec 10 8b 4d 08 53 56 57 8b 19 d9 03 d8 1d ?? ?? ?? ?? df e0 f6 c4 01 0f 84 71 01 00 00",
            0, &v) == 1) {
        out->cull_quad_fn = v;
        out->matched++;
        unsigned tmp[32];
        int total = aob_find_calls_to(text, text_len, text_va, v, tmp, 32);
        int lim = total < 32 ? total : 32;
        for (int i = 0; i < lim && out->cull_quad_ncalls < AOB_MAX_CULL_CALLS; i++) {
            size_t coff = (size_t)(tmp[i] - text_va);
            size_t start = coff > 90u ? coff - 90u : 0u;
            for (size_t p = start; p + 4u <= coff; p++) {
                if (text[p] == 0xC6u && text[p + 1] == 0x46u && text[p + 2] == 0x66u && text[p + 3] == 0x04u) {
                    out->cull_quad_calls[out->cull_quad_ncalls++] = tmp[i];
                    break;
                }
            }
        }
    }

    // 28. CullTriFn (0x41efe0) + chamadas opacas de objetos ([esi+0x4e]=4)
    if (aob_scan_unique(text, text_len, text_va,
            "55 8b ec 83 ec 10 56 8b 75 08 57 8b 3e d9 07 d8 1d ?? ?? ?? ?? df e0 f6 c4 01 0f 84 e4 00 00 00",
            0, &v) == 1) {
        out->cull_tri_fn = v;
        out->matched++;
        unsigned tmp[32];
        int total = aob_find_calls_to(text, text_len, text_va, v, tmp, 32);
        int lim = total < 32 ? total : 32;
        for (int i = 0; i < lim && out->cull_tri_ncalls < AOB_MAX_CULL_CALLS; i++) {
            size_t coff = (size_t)(tmp[i] - text_va);
            size_t start = coff > 90u ? coff - 90u : 0u;
            for (size_t p = start; p + 4u <= coff; p++) {
                if (text[p] == 0xC6u && text[p + 1] == 0x46u && text[p + 2] == 0x4Eu && text[p + 3] == 0x04u) {
                    out->cull_tri_calls[out->cull_tri_ncalls++] = tmp[i];
                    break;
                }
            }
        }
    }

    // 29. BlobShadowCall (0x401427 -> 0x464410: renderizador das sombras circulares PS1 sob personagens)
    if (aob_scan_unique(text, text_len, text_va,
            "68 ?? ?? ?? ?? e8 ?? ?? ?? ?? 83 c4 04 ff 15 ?? ?? ?? ?? 0f bf 05 ?? ?? ?? ??",
            5, &v) == 1) {
        out->blob_shadow_call = v;
        out->blob_shadow_fn = aob_read_rel32_target(text, text_len, text_va, v);
        if (out->blob_shadow_fn) out->matched++;
    }

    return out->matched;
}

// Traduz um endereco virtual da edicao BR (br_va) para o endereco resolvido via AoB (0 se ausente).
unsigned aob_map_va(const AOB_ANCHORS *a, unsigned br_va) {
    if (!a) return 0;
    switch (br_va) {
    // Codigo principal + pontos de retorno
    case 0x405ef0u: return a->set_screen;
    case 0x409760u: return a->set_clip;
    case 0x404ddau: return a->hud_3d;
    case 0x4061f0u: return a->set_geom_screen;
    case 0x409840u: return a->set_cut;
    case 0x459f9eu: return a->prim_buf;
    case 0x459fa9u: return a->prim_buf ? a->prim_buf + 11u : 0u;
    case 0x424f90u: return a->gl_vert_buf;
    case 0x45f36bu: return a->obj_range;
    case 0x45f371u: return a->obj_range ? a->obj_range + 6u : 0u;
    case 0x45f381u: return a->obj_range ? a->obj_range + 0x16u : 0u;
    case 0x45f6dbu: return a->frustum1;
    case 0x45f6e1u: return a->frustum1 ? a->frustum1 + 6u : 0u;
    case 0x45f8eau: return a->frustum2;
    case 0x45f8efu: return a->frustum2 ? a->frustum2 + 5u : 0u;
    case 0x45fa7fu: return a->frustum3;
    case 0x45fa84u: return a->frustum3 ? a->frustum3 + 5u : 0u;
    case 0x45f3f2u: return a->obj_lod;
    case 0x45f3fau: return a->obj_lod ? a->obj_lod + 8u : 0u;
    case 0x46156eu: return a->pad_poll_call;
    case 0x40e750u: return a->pad_poll_fn;
    case 0x46137fu: return a->analog_dec_call;
    case 0x460f10u: return a->analog_dec_fn;
    case 0x460da0u: return a->rumble_fn;
    case 0x439b4bu: return a->cam_orbit_call;
    case 0x437770u: return a->cam_orbit_fn;
    case 0x45eed6u: return a->cam_update_call;
    case 0x439670u: return a->cam_update_fn;
    case 0x4013a1u: return a->pacer_call;
    case 0x415700u: return a->pacer_fn;
    case 0x4052b0u: return a->walk_fn;
    case 0x405470u: return a->room_fn;
    case 0x406d90u: return a->mesh_a_fn;
    case 0x406df0u: return a->mesh_b_fn;
    case 0x464721u: return a->mesh_a_edi_call;
    case 0x464726u: return a->mesh_a_edi_call ? a->mesh_a_edi_call + 5u : 0u;
    case 0x469b16u: return a->mesh_a_esi_call;
    case 0x469b1bu: return a->mesh_a_esi_call ? a->mesh_a_esi_call + 5u : 0u;
    case 0x463f62u: return a->mesh_b_list_call;
    case 0x463f67u: return a->mesh_b_list_call ? a->mesh_b_list_call + 5u : 0u;
    case 0x469ad5u: return a->mesh_b_single_call;
    case 0x469adau: return a->mesh_b_single_call ? a->mesh_b_single_call + 5u : 0u;
    case 0x41ee40u: return a->cull_quad_fn;
    case 0x41efe0u: return a->cull_tri_fn;
    case 0x401427u: return a->blob_shadow_call;
    case 0x464410u: return a->blob_shadow_fn;

    // Globais de Widescreen
    case 0x639ed0u: return a->g_scr_ed0;
    case 0x639ec4u: return a->g_scr_ec4;
    case 0x639ef0u: return a->g_scr_ef0;
    case 0x639ef4u: return a->g_scr_ef4;
    case 0x639ec8u: return a->g_scr_ec8;
    case 0x63c054u: return a->g_scr_c054;
    case 0x63bf90u: return a->g_scr_bf90;
    case 0x63c050u: return a->g_scr_c050;
    case 0x63bf8cu: return a->g_scr_bf8c;
    case 0x639f64u: return a->g_scr_9f64;

    // FOV / Z-sentinel
    case 0x639eb4u: return a->g_geom_k;
    case 0x639ebcu: return a->g_z_sent;

    // Draw 64k (SetCut)
    case 0x4d0874u: return a->g_setcut_a;
    case 0x4d0878u: return a->g_setcut_b;
    case 0x639f98u: return a->g_cut_det;
    case 0x639f54u: return a->g_cut_f54;
    case 0x639f60u: return a->g_cut_f60;
    case 0x639f48u: return a->g_cut_f48;
    case 0x639f44u: return a->g_cut_f44;
    case 0x639f58u: return a->g_cut_f58;
    case 0x639f5cu: return a->g_cut_f5c;
    case 0x639f14u: return a->g_cut_f14;
    case 0x639f2cu: return a->g_cut_f2c;
    case 0x639f4cu: return a->g_cut_f4c;
    case 0x639f28u: return a->g_cut_f28;
    case 0x639f50u: return a->g_cut_f50;
    case 0x639f10u: return a->g_cut_f10;
    case 0x639f40u: return a->g_cut_f40;

    // Controle / Rumble / Camera
    case 0x4d0d9cu: return a->g_pad_buf1;
    case 0x639f70u: return a->g_pad_ctx;
    case 0x4d5d7au: return a->g_pad_d7a;
    case 0x4d0788u: return a->g_pad_788;
    case 0x4d2bc3u: return a->g_rmb_reg;
    case 0x4d28e0u: return a->g_rmb_pat;
    case 0x4d28e9u: return a->g_paused;

    // Worldspace / Pacer / Pool / Estado
    case 0x639f18u: return a->g_walk_clip;
    case 0x4d0708u: return a->g_tick_cnt;
    case 0x639af0u: return a->g_qpc_tick;
    case 0x639b10u: return a->g_qpc_last;
    case 0x4d07f8u: return a->g_frame_skip;
    case 0x639ea0u: return a->g_cam_pos;
    case 0x639e60u: return a->g_cam_rot;
    case 0x4d0844u: return a->g_pool;
    case 0x4d0848u: return a->g_pool_obj;
    case 0x4d084cu: return a->g_pool_used;
    case 0x4d0800u: return a->g_game_state;
    case 0x4d2bd4u: return a->g_players;

    default: return 0u;
    }
}

// Verifica se todas as ancoras e globais de widescreen estao disponiveis.
int aob_has_widescreen(const AOB_ANCHORS *a) {
    return a && a->set_screen && a->set_clip
        && a->g_scr_ed0 && a->g_scr_ec4 && a->g_scr_ef0 && a->g_scr_ef4 && a->g_scr_ec8
        && a->g_scr_c054 && a->g_scr_bf90 && a->g_scr_c050 && a->g_scr_bf8c && a->g_scr_9f64;
}

// Verifica se SetCut e os 16 globais de corte/neblina 64k estao disponiveis.
int aob_has_draw64k(const AOB_ANCHORS *a) {
    return a && a->set_cut && a->g_setcut_a && a->g_setcut_b && a->g_cut_det
        && a->g_cut_f54 && a->g_cut_f60 && a->g_cut_f48 && a->g_cut_f44
        && a->g_cut_f58 && a->g_cut_f5c && a->g_cut_f14 && a->g_cut_f2c
        && a->g_cut_f4c && a->g_cut_f28 && a->g_cut_f50 && a->g_cut_f10 && a->g_cut_f40;
}

// Verifica se o suporte a analogico 360 graus nativo foi resolvido.
int aob_has_analog(const AOB_ANCHORS *a) {
    return a && a->pad_poll_call && a->pad_poll_fn && a->analog_dec_call && a->analog_dec_fn && a->g_pad_buf1;
}

// Verifica se a funcao de rumble, chamadas e globais foram resolvidos.
int aob_has_rumble(const AOB_ANCHORS *a) {
    return a && a->rumble_fn && a->rumble_ncalls > 0
        && a->g_pad_ctx && a->g_pad_d7a && a->g_pad_788 && a->g_paused
        && a->g_rmb_reg && a->g_rmb_pat;
}

// Verifica se os ganchos da camera analogica no stick direito foram resolvidos.
int aob_has_camera(const AOB_ANCHORS *a) {
    return a && a->cam_orbit_call && a->cam_orbit_fn && a->cam_update_call && a->cam_update_fn
        && a->g_pad_ctx && a->g_paused;
}

// Verifica se os dados necessarios para reconstrucao 3D em espaco de mundo foram resolvidos.
int aob_has_worldspace(const AOB_ANCHORS *a) {
    return a && a->walk_fn && a->walk_ncalls > 0
        && a->g_cam_rot && a->g_cam_pos && a->g_geom_k
        && a->g_scr_ef0 && a->g_walk_clip && a->g_z_sent;
}

// Verifica se o limitador de quadros (pacer) e globais de estado foram resolvidos.
int aob_has_pacer(const AOB_ANCHORS *a) {
    return a && a->pacer_call && a->pacer_fn
        && a->g_tick_cnt && a->g_qpc_tick && a->g_qpc_last
        && a->g_frame_skip && a->g_players && a->g_game_state;
}

// Verifica se a marcacao de vertices/malhas para interpolacao entre ticks esta disponivel.
int aob_has_tags(const AOB_ANCHORS *a) {
    return aob_has_worldspace(a) && a->room_fn && a->room_ncalls > 0
        && a->mesh_a_fn && a->mesh_b_fn
        && a->mesh_a_edi_call && a->mesh_a_esi_call
        && a->mesh_b_list_call && a->mesh_b_single_call
        && a->g_pool && a->g_pool_obj && a->g_pool_used;
}

// Verifica se os ganchos de culling dupla face para personagens foram resolvidos.
int aob_has_double_sided(const AOB_ANCHORS *a) {
    return a && a->cull_quad_fn && a->cull_tri_fn
        && a->cull_quad_ncalls > 0 && a->cull_tri_ncalls > 0;
}

// Verifica se a chamada da sombra circular do PS1 foi resolvida.
int aob_has_blob_shadow(const AOB_ANCHORS *a) {
    return a && a->blob_shadow_call != 0 && a->blob_shadow_fn != 0;
}
