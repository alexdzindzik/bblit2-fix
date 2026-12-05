// Tradução de endereços entre versões do bblit2.exe (brasileiro -> internacional). Contas puras, testadas em
// tests/test_addrmap.c. O mod escreve todos os endereços como no executável brasileiro; com outra versão, cada um passa
// por addr_map com a tabela dela (src/addr_int.h, gerada por tools/versoes/mapa_enderecos.py).
#ifndef ADDRMAP_H
#define ADDRMAP_H

// trecho [lo, hi) do brasileiro que, na outra versão, está deslocado de delta bytes
typedef struct { unsigned lo, hi; int delta; } ADDR_SEG;

// endereço do brasileiro -> o da outra versão; 0 se cair fora de todos os trechos (segs em ordem, sem sobreposição)
unsigned addr_map(const ADDR_SEG *segs, int n, unsigned a);

// Confere n bytes do jogo (have, no endereço have_va da versão em uso) contra os esperados no brasileiro (want, em
// want_va). Vale byte igual; onde diferem, um trecho de 4 bytes que cubra a diferença vale se for um endereço absoluto
// que traduz para o da versão em uso (map(want) == have) ou um deslocamento de call/jmp (rel32 contado do fim dos 4
// bytes) cujo destino traduz para o destino da versão em uso. map devolve 0 para endereço sem tradução.
// Devolve 1 se tudo bate.
int addr_code_match(const unsigned char *have, unsigned have_va, const unsigned char *want, unsigned want_va, int n,
                    unsigned (*map)(unsigned));

#endif
