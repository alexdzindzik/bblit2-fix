#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../src/aob.h"

static void write_u32(unsigned char *p, unsigned v) {
    p[0] = (unsigned char)(v & 0xffu);
    p[1] = (unsigned char)((v >> 8) & 0xffu);
    p[2] = (unsigned char)((v >> 16) & 0xffu);
    p[3] = (unsigned char)((v >> 24) & 0xffu);
}

static void write_rel32(unsigned char *buf, unsigned base_va, unsigned call_va, unsigned target_va) {
    int rel = (int)((long long)target_va - ((long long)call_va + 5LL));
    write_u32(buf + (call_va - base_va) + 1u, (unsigned)rel);
}

int main(void) {
    // 1. Testes unitarios de busca exata, wildcard, ausente, duplicado e invalido
    const unsigned char sample[32] = {
        0x11, 0x22, 0x33, 0x44, 0x55, 0xaa, 0xbb, 0xcc,
        0x11, 0x22, 0x99, 0x44, 0x00, 0xe8, 0x10, 0x00,
        0x00, 0x00, 0xe9, 0xf0, 0xff, 0xff, 0xff, 0x00
    };
    unsigned va = 0;
    assert(aob_scan_unique(sample, sizeof sample, 0x500000u, "aa bb cc", 0, &va) == 1);
    assert(va == 0x500005u);
    assert(aob_scan_unique(sample, sizeof sample, 0x500000u, "11 22 ?? 44", 0, &va) == -1);   // duplicado
    assert(aob_scan_unique(sample, sizeof sample, 0x500000u, "55 aa ?? cc", 2, &va) == 1);
    assert(va == 0x500006u);
    assert(aob_scan_unique(sample, sizeof sample, 0x500000u, "de ad be ef", 0, &va) == 0 && va == 0);
    assert(aob_scan_unique(sample, sizeof sample, 0x500000u, "zz 11", 0, &va) == -1);
    assert(aob_scan_unique(sample, sizeof sample, 0x500000u, "", 0, &va) == -1);

    // 2. Leitura little-endian u32 e rel32 (+ e -)
    assert(aob_read_u32(sample, sizeof sample, 0x500000u, 0x50000eu) == 0x00000010u);
    assert(aob_read_u32(sample, sizeof sample, 0x500000u, 0x50001du) == 0u);  // fora do fim
    assert(aob_read_rel32_target(sample, sizeof sample, 0x500000u, 0x50000du) == 0x500022u);  // +0x10
    assert(aob_read_rel32_target(sample, sizeof sample, 0x500000u, 0x500012u) == 0x500007u);  // -0x10
    assert(aob_read_rel32_target(sample, sizeof sample, 0x500000u, 0x500000u) == 0u);         // opcode invalido

    // 3. Buffer .text sintetico com todas as 9 ancoras deslocadas em relacao ao executavel BR
    unsigned char text[512];
    memset(text, 0x90, sizeof text);
    const unsigned base = 0x510000u;

    // 1) SetScreen em +0x10
    const unsigned char p_screen[] = {
        0x8b,0x4c,0x24,0x04,0x8b,0x44,0x24,0x0c,0x53,0x55,0x56,0x57,0x8b,0xf9,0x66,0xa3,
        0x11,0x22,0x33,0x44,0x81,0xe7,0xff,0xff
    };
    memcpy(text + 0x10, p_screen, sizeof p_screen);

    // 2) SetGeomScreen em +0x40 (g_geom_k em +18)
    const unsigned char p_geom[] = {
        0xdb,0x44,0x24,0x04,0x8b,0x4c,0x24,0x04,0x8b,0xc1,0x89,0x0d,
        0xb0,0x9e,0x63,0x00,0xd9,0x15,0xb4,0xae,0x73,0x00,0xd9,0x05
    };
    memcpy(text + 0x40, p_geom, sizeof p_geom);

    // 3) SetCut em +0x70 (g_setcut_a em +5, g_setcut_b em +20)
    const unsigned char p_cut[] = {
        0x8b,0x4c,0x24,0x04,0xa1,0x74,0x18,0x5d,0x00,0x56,0x8b,0x74,
        0x24,0x0c,0x3b,0xc8,0x75,0x0c,0x3b,0x35,0x78,0x18,0x5d,0x00
    };
    memcpy(text + 0x70, p_cut, sizeof p_cut);

    // 4) ObjRange em +0xa0
    const unsigned char p_range[] = {
        0x8b,0x0e,0x3b,0xc8,0x76,0x10,0xf6,0x44,0x24,0x18,0x40,0x0f,0x84,
        0xfb,0x00,0x00,0x00,0xc6,0x44,0x24
    };
    memcpy(text + 0xa0, p_range, sizeof p_range);

    // 5) ObjLOD em +0xd0
    const unsigned char p_lod[] = {
        0x33,0xc0,0x8a,0xa3,0x21,0x01,0x00,0x00,0x85,0xc0,0x0f,0x84,
        0x2e,0x01,0x00,0x00,0x8b,0x3e,0x3b,0xf8
    };
    memcpy(text + 0xd0, p_lod, sizeof p_lod);

    // 6) PadPollCall em +0x100 (call em +0x105)
    const unsigned char p_poll[] = {
        0x02,0x00,0x00,0x56,0x57,0xe8,0,0,0,0,0xe8,0x48,0xcb,0xfa,0xff,0xa1,0x10,0x20,0x50,0x00
    };
    memcpy(text + 0x100, p_poll, sizeof p_poll);
    write_rel32(text, base, base + 0x105u, 0x515000u);

    // 7) AnalogDecCall em +0x130 (call em +0x135)
    const unsigned char p_dec[] = {
        0x46,0x04,0x66,0x89,0x06,0xe8,0,0,0,0,0x83,0xc4,0x10,0xe9,0xd7,0x00,0x00,0x00
    };
    memcpy(text + 0x130, p_dec, sizeof p_dec);
    write_rel32(text, base, base + 0x135u, 0x516000u);

    // 8) CamOrbitCall em +0x160 (call em +0x16a)
    const unsigned char p_orbit[] = {
        0xf7,0xc1,0x08,0x0c,0x01,0x00,0x75,0x0a,0x56,0x57,0xe8,0,0,0,0,0x83,0xc4,0x08,0x81,0x66
    };
    memcpy(text + 0x160, p_orbit, sizeof p_orbit);
    write_rel32(text, base, base + 0x16au, 0x517000u);

    // 9) CamUpdateCall em +0x190 (call em +0x196)
    const unsigned char p_camupd[] = {
        0x00,0x3b,0xc7,0x74,0x09,0x50,0xe8,0,0,0,0,0x83,0xc4,0x04,0x33,0xc0
    };
    memcpy(text + 0x190, p_camupd, sizeof p_camupd);
    write_rel32(text, base, base + 0x196u, 0x518000u);

    AOB_ANCHORS a;
    assert(aob_resolve_anchors(text, sizeof text, base, &a) == 9);
    assert(a.matched == 9);
    assert(a.set_screen == base + 0x10u);
    assert(a.set_geom_screen == base + 0x40u && a.g_geom_k == 0x0073aeb4u);
    assert(a.set_cut == base + 0x70u && a.g_setcut_a == 0x005d1874u && a.g_setcut_b == 0x005d1878u);
    assert(a.obj_range == base + 0xa0u);
    assert(a.obj_lod == base + 0xd0u);
    assert(a.pad_poll_call == base + 0x105u && a.pad_poll_fn == 0x515000u);
    assert(a.analog_dec_call == base + 0x135u && a.analog_dec_fn == 0x516000u);
    assert(a.cam_orbit_call == base + 0x16au && a.cam_orbit_fn == 0x517000u);
    assert(a.cam_update_call == base + 0x196u && a.cam_update_fn == 0x518000u);

    // 4. Traducao via aob_map_va (mapeados e nao-mapeados)
    assert(aob_map_va(&a, 0x405ef0u) == base + 0x10u);
    assert(aob_map_va(&a, 0x4061f0u) == base + 0x40u);
    assert(aob_map_va(&a, 0x409840u) == base + 0x70u);
    assert(aob_map_va(&a, 0x45f36bu) == base + 0xa0u);
    assert(aob_map_va(&a, 0x45f371u) == base + 0xa6u);
    assert(aob_map_va(&a, 0x45f381u) == base + 0xb6u);
    assert(aob_map_va(&a, 0x45f3f2u) == base + 0xd0u);
    assert(aob_map_va(&a, 0x45f3fau) == base + 0xd8u);
    assert(aob_map_va(&a, 0x46156eu) == base + 0x105u);
    assert(aob_map_va(&a, 0x40e750u) == 0x515000u);
    assert(aob_map_va(&a, 0x439b4bu) == base + 0x16au);
    assert(aob_map_va(&a, 0x437770u) == 0x517000u);
    assert(aob_map_va(&a, 0x45eed6u) == base + 0x196u);
    assert(aob_map_va(&a, 0x439670u) == 0x518000u);
    assert(aob_map_va(&a, 0x4d0874u) == 0x005d1874u);
    assert(aob_map_va(&a, 0x639eb4u) == 0x0073aeb4u);
    assert(aob_map_va(&a, 0xdeadbeefu) == 0u);

    printf("test_aob: ok\n");
    return 0;
}
