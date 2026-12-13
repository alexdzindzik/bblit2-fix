#pragma once
#include <stddef.h>

typedef struct {
    unsigned set_screen;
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
    unsigned g_setcut_a;
    unsigned g_setcut_b;
    unsigned g_geom_k;
    int matched;
} AOB_ANCHORS;

// Busca padrao AoB ("8b 4c ?? 04", max 64 bytes) em buf[0..len).
// Retorna 1 se encontrou exatamente 1 vez (*out_va = base_va + pos + offset), 0 se nao achou, -1 se ambiguo/invalido.
int aob_scan_unique(const unsigned char *buf, size_t len, unsigned base_va, const char *pattern, int offset, unsigned *out_va);

// Le dword little-endian em va dentro de [base_va, base_va + len - 4]; retorna 0 se fora da faixa.
unsigned aob_read_u32(const unsigned char *buf, size_t len, unsigned base_va, unsigned va);

// Decodifica destino absoluto de E8/E9 rel32 em call_va; retorna 0 se fora da faixa ou opcode diferente.
unsigned aob_read_rel32_target(const unsigned char *buf, size_t len, unsigned base_va, unsigned call_va);

// Resolve todas as 9 ancoras conhecidas na secao .text do executavel e retorna quantas bateram com unicidade.
int aob_resolve_anchors(const unsigned char *text, size_t text_len, unsigned text_va, AOB_ANCHORS *out);

// Traduz um endereco VA da versao brasileira para a ancora equivalente resolvida via AoB (0 se nao mapeado).
unsigned aob_map_va(const AOB_ANCHORS *a, unsigned br_va);
