// Scanner AoB (Array of Bytes) hibrido com verificacao de unicidade para variantes de bblit2.exe.
#include <string.h>
#include "aob.h"

#define AOB_MAX_PAT 64

static int hex_val(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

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

unsigned aob_read_u32(const unsigned char *buf, size_t len, unsigned base_va, unsigned va) {
    if (!buf || len < 4 || va < base_va) return 0;
    size_t off = (size_t)(va - base_va);
    if (off > len - 4) return 0;
    return (unsigned)buf[off]
         | ((unsigned)buf[off + 1] << 8)
         | ((unsigned)buf[off + 2] << 16)
         | ((unsigned)buf[off + 3] << 24);
}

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

int aob_resolve_anchors(const unsigned char *text, size_t text_len, unsigned text_va, AOB_ANCHORS *out) {
    if (!out) return 0;
    memset(out, 0, sizeof *out);
    if (!text || text_len < 32) return 0;

    unsigned v = 0;
    if (aob_scan_unique(text, text_len, text_va,
            "8b 4c 24 04 8b 44 24 0c 53 55 56 57 8b f9 66 a3 ?? ?? ?? ?? 81 e7 ff ff",
            0, &v) == 1) {
        out->set_screen = v;
        out->matched++;
    }
    if (aob_scan_unique(text, text_len, text_va,
            "db 44 24 04 8b 4c 24 04 8b c1 89 0d ?? ?? ?? ?? d9 15 ?? ?? ?? ?? d9 05",
            0, &v) == 1) {
        out->set_geom_screen = v;
        out->g_geom_k = aob_read_u32(text, text_len, text_va, v + 18u);
        out->matched++;
    }
    if (aob_scan_unique(text, text_len, text_va,
            "8b 4c 24 04 a1 ?? ?? ?? ?? 56 8b 74 24 0c 3b c8 75 0c 3b 35 ?? ?? ?? ??",
            0, &v) == 1) {
        out->set_cut = v;
        out->g_setcut_a = aob_read_u32(text, text_len, text_va, v + 5u);
        out->g_setcut_b = aob_read_u32(text, text_len, text_va, v + 20u);
        out->matched++;
    }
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
    if (aob_scan_unique(text, text_len, text_va,
            "02 00 00 56 57 e8 ?? ?? ?? ?? e8 ?? ?? ?? ?? a1 ?? ?? ?? ??",
            5, &v) == 1) {
        out->pad_poll_call = v;
        out->pad_poll_fn = aob_read_rel32_target(text, text_len, text_va, v);
        out->matched++;
    }
    if (aob_scan_unique(text, text_len, text_va,
            "46 04 66 89 06 e8 ?? ?? ?? ?? 83 c4 10 e9 ?? ?? ?? ??",
            5, &v) == 1) {
        out->analog_dec_call = v;
        out->analog_dec_fn = aob_read_rel32_target(text, text_len, text_va, v);
        out->matched++;
    }
    if (aob_scan_unique(text, text_len, text_va,
            "f7 c1 08 0c 01 00 75 0a 56 57 e8 ?? ?? ?? ?? 83 c4 08 81 66",
            10, &v) == 1) {
        out->cam_orbit_call = v;
        out->cam_orbit_fn = aob_read_rel32_target(text, text_len, text_va, v);
        out->matched++;
    }
    if (aob_scan_unique(text, text_len, text_va,
            "00 3b c7 74 09 50 e8 ?? ?? ?? ?? 83 c4 04 33 c0",
            6, &v) == 1) {
        out->cam_update_call = v;
        out->cam_update_fn = aob_read_rel32_target(text, text_len, text_va, v);
        out->matched++;
    }

    return out->matched;
}

unsigned aob_map_va(const AOB_ANCHORS *a, unsigned br_va) {
    if (!a) return 0;
    switch (br_va) {
    case 0x405ef0u: return a->set_screen;
    case 0x4061f0u: return a->set_geom_screen;
    case 0x409840u: return a->set_cut;
    case 0x45f36bu: return a->obj_range;
    case 0x45f371u: return a->obj_range ? a->obj_range + 6u : 0u;
    case 0x45f381u: return a->obj_range ? a->obj_range + 0x16u : 0u;
    case 0x45f3f2u: return a->obj_lod;
    case 0x45f3fau: return a->obj_lod ? a->obj_lod + 8u : 0u;
    case 0x46156eu: return a->pad_poll_call;
    case 0x40e750u: return a->pad_poll_fn;
    case 0x46137fu: return a->analog_dec_call;
    case 0x460f10u: return a->analog_dec_fn;
    case 0x439b4bu: return a->cam_orbit_call;
    case 0x437770u: return a->cam_orbit_fn;
    case 0x45eed6u: return a->cam_update_call;
    case 0x439670u: return a->cam_update_fn;
    case 0x4d0874u: return a->g_setcut_a;
    case 0x4d0878u: return a->g_setcut_b;
    case 0x639eb4u: return a->g_geom_k;
    default: return 0u;
    }
}
