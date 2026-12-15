#pragma once
#include <stddef.h>

#define AOB_MAX_RUMBLE_CALLS 8
#define AOB_MAX_WALK_CALLS 8
#define AOB_MAX_ROOM_CALLS 16
#define AOB_MAX_CULL_CALLS 8

typedef struct {
    // 29 ancoras principais na secao .text (+ destinos/chamadas derivados)
    unsigned set_screen;
    unsigned set_clip;
    unsigned set_geom_screen;
    unsigned set_cut;
    unsigned obj_range;
    unsigned obj_lod;
    unsigned pad_poll_call;
    unsigned pad_poll_fn;
    unsigned analog_dec_call;
    unsigned analog_dec_fn;
    unsigned cam_orbit_call;
    unsigned cam_orbit_fn;
    unsigned cam_update_call;
    unsigned cam_update_fn;
    unsigned hud_3d;
    unsigned frustum1;
    unsigned frustum2;
    unsigned frustum3;
    unsigned prim_buf;
    unsigned gl_vert_buf;
    unsigned rumble_fn;
    unsigned rumble_calls[AOB_MAX_RUMBLE_CALLS];
    int rumble_ncalls;
    unsigned pacer_call;
    unsigned pacer_fn;
    unsigned walk_fn;
    unsigned walk_calls[AOB_MAX_WALK_CALLS];
    int walk_ncalls;
    unsigned room_fn;
    unsigned room_calls[AOB_MAX_ROOM_CALLS];
    int room_ncalls;
    unsigned cam_mat;
    unsigned pool_reset;
    unsigned mesh_a_edi_call;
    unsigned mesh_a_esi_call;
    unsigned mesh_a_fn;
    unsigned mesh_b_list_call;
    unsigned mesh_b_single_call;
    unsigned mesh_b_fn;
    unsigned game_state_site;
    unsigned split_scr_site;
    unsigned cull_quad_fn;
    unsigned cull_quad_calls[AOB_MAX_CULL_CALLS];
    int cull_quad_ncalls;
    unsigned cull_tri_fn;
    unsigned cull_tri_calls[AOB_MAX_CULL_CALLS];
    int cull_tri_ncalls;
    unsigned blob_shadow_call;
    unsigned blob_shadow_fn;

    // 47 globais embutidos extraidos dentro das janelas locais das funcoes
    // Widescreen (SetScreen)
    unsigned g_scr_ed0;
    unsigned g_scr_ec4;
    unsigned g_scr_ef0;
    unsigned g_scr_ef4;
    unsigned g_scr_ec8;
    unsigned g_scr_c054;
    unsigned g_scr_bf90;
    unsigned g_scr_c050;
    unsigned g_scr_bf8c;
    unsigned g_scr_9f64;

    // FOV (SetGeomScreen)
    unsigned g_geom_k;
    unsigned g_z_sent;

    // Draw 64k / Walk Clip (SetCut / SetClip)
    unsigned g_walk_clip;
    unsigned g_setcut_a;
    unsigned g_setcut_b;
    unsigned g_cut_det;
    unsigned g_cut_f54;
    unsigned g_cut_f60;
    unsigned g_cut_f48;
    unsigned g_cut_f44;
    unsigned g_cut_f58;
    unsigned g_cut_f5c;
    unsigned g_cut_f14;
    unsigned g_cut_f2c;
    unsigned g_cut_f4c;
    unsigned g_cut_f28;
    unsigned g_cut_f50;
    unsigned g_cut_f10;
    unsigned g_cut_f40;

    // Controle 360 / Rumble / Camera
    unsigned g_pad_buf1;
    unsigned g_pad_ctx;
    unsigned g_pad_d7a;
    unsigned g_pad_788;
    unsigned g_rmb_reg;
    unsigned g_rmb_pat;
    unsigned g_paused;

    // Worldspace / Pacer / Pool / Estado do jogo
    unsigned g_tick_cnt;
    unsigned g_qpc_tick;
    unsigned g_qpc_last;
    unsigned g_frame_skip;
    unsigned g_cam_pos;
    unsigned g_cam_rot;
    unsigned g_pool;
    unsigned g_pool_obj;
    unsigned g_pool_used;
    unsigned g_game_state;
    unsigned g_players;

    int matched;      // quantas das 29 ancoras .text foram encontradas com unicidade
    int globals_ok;   // quantos globais foram extraidos (max 47)
} AOB_ANCHORS;

// Busca padrao AoB ("8b 4c ?? 04", max 64 bytes) em buf[0..len).
// Retorna 1 se encontrou exatamente 1 vez (*out_va = base_va + pos + offset), 0 se nao achou, -1 se ambiguo/invalido.
int aob_scan_unique(const unsigned char *buf, size_t len, unsigned base_va, const char *pattern, int offset, unsigned *out_va);

// Le dword little-endian em va dentro de [base_va, base_va + len - 4]; retorna 0 se fora da faixa.
unsigned aob_read_u32(const unsigned char *buf, size_t len, unsigned base_va, unsigned va);

// Decodifica destino absoluto de E8/E9 rel32 em call_va; retorna 0 se fora da faixa ou opcode diferente.
unsigned aob_read_rel32_target(const unsigned char *buf, size_t len, unsigned base_va, unsigned call_va);

// Localiza todas as instrucoes CALL (E8 rel32) cujo destino seja target_va; retorna total encontrado.
int aob_find_calls_to(const unsigned char *text, size_t text_len, unsigned text_va, unsigned target_va,
                      unsigned *out_calls, int max_calls);

// Resolve todas as 29 ancoras e 47 globais em .text; retorna out->matched.
int aob_resolve_anchors(const unsigned char *text, size_t text_len, unsigned text_va, AOB_ANCHORS *out);

// Traduz um endereco VA da versao brasileira para a ancora ou global equivalente via AoB (0 se nao mapeado).
unsigned aob_map_va(const AOB_ANCHORS *a, unsigned br_va);

// Predicados de prontidao por modulo no modo AoB (1 iff codigo + todos os globais obrigatorios presentes).
int aob_has_widescreen(const AOB_ANCHORS *a);
int aob_has_draw64k(const AOB_ANCHORS *a);
int aob_has_analog(const AOB_ANCHORS *a);
int aob_has_rumble(const AOB_ANCHORS *a);
int aob_has_camera(const AOB_ANCHORS *a);
int aob_has_worldspace(const AOB_ANCHORS *a);
int aob_has_pacer(const AOB_ANCHORS *a);
int aob_has_tags(const AOB_ANCHORS *a);
int aob_has_double_sided(const AOB_ANCHORS *a);
int aob_has_blob_shadow(const AOB_ANCHORS *a);
