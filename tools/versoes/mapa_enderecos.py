#!/usr/bin/env python3
"""Tabela de endereços de outra versão do bblit2.exe, a partir do brasileiro.

Uso: python3 mapa_enderecos.py <bblit2.exe brasileiro> <bblit2.exe da outra versão> <saída .h> [pasta src do mod]

Desmonta os dois executáveis (objdump), alinha as instruções ignorando os endereços absolutos e monta:
- segmentos de código: trechos de instruções iguais nas duas versões, com o deslocamento de cada um;
- segmentos de dados: o deslocamento de cada variável, lido nas próprias instruções do jogo que a usam
  (a mesma instrução, nas duas versões, aponta para o endereço da variável em cada uma).
Grava um .h com a tabela (só endereços e deslocamentos, nenhum byte do jogo) e, com a pasta src, confere se todos os
endereços que o mod usa caem num segmento. Os executáveis não vão para o repositório.
"""
import difflib
import os
import re
import shutil
import struct
import subprocess
import sys
import zlib
from collections import Counter, defaultdict

ADDR = re.compile(r'0x([4-6][0-9a-f]{5})\b')
CODE_LO, CODE_HI = 0x401000, 0x481000      # .text do bblit2.exe (as duas versões: mesmo layout de seções)
DATA_LO, DATA_HI = 0x481000, 0x700000      # .rdata, .data, .bss
DATA_PAD = 0x100                           # até onde um segmento de dados vale depois da última variável vista


def objdump():
    for n in ('i686-w64-mingw32-objdump', 'objdump'):
        if shutil.which(n):
            return n
    sys.exit('precisa do objdump (binutils)')


def disasm(path):
    out = subprocess.run([objdump(), '-d', '-M', 'intel', '--no-show-raw-insn', path],
                         capture_output=True, text=True, check=True).stdout
    addrs, raw = [], []
    for line in out.splitlines():
        m = re.match(r'\s+([0-9a-f]+):\t(.*)', line)
        if m:
            addrs.append(int(m[1], 16))
            raw.append(m[2].strip())
    return addrs, raw


def norm(t):
    return ADDR.sub('ADDR', t)


def merge_segments(pairs):
    """pairs: (lo, hi, delta) em ordem; junta vizinhos encostados com o mesmo delta."""
    out = []
    for lo, hi, d in pairs:
        if out and out[-1][2] == d and out[-1][1] == lo:
            out[-1][1] = hi
        else:
            out.append([lo, hi, d])
    return [tuple(s) for s in out]


def code_segments(ba, bt, ua, ut):
    sm = difflib.SequenceMatcher(None, [norm(t) for t in bt], [norm(t) for t in ut], autojunk=False)
    ops = sm.get_opcodes()
    segs = []
    for tag, i1, i2, j1, j2 in ops:
        if tag != 'equal':
            continue
        lo = ba[i1]
        hi = ba[i2] if i2 < len(ba) else ba[-1] + 16      # até o começo da próxima instrução
        segs.append((lo, hi, ua[j1] - ba[i1]))
    return merge_segments(segs), ops


def data_segments(ba, bt, ua, ut, ops):
    seen = defaultdict(Counter)
    for tag, i1, i2, j1, j2 in ops:
        if tag != 'equal':
            continue
        for k in range(i2 - i1):
            xb, xu = ADDR.findall(bt[i1 + k]), ADDR.findall(ut[j1 + k])
            if len(xb) != len(xu):
                continue
            for p, q in zip(xb, xu):
                p, q = int(p, 16), int(q, 16)
                if DATA_LO <= p < DATA_HI:
                    seen[p][q - p] += 1
    pts = sorted((a, c.most_common(1)[0][0]) for a, c in seen.items())
    runs = []                                               # [primeiro, último, delta]
    for a, d in pts:
        if runs and runs[-1][2] == d:
            runs[-1][1] = a
        else:
            runs.append([a, a, d])
    # cada trecho vale do primeiro endereço visto até DATA_PAD depois do último, sem invadir o seguinte; um trecho de
    # um endereço só, cercado por vizinhos de outro delta, costuma ser uma constante que parece endereço: fica fora
    segs = []
    for n, (lo, last, d) in enumerate(runs):
        if lo == last and 0 < n < len(runs) - 1 and runs[n - 1][2] == runs[n + 1][2] and d != runs[n - 1][2]:
            continue
        nxt = runs[n + 1][0] if n + 1 < len(runs) else DATA_HI
        segs.append((lo, min(last + DATA_PAD, nxt), d))
    return merge_segments(segs), len(pts)


def lookup(segs, a):
    for lo, hi, d in segs:
        if lo <= a < hi:
            return a + d
    return None


def crc32_file(path):
    with open(path, 'rb') as f:
        return zlib.crc32(f.read()) & 0xffffffff, os.path.getsize(path)


def mod_addresses(src):
    found = set()
    for name in sorted(os.listdir(src)):
        if not name.endswith(('.c', '.h')) or name.startswith('addr_'):   # a própria tabela fica de fora
            continue
        for line in open(os.path.join(src, name), encoding='utf-8', errors='replace'):
            code = line.split('//')[0]
            for m in re.findall(r'0x([4-6][0-9a-fA-F]{5})\b', code):
                found.add(int(m, 16))
    return sorted(found)


def write_header(path, crc, size, code, data):
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('// Gerado por tools/versoes/mapa_enderecos.py (não editar à mão): endereços do bblit2.exe internacional\n')
        f.write('// (6 idiomas) a partir dos do brasileiro. Só endereços e deslocamentos; nenhum byte do jogo.\n')
        f.write('#ifndef ADDR_INT_H\n#define ADDR_INT_H\n\n#include "addrmap.h"\n\n')
        f.write('#define ADDR_INT_CRC  0x%08xu\n#define ADDR_INT_SIZE %du\n\n' % (crc, size))
        for name, segs in (('addr_int_code', code), ('addr_int_data', data)):
            f.write('static const ADDR_SEG %s[] = {\n' % name)
            for lo, hi, d in segs:
                f.write('    { 0x%06x, 0x%06x, %s0x%x },\n' % (lo, hi, '-' if d < 0 else '', abs(d)))
            f.write('};\n#define %s_N ((int)(sizeof %s / sizeof %s[0]))\n\n' % (name.upper(), name, name))
        f.write('#endif\n')


def main():
    if len(sys.argv) < 4:
        sys.exit(__doc__)
    br, other, out = sys.argv[1:4]
    src = sys.argv[4] if len(sys.argv) > 4 else None
    ba, bt = disasm(br)
    ua, ut = disasm(other)
    code, ops = code_segments(ba, bt, ua, ut)
    same = sum(i2 - i1 for tag, i1, i2, _, _ in ops if tag == 'equal')
    data, nref = data_segments(ba, bt, ua, ut, ops)
    crc, size = crc32_file(other)
    write_header(out, crc, size, code, data)
    print('instruções: %d e %d, iguais sem endereços %d (%.2f%%)' % (len(bt), len(ut), same, 100.0 * same / len(bt)))
    print('segmentos: código %d, dados %d (%d variáveis vistas)' % (len(code), len(data), nref))
    print('outro exe: crc32 %08x, %d bytes -> %s' % (crc, size, out))
    if src:
        bad = 0
        for a in mod_addresses(src):
            segs = code if CODE_LO <= a < CODE_HI else data
            if lookup(segs, a) is None:
                bad += 1
                print('  sem tradução: 0x%06x' % a)
        print('endereços do mod: %d, sem tradução: %d' % (len(mod_addresses(src)), bad))
        return 1 if bad else 0
    return 0


if __name__ == '__main__':
    sys.exit(main())
