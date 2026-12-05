"""Testes da tabela de endereços (rodam sem os executáveis do jogo): python3 -m pytest tools/versoes"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import mapa_enderecos as m


def test_merge_junta_vizinhos_com_o_mesmo_delta():
    s = m.merge_segments([(0x401000, 0x401010, 0), (0x401010, 0x401020, 0), (0x401030, 0x401040, 0),
                          (0x401040, 0x401050, 0x70)])
    assert s == [(0x401000, 0x401020, 0), (0x401030, 0x401040, 0), (0x401040, 0x401050, 0x70)]


def test_code_segments_pula_o_trecho_diferente():
    ba = [0x401000, 0x401005, 0x40100a, 0x40100f]
    bt = ['push 0x4d0844', 'call 0x407d30', 'mov eax,0x1', 'ret']
    ua = [0x401000, 0x401005, 0x40100a, 0x401011]
    ut = ['push 0x4d0404', 'call 0x407da0', 'xor eax,eax', 'ret']
    segs, ops = m.code_segments(ba, bt, ua, ut)
    assert m.lookup(segs, 0x401005) == 0x401005           # call igual (alvo ignorado)
    assert m.lookup(segs, 0x40100a) is None                # instrução diferente: sem tradução
    assert m.lookup(segs, 0x40100f) == 0x401011


def test_data_segments_pelo_operando_das_instrucoes_iguais():
    ba = [0x401000, 0x401005, 0x40100a, 0x40100f, 0x401014]
    bt = ['push 0x4d0844', 'mov eax,ds:0x4d0900', 'mov ds:0x4d0a00,eax', 'push 0x5f5e10', 'mov ds:0x637800,eax']
    ua = list(ba)
    ut = ['push 0x4d0404', 'mov eax,ds:0x4d04c0', 'mov ds:0x4d05c0,eax', 'push 0x5f5e10', 'mov ds:0x6373c0,eax']
    _, ops = m.code_segments(ba, bt, ua, ut)
    segs, n = m.data_segments(ba, bt, ua, ut, ops)
    assert n == 5
    assert m.lookup(segs, 0x4d0848) == 0x4d0408           # campo entre duas variáveis vistas
    assert m.lookup(segs, 0x4d0a40) == 0x4d0600           # até DATA_PAD depois da última
    assert m.lookup(segs, 0x5f5e10) is None                # constante isolada com outro delta: fora
    assert m.lookup(segs, 0x637804) == 0x6373c4
