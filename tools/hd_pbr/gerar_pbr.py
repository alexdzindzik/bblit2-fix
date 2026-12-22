#!/usr/bin/env python3
"""Gerador offline de mapas PBR (_n.bmp e _r.bmp) a partir das texturas em hd\\cena.

Puro Python + NumPy (sem arquivos do jogo no repositório).
Formato de saída: BMP 32 bits BGRA bottom-up, idêntico ao bmp32_build/bmp32_parse do mod:
  <hash>_n.bmp  -> Normal map em espaço tangente OpenGL (R=-dx, G=-dy, B=+z, A=255)
  <hash>_r.bmp  -> Material map (R=roughness, G=metallic, B=AO, A=255)
"""
from __future__ import annotations

import argparse
import json
import pathlib
import re
import struct
import sys

import numpy as np

BASE_RE = re.compile(r"^([0-9a-fA-F]{16})\.bmp$")

DEFAULT_PRESETS = {
    "stone": {
        "normal_strength": 1.20,
        "roughness_min": 0.80,
        "roughness_max": 0.92,
        "metallic": 0.0,
        "ao_strength": 0.85,
    },
    "wood": {
        "normal_strength": 1.05,
        "roughness_min": 0.72,
        "roughness_max": 0.85,
        "metallic": 0.0,
        "ao_strength": 0.70,
    },
    "gold": {
        "normal_strength": 0.95,
        "roughness_min": 0.26,
        "roughness_max": 0.42,
        "metallic": 0.85,
        "ao_strength": 0.55,
    },
    "foliage": {
        "normal_strength": 0.30,
        "roughness_min": 0.92,
        "roughness_max": 0.98,
        "metallic": 0.0,
        "ao_strength": 0.12,
    },
    "ice_water": {
        "normal_strength": 0.32,
        "roughness_min": 0.20,
        "roughness_max": 0.34,
        "metallic": 0.0,
        "ao_strength": 0.20,
    },
}


def read_bmp32(path: pathlib.Path) -> np.ndarray | None:
    """Lê BMP 32 bits descompactado devolvendo array RGBA float32 [H, W, 4] em ordem bottom-up."""
    data = path.read_bytes()
    if len(data) < 54 or data[:2] != b"BM":
        return None
    off, hsz, bw, bh, _planes, bpp, comp = struct.unpack_from("<IIiiHHI", data, 10)
    if hsz < 40 or bpp != 32 or comp not in (0, 3):
        return None
    top_down = bh < 0
    if top_down:
        bh = -bh
    if bw <= 0 or bh <= 0 or bw > 8192 or bh > 8192:
        return None
    need = bw * bh * 4
    if off < 54 or off + need > len(data):
        return None
    arr = np.frombuffer(data, dtype=np.uint8, count=need, offset=off).reshape((bh, bw, 4))
    if top_down:
        arr = arr[::-1]
    rgba = arr[..., [2, 1, 0, 3]].copy()
    return rgba


def write_bmp32(path: pathlib.Path, rgba_u8: np.ndarray) -> None:
    """Grava array RGBA uint8 [H, W, 4] (bottom-up) como BMP 32 bits BGRA padrão."""
    bh, bw, _ = rgba_u8.shape
    data_sz = bw * bh * 4
    total_sz = 54 + data_sz
    hdr = struct.pack(
        "<2sIHHI IIIHHIIIIII",
        b"BM",
        total_sz,
        0,
        0,
        54,
        40,
        bw,
        bh,
        1,
        32,
        0,
        data_sz,
        2835,
        2835,
        0,
        0,
    )
    bgra = np.ascontiguousarray(rgba_u8[..., [2, 1, 0, 3]])
    path.write_bytes(hdr + bgra.tobytes())


def box_blur_wrap(img: np.ndarray, radius: int) -> np.ndarray:
    """Filtro de média separável com wrap nas bordas (ideal para texturas tileáveis)."""
    if radius <= 0:
        return img
    k = 2 * radius + 1
    acc = img.astype(np.float32)
    out = np.zeros_like(acc)
    for d in range(-radius, radius + 1):
        out += np.roll(acc, d, axis=1)
    out /= float(k)
    out2 = np.zeros_like(out)
    for d in range(-radius, radius + 1):
        out2 += np.roll(out, d, axis=0)
    out2 /= float(k)
    return out2


def classify_material(rgb: np.ndarray) -> str | None:
    """Classifica automaticamente uma textura opaca em um preset de material cartoon."""
    f = rgb.astype(np.float32) / 255.0
    if f.std() < (5.5 / 255.0):
        return None
    mr, mg, mb = float(f[..., 0].mean()), float(f[..., 1].mean()), float(f[..., 2].mean())
    sat = float((f.max(axis=2) - f.min(axis=2)).mean())

    # Ouro / metal amarelo saturado
    if mr > 0.60 and mg > 0.44 and mb < 0.30 and (mr - mb) > 0.32 and (mg - mb) > 0.16 and sat > 0.30:
        return "gold"
    # Água / gelo azulado
    if mb > mr + 0.10 and mb > mg + 0.04 and mb > 0.42:
        return "ice_water"
    # Grama / folhagem esverdeada
    if mg > mr + 0.04 and mg > mb + 0.06 and sat > 0.12:
        return "foliage"
    # Madeira / terracota / telha quente
    if mr > mg + 0.05 and mg > mb + 0.04 and mr > 0.28 and mr < 0.78 and sat > 0.14:
        return "wood"
    return "stone"


def scharr_grad(h: np.ndarray) -> tuple[np.ndarray, np.ndarray]:
    """Derivadas Scharr com wrap nas bordas (relevo limpo sem serrilhado)."""
    xp = np.roll(h, -1, axis=1)
    xm = np.roll(h, 1, axis=1)
    dx_c = xp - xm
    dx = (3.0 * np.roll(dx_c, 1, axis=0) + 10.0 * dx_c + 3.0 * np.roll(dx_c, -1, axis=0)) / 32.0

    yp = np.roll(h, -1, axis=0)
    ym = np.roll(h, 1, axis=0)
    dy_c = yp - ym
    dy = (3.0 * np.roll(dy_c, 1, axis=1) + 10.0 * dy_c + 3.0 * np.roll(dy_c, -1, axis=1)) / 32.0
    return dx, dy


def build_pbr_maps(rgba: np.ndarray, preset_cfg: dict) -> tuple[np.ndarray, np.ndarray]:
    """Gera (normal_rgba_u8, material_rgba_u8) em estilo cartoon limpo."""
    rgb = rgba[..., :3].astype(np.float32) / 255.0
    lum = rgb[..., 0] * 0.299 + rgb[..., 1] * 0.587 + rgb[..., 2] * 0.114

    # Altura multi-escala (suaviza ruído fino de upscale e preserva sulcos de pedra/madeira)
    h_fine = box_blur_wrap(lum, 1)
    h_mid = box_blur_wrap(lum, 3)
    h_wide = box_blur_wrap(lum, 7)

    dx1, dy1 = scharr_grad(h_fine)
    dx2, dy2 = scharr_grad(h_mid)
    nstr = float(preset_cfg["normal_strength"]) * 2.8
    nx = -(dx1 * 0.55 + dx2 * 0.45) * nstr
    ny = -(dy1 * 0.55 + dy2 * 0.45) * nstr
    nz = np.ones_like(nx)
    inv_l = 1.0 / np.sqrt(nx * nx + ny * ny + nz * nz + 1e-8)
    nx *= inv_l
    ny *= inv_l
    nz *= inv_l

    norm_u8 = np.empty((*lum.shape, 4), dtype=np.uint8)
    norm_u8[..., 0] = np.clip((nx * 0.5 + 0.5) * 255.0 + 0.5, 0, 255).astype(np.uint8)
    norm_u8[..., 1] = np.clip((ny * 0.5 + 0.5) * 255.0 + 0.5, 0, 255).astype(np.uint8)
    norm_u8[..., 2] = np.clip((nz * 0.5 + 0.5) * 255.0 + 0.5, 0, 255).astype(np.uint8)
    norm_u8[..., 3] = 255

    # AO de fendas: compara altura local com a média regional (escurece rejuntes/vincos)
    cavity = np.clip((h_wide - h_fine) * 3.2, 0.0, 1.0)
    ao = np.clip(1.0 - cavity * float(preset_cfg["ao_strength"]), 0.25, 1.0)

    # Rugosidade modulada por altura (partes altas levemente mais lisas, fendas mais foscas)
    rmin = float(preset_cfg["roughness_min"])
    rmax = float(preset_cfg["roughness_max"])
    rel = np.clip((lum - float(lum.min())) / max(float(lum.max() - lum.min()), 1e-4), 0.0, 1.0)
    rough = np.clip(rmax - (rmax - rmin) * rel + cavity * 0.10, 0.08, 1.0)
    metal = np.full_like(rough, float(preset_cfg["metallic"]))

    mat_u8 = np.empty((*lum.shape, 4), dtype=np.uint8)
    mat_u8[..., 0] = np.clip(rough * 255.0 + 0.5, 0, 255).astype(np.uint8)
    mat_u8[..., 1] = np.clip(metal * 255.0 + 0.5, 0, 255).astype(np.uint8)
    mat_u8[..., 2] = np.clip(ao * 255.0 + 0.5, 0, 255).astype(np.uint8)
    mat_u8[..., 3] = 255
    return norm_u8, mat_u8


def main() -> int:
    ap = argparse.ArgumentParser(description="Gera mapas PBR (_n.bmp / _r.bmp) para bblit2-fix hd\\cena.")
    ap.add_argument("--src", required=True, help="Pasta com <hash>.bmp (ex.: C:\\BBLIT2\\bin\\hd\\cena)")
    ap.add_argument("--dst", help="Pasta de destino (padrao: mesma de --src)")
    ap.add_argument("--recipe", default=str(pathlib.Path(__file__).with_name("receita_pbr.json")))
    ap.add_argument("--only", help="Lista separada por virgula de hashes (16 hex) para gerar")
    ap.add_argument("--all", action="store_true", help="Gera para todas as texturas opacas elegiveis")
    ap.add_argument("--dry-run", action="store_true", help="Apenas classifica e resume, sem gravar arquivos")
    args = ap.parse_args()

    src = pathlib.Path(args.src)
    dst = pathlib.Path(args.dst) if args.dst else src
    if not src.is_dir():
        print(f"Erro: pasta nao encontrada: {src}", file=sys.stderr)
        return 1

    recipe = {"presets": DEFAULT_PRESETS, "overrides": {}, "skip": []}
    rpath = pathlib.Path(args.recipe)
    if rpath.is_file():
        loaded = json.loads(rpath.read_text(encoding="utf-8"))
        if "presets" in loaded:
            recipe["presets"] = {**DEFAULT_PRESETS, **loaded["presets"]}
        if "overrides" in loaded:
            recipe["overrides"] = {k.lower(): v for k, v in loaded["overrides"].items()}
        if "skip" in loaded:
            recipe["skip"] = [k.lower() for k in loaded["skip"]]

    skip_set = set(recipe["skip"])
    only_set = {s.strip().lower() for s in args.only.split(",") if s.strip()} if args.only else None
    if not args.all and not only_set:
        print("Use --all ou --only <hash1,hash2,...>.", file=sys.stderr)
        return 1

    counts: dict[str, int] = {}
    skipped_alpha = skipped_flat = skipped_small = skipped_list = generated = 0

    if not args.dry_run:
        dst.mkdir(parents=True, exist_ok=True)

    for entry in sorted(src.iterdir()):
        m = BASE_RE.match(entry.name)
        if not m:
            continue
        sig = m.group(1).lower()
        if only_set and sig not in only_set:
            continue
        if sig in skip_set:
            skipped_list += 1
            continue
        rgba = read_bmp32(entry)
        if rgba is None:
            continue
        bh, bw, _ = rgba.shape
        if min(bw, bh) < 16:
            skipped_small += 1
            continue
        if int(rgba[..., 3].min()) < 250:
            skipped_alpha += 1
            continue

        mat_name = recipe["overrides"].get(sig)
        if mat_name == "skip":
            skipped_list += 1
            continue
        if not mat_name:
            mat_name = classify_material(rgba[..., :3])
        if not mat_name:
            skipped_flat += 1
            continue

        preset_cfg = recipe["presets"].get(mat_name, recipe["presets"]["stone"])
        counts[mat_name] = counts.get(mat_name, 0) + 1
        if not args.dry_run:
            norm_u8, mat_u8 = build_pbr_maps(rgba, preset_cfg)
            write_bmp32(dst / f"{sig}_n.bmp", norm_u8)
            write_bmp32(dst / f"{sig}_r.bmp", mat_u8)
        generated += 1

    print(f"PBR {'(dry-run) ' if args.dry_run else ''}concluido: {generated} pares gerados")
    print(f"  por material: {counts}")
    print(f"  pulados: alfa={skipped_alpha}, lisa={skipped_flat}, pequena={skipped_small}, lista={skipped_list}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
