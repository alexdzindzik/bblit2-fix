# Gerador Offline PBR (`tools/hd_pbr/`)

Gera localmente os mapas `<hash>_n.bmp` (Normal Map em espaço tangente OpenGL) e `<hash>_r.bmp` (Material Map: `R` = rugosidade, `G` = metalicidade, `B` = oclusão de fendas/AO) a partir das suas texturas em `bin\hd\cena\`.

Nenhuma textura do jogo vai para este repositório: apenas este script e a receita em texto (`receita_pbr.json`).

## Requisito
- Python 3.10+ com `numpy`.

## Como gerar
```powershell
# Teste sem gravar nada:
python tools/hd_pbr/gerar_pbr.py --src C:\BBLIT2\bin\hd\cena --all --dry-run

# Gerar para todas as texturas opacas elegiveis em hd\cena:
python tools/hd_pbr/gerar_pbr.py --src C:\BBLIT2\bin\hd\cena --all

# Gerar apenas uma lista especifica de hashes:
python tools/hd_pbr/gerar_pbr.py --src C:\BBLIT2\bin\hd\cena --only 0123456789abcdef,fedcba9876543210
```

## Presets de material (`receita_pbr.json`)
- `stone`: pedra, tijolo, pirâmide e arenito (relevo marcante, fosco).
- `wood`: madeira, portas, telhas e vigas.
- `gold`: ouro e metais amarelos saturados (mais liso e metálico).
- `foliage`: grama e vegetação (bem fosco e suave, sem efeito plástico).
- `ice_water`: gelo e água azulada.

Para ajustar uma textura específica, adicione `"<hash>": "stone"` (ou `"skip"`) em `"overrides"` no `receita_pbr.json`.
