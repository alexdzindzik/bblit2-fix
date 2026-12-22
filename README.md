# BBLIT2 Fix — Pernalonga e Taz: O Furacão do Tempo

[English](README.en.md)

Criei este projeto inicialmente para mim mesmo, por gostar muito de **Pernalonga e Taz: O Furacão do Tempo** (*Bugs Bunny & Taz: Time Busters*, Infogrames, 2000/2001), e decidi disponibilizá-lo para ajudar outras pessoas a rodarem a versão de PC sem problemas no Windows 10 e 11.

## Como funciona

A solução consiste em apenas dois arquivos: `dinput.dll` e `bblit2fix.ini`. Nenhum arquivo original do jogo é modificado: todas as correções e melhorias são aplicadas diretamente na memória quando o jogo abre. Se quiser voltar ao estado original, basta apagar o `dinput.dll`.

## Instalação rápida

1. Baixe a versão mais recente na aba [Releases](https://github.com/alexdzindzik/bblit2-fix/releases) deste repositório.
2. Extraia os arquivos `dinput.dll` e `bblit2fix.ini` para a pasta `bin` do jogo, a mesma onde fica o executável (`bblit2.exe`).
3. Ajuste as opções no `bblit2fix.ini`, se desejar, e inicie o jogo normalmente.

Funciona com a versão brasileira e com a internacional (6 idiomas) do jogo: veja os [requisitos](#requisitos) e a [instalação detalhada](#instalação). Instruções em inglês: [README.en.md](README.en.md).

## Sobre o projeto

Embora tenha sido inspirado no [BBLIT Remaster](https://github.com/InLineR495/BBLIT-Remaster) (feito para *Lost in Time*, do mesmo motor), este é um projeto totalmente separado. O executável de *O Furacão do Tempo* tem outra estrutura e nenhum endereço em comum com o de *Lost in Time*.

## Vídeo

[![Vídeo da versão 0.24.0 no YouTube](https://img.youtube.com/vi/jvaNyXDpxx4/maxresdefault.jpg)](https://youtu.be/jvaNyXDpxx4)

Vídeo vitrine da **0.24.0** (1 min 04 s, 1080p 60 fps): menus 16:9 antes/depois, calibração de iluminação cartoon por Era (Granwich com Vovó cel-shaded e espelho de mão HD, Templo Asteca, Viking com sombra de contato no gelo, Árabe com funis de vento contínuos, Transilvânia gótica com janelas emissivas) e o Menu Overlay ao vivo com 51 opções. Também seguem no canal o [vídeo completo da 0.15](https://youtu.be/6U3Ke2OkAiU) (2 min 25 s), o [Shorts da 0.15](https://youtube.com/shorts/wn8yMQIpov4) e o [teaser da 0.12](https://youtu.be/U_6izGr0n9c).

## Antes e depois

Capturas no próprio jogo, em 2560×1440 (v0.18). Nos menus, na pausa e no HUD, o "antes" é o mod sem os pacotes opcionais; no cenário e nos efeitos, é a tecla de comparação, no mesmo lugar.

| | Antes | Depois |
|---|---|---|
| **Tela inicial** (v0.15: arte ilustrada em 16:9, no [pacote dos menus](#menus-em-hd-prontos-opcional)) | ![menu original](docs/menu_antes.jpg) | ![menu com o pacote](docs/menu_depois.jpg) |
| **Configuração** (v0.15, no pacote dos menus) | ![configuração original](docs/config_antes.jpg) | ![configuração com o pacote](docs/config_depois.jpg) |
| **Carregar jogo** (v0.15: lista na Lilita One, o jogo escolhido em dourado) | ![tela de carregar original](docs/carregar_antes.jpg) | ![tela de carregar com o pacote](docs/carregar_depois.jpg) |
| **Pausa com o controle conectado** (v0.15: letras novas, fita e cenoura) | ![pausa original](docs/pausa_antes.jpg) | ![pausa com as letras novas](docs/pausa_depois.jpg) |
| **HUD da fase** (v0.15: medalhões, barra de vida em cápsula e relógio de bolso, gerados pelo `make_pack.py`) | ![HUD original](docs/hud_hd_antes.jpg) | ![HUD com medalhões](docs/hud_hd_depois.jpg) |
| **Texturas do cenário** (v0.15, experimental: Ctrl+F12 no mesmo quadro) | ![texturas originais](docs/cena_antes.jpg) | ![texturas remasterizadas](docs/cena_depois.jpg) |
| **Contorno, volume e efeitos de imagem** (mesmo lugar, com as texturas originais) | ![sem contorno e efeitos](docs/efeitos_antes.jpg) | ![com contorno e efeitos](docs/efeitos_depois.jpg) |
| **Itens surgindo do nada** (mesmo lugar; o item azul à esquerda) | ![distância original](docs/objetos_original.jpg) | ![distância do mod](docs/objetos_mod.jpg) |
| **HUD no widescreen** (ícones 3D x contadores) | ![HUD antes](docs/hud_antes.jpg) | ![HUD depois](docs/hud_depois.jpg) |

Com o pacote dos menus, as telas de Som, Vídeo e Controles também ficam em 16:9:

![Som, Vídeo e Controles com o pacote dos menus](docs/menus_16x9.jpg)

Na **v0.20**, a iluminação cartoon em espaço de mundo acrescenta sombras reais projetadas pelos personagens, luz solar quente estilo *Wind Waker HD*, reflexos na água e perspectiva aérea (2560×1440):

![Iluminação Cartoon Moderna v0.20](docs/iluminacao_cartoon.jpg)

Na **v0.23**, os **perfis de iluminação por Era** (`Auto (Templo)`, `Arabe`, `Viking`, `Transilvania`, `Asteca`, `Padrao`) adaptam sol, sombra e neblina automaticamente a cada cenário, **tochas e fogueiras** acompanham suavemente o giro de câmera em até 144 FPS, o **Bloom e especular** preservam peles claras e pedra fosca e a **sombra circular preta do PS1** dá lugar apenas às sombras 3D reais (2560×1440):

![Templo Asteca — Iluminação por Era v0.23](docs/templo_asteca.jpg)

Na **v0.24**, a **calibração visual por Era** aprimora cada cenário preservando a estética cartoon original: **Transilvânia** ganha atmosfera gótica noturna com névoa pré-HUD e janelas/portas emissivas em brilho quente, **Era Viking** adiciona sombra de contato 3D no lago congelado, **Era Árabe** traz funis de vento contínuos e sombras limpas, a **Vovó** recupera seu vestido cel-shaded clássico e o ícone de HUD ganha um **espelho de mão octogonal** em HD:

![Vitrine das Eras e HUD v0.24](docs/eras_v024.jpg)

Na **v0.25**, a **Evolução PBR para o cenário** adiciona mapas de relevo (`_n.bmp`) e material (`_r.bmp`: rugosidade, metal e AO de fendas) às texturas de `hd\cena` com um **gerador offline incluso** (`tools/hd_pbr/`), além de **Céu HD pintado por Era** (com suporte opcional a `hd\sky\<era>.bmp`), iluminação hemisférica (IBL) e **água com reflexos SSR e cáusticas** — tudo preservando o estilo cartoon clássico (2560×1440):

![Evolução PBR, Céu HD e Água SSR v0.25](docs/pbr_v025.jpg)

Na **v0.21–0.25**, o **Menu Overlay ao vivo** (**Select + Start** no controle ou **Insert / F1** no teclado) permite ajustar todas as **57 opções** de iluminação, PBR, céu HD, reflexo na água (SSR), visual, controle e sistema em tempo real — incluindo **badge colorido da Era ativa** no cabeçalho, `Limiar do Bloom`, seleção ao vivo de `Tela Sem Bordas` e `Monitor` (com redimensionamento dinâmico do FBO) e avisos flutuantes de atalhos (`F12`, `Ctrl+F12`, `F7`, `F6`) — e salvar direto no `bblit2fix.ini` (2560×1440):

![Menu Overlay ao vivo v0.24](docs/overlay_menu.jpg)

As 4 abas do overlay (`ILUMINACAO`, `VISUAL`, `CONTROLE` e `SISTEMA` — ampliadas na **v0.22–0.25** com perfis de luz por era, controles de Evolução PBR / Céu HD / Água SSR, badge da Era ativa, ocultação da sombra PS1, `Limiar do Bloom`, contador de FPS + 1% pior, troca de FPS alvo ao vivo, `Tela Sem Bordas` + seleção de `Monitor`, sombra do HUD, modelos dupla face, Modo Foto e toasts flutuantes de confirmação):

![Abas do Menu Overlay v0.24](docs/overlay_abas.jpg)

Resumo em imagens das versões antigas: [`docs/comparacao_v010.png`](docs/comparacao_v010.png) e [`docs/comparacao_v09.png`](docs/comparacao_v09.png). O histórico de versões está em [`CHANGELOG.md`](CHANGELOG.md).

## O que muda

**Vídeo**
- **Movimento suave a 60, 120, 144 fps ou na taxa do monitor** (ampliado até a 0.23): a lógica do jogo continua presa a 30 Hz, como no original; o mod grava o desenho de cada tick e, entre um tick e o seguinte, mostra quadros intermediários com o cenário, a câmera, os personagens, os objetos, as sombras e os efeitos 2D em posições interpoladas (incluindo reprojeção em espaço de mundo para chamas e partículas ao girar a câmera na 0.23). A imagem fica 1 tick (~33 ms) atrás do jogo, como no [BBLIT Remaster](https://github.com/InLineR495/BBLIT-Remaster), de onde vêm a ideia e a regra de salto. Cortes de câmera e teletransportes não são interpolados. `fps=0` (padrão) usa a taxa do monitor; `fps=30` volta ao jogo original.
- **Tela cheia na resolução do monitor** (testado em 2560×1440), sem trocar o modo de vídeo e sem exigir área de trabalho em 16 bits. O original não abre no Windows moderno ("You must set your desktop bit depth to 16bit").
- **Widescreen de verdade (Hor+)**: em 16:9 o jogo mostra mais cenário dos lados, sem esticar. Menus e telas 2D continuam em 4:3 no centro, ampliados com suavização.
- **Antisserrilhado**: MSAA 4× + supersampling 2× (renderização interna em 2× a resolução da tela).
- **Mipmaps e filtro anisotrópico 16×** nas texturas filtradas: menos "chuvisco" ao longe.
- **Distância de visão** até 4× a original (limitada pelo tamanho da tabela de ordenação do motor) e buffers de polígonos 4× maiores.
- **Menos coisas "brotando" do nada**: itens, personagens e objetos aparecem de 2× mais longe (configurável até 4×), e os modelos mantêm o detalhe máximo até 4× mais longe antes de trocar pelos simplificados (LOD).
- **Nada some nas laterais do widescreen**: o teste de visibilidade dos objetos foi ajustado para a tela larga.
- **Palmeiras e pedras inteiras em resolução alta**: em resolução alta (visto em 4K), as palmeiras viravam um toco com as folhas soltas no alto e as pedras que quebram (Moon Valley) mostravam só uma faixa escura embaixo, também sem o mod. A conta da matriz desses objetos estourava 16 bits; o mod a refaz (`model_matrix_fix`).
- **Modelos dupla face** (novo na 0.22, `[video] double_sided_models=1`): evita buracos transparentes no interior de malhas abertas de personagens (como a boca do Taz, onde aparecia o cenário atrás), pulando o *backface culling* na CPU apenas para faces opacas de objetos enquanto mantém o cenário e superfícies translúcidas inalterados.
- **Cenas como no PS1**: no PC, a troca para a cena e de volta para a fase é quase instantânea, e a cena da vovó depois de cada chefe parecia cortada (no PS1, a imagem fica na tela enquanto o CD carrega). Agora a imagem escurece em 1 s quando uma cena começa ou termina, a fase seguinte clareia em 1 s, e o fim da fala que o jogo cortava termina (`scene_fade`).
- **HUD alinhado**: no widescreen, os ícones 3D (cenoura, moeda de ouro) ficam junto dos contadores, no 4:3 central.
- **Pós-processamento opcional**: brilho suave nas luzes (bloom), nitidez adaptativa (CAS), saturação, contraste e vinheta. Tudo regulável ou desligável no ini.
- **Visual de desenho animado** (novo na 0.15, seção `[toon]`): traço de contorno nos personagens e objetos, volume com luz de cima e da esquerda, um brilho na borda do lado da sombra (rim light), e a luz rebatida, em que a cor de uma superfície tinge um pouco o que está perto (grama nos pés, madeira no chão ao lado). Cada efeito se regula ou desliga no ini. Em placa sem shaders GLSL, o mod desliga sozinho o contorno e a luz rebatida e avisa no log; o volume e o brilho da borda não usam shader e continuam. A qualidade automática não mexe nesses efeitos: se o jogo ficar lento, ponha `outline=0`, `volume=0`, `rim=0` e `bounce_light=0`.
- **Iluminação Cartoon Moderna** (novo na 0.20, ampliado na 0.23–0.24, seção `[lighting]`): shadow mapping 2048×2048 em espaço de mundo com sombras reais projetadas por personagens, inimigos, itens e objetos + sombra de contato 3D no lago congelado Viking, ocultação da sombra circular original do PS1 (`hide_blob_shadow=1`), perfis automáticos por Era (`preset=0`: Granwich, Asteca, Templo, Árabe com funis de vento contínuos, Viking e Transilvânia gótica noturna com névoa pré-HUD e janelas/portas emissivas com brilho quente) mantendo o terreno Gouraud liso, até 8 luzes dinâmicas automáticas para tochas, chamas, portais e janelas, reflexos e brilhos na água, brilho suave no ouro real e neblina atmosférica adaptada ao cenário. O atalho **F7** alterna o efeito ao vivo no jogo.
- **Menu Overlay ao vivo** (novo na 0.21, ampliado na 0.22–0.24): pressione **Select (Back) + Start** no controle Xbox/XInput ou **Insert** / **F1** no teclado para abrir um painel translúcido com **51 ajustes em tempo real** divididos em 4 abas (`ILUMINACAO`, `VISUAL`, `CONTROLE` e `SISTEMA`) — com **badge da Era ativa** no cabeçalho, perfil de luz por era, ocultação da sombra PS1, `Limiar do Bloom`, ajuste de sol, sombras, neblina, FOV, contorno, pós-processamento, curvas do controle, contador discreto de FPS + 1% pior no canto (`[hud] show_fps`), FPS alvo ao vivo (`Monitor/30/60/90/120/144/165/240`), `Tela Sem Bordas` e troca de `Monitor` ao vivo com redimensionamento dinâmico do FBO, sombra do HUD, modelos dupla face, **Modo Foto** (**F6** oculta o HUD / congelar cena no menu) e toasts flutuantes discretos para atalhos (`F12`, `Ctrl+F12`, `F7`, `F6`) — e salve direto no `bblit2fix.ini` com **X** (ou **F5**).
- **Letras e HUD em HD**: a fonte do jogo, os números, ícones e desenhos da pausa são redesenhados em 4× com contorno liso (xBR, feito na hora pelo mod a partir das texturas do próprio jogo; nenhum arquivo de textura é distribuído). As texturas são reconhecidas pelo desenho, e não pelas cores, então funciona com qualquer ajuste de "Brilho" do menu Vídeo.
- **Menus 2D em 16:9 de verdade**: a tela inicial, as de configuração, a de carregar e as aberturas ocupam a tela inteira sem esticar nada. O mod mede o fundo de anéis do próprio jogo (centro, achatamento e a cor de cada anel) e continua o desenho até as bordas; nas aberturas, a cor lisa do fundo. Cada fundo fica pronto assim que o jogo carrega a imagem, então ao trocar de menu a tela 16:9 aparece inteira de uma vez. Os textos são desenhados direto na resolução do monitor, e nomes que ficavam encavalados em português ("Carregar Jogo" em cima de "Configuração") são desenhados um pouco mais estreitos.
- **HUD da fase em HD (opcional)**: as silhuetas do Pernalonga e do Taz, os números, o espelho, as medalhas e os outros ícones do HUD ficam lisos de verdade. Com a pasta `hd` existindo, o mod salva as texturas do HUD em `hd\hud\fonte` na primeira vez que o jogo as carrega; rodando o `make_pack.py` de novo, as silhuetas em preto e branco são **retraçadas** (contorno em curvas, sem serrilhado e sem perder olhos, dedos e pernas) e os ícones coloridos passam pelo Real-ESRGAN. Sem o pacote, o HUD continua no xBR (`hud_hd`).
- **Sombra suave no HUD**: as silhuetas e os ícones do HUD ganham uma sombra escura e desfocada, deslocada para baixo e para a direita, que destaca o HUD do cenário (`[hud] shadow`, em % de opacidade; 0 desliga).
- **Pacote HD dos menus (opcional)**: o script `tools/hd_menu/make_pack.py` amplia 4× os ícones, logos e fundos dos menus com o Real-ESRGAN, a partir dos arquivos do seu jogo, e pode deixar a tela inicial no mesmo azul escuro da tela de configuração. O mod usa a pasta `bin\hd` sozinho e mistura cada ícone ao fundo pronto, sem retângulo em volta. Veja [tools/hd_menu](tools/hd_menu/README.md).
- **Menu principal, Configuração, Som, Vídeo, Controles e tela de carregar em 16:9 (opcional)**: a partir de uma imagem ilustrada sua para cada tela, os scripts `tools/hd_menu/menu16x9.py`, `tools/hd_menu/config16x9.py`, `tools/hd_menu/som16x9.py`, `tools/hd_menu/video16x9.py`, `tools/hd_menu/controles16x9.py` e `tools/hd_menu/carregar16x9.py` montam as pastas `bin\hd\menu16x9`, `bin\hd\config16x9`, `bin\hd\som16x9`, `bin\hd\video16x9`, `bin\hd\controles16x9` e `bin\hd\carregar16x9`. Com elas, essas telas ocupam a tela toda em alta resolução, com o item sob o mouse ou o controle realçado; na de carregar, a lista é a dos seus jogos salvos, com o escolhido em dourado; na de Som, as barras mostram o volume do jogo; na de Vídeo, as marcações são as do jogo; nas de Controles, as teclas são as que o jogo usa. O jogo continua decidindo tudo: o mod só desenha e traduz o mouse e o controle. A exceção é a linha da resolução do monitor na tela de Vídeo, que não existe no jogo: clicar nela grava essa resolução, como o `native_res` faz ao abrir. Veja [tools/hd_menu](tools/hd_menu/README.md), ou use o [pacote pronto](#menus-em-hd-prontos-opcional).
- **HUD com medalhões e letras novas nos menus (opcional, novo na 0.15, espelho atualizado na 0.24)**: o mesmo `make_pack.py` grava a barra de vida em cápsula com 6 partes, um medalhão com o retrato de cada personagem (tirado das imagens do seu jogo) e um espelho de mão octogonal em HD (substituindo o antigo relógio de bolso), e redesenha as letras da pausa, do inventário e das dicas na fonte Lilita One, com contorno escuro e cores novas (o item escolhido em amarelo-alaranjado, com uma cenoura ao lado). Vêm junto a fita creme atrás do título da pausa, os botões A, B, X e Y redondos e cheios na cor do botão, e ícones 3D novos (claquete, folhas da cenoura e moeda). A barra de vida é cortada pela vida, como no PlayStation. Na 0.15.1, a barra do poder (a energia da armadura) ganhou moldura própria, mais fina e azul, que só aparece enquanto há poder e desce de forma contínua; quem já tinha o pacote roda o `make_pack.py` de novo. Sem esses pacotes, o HUD e as letras ficam como antes. Veja [tools/hd_menu](tools/hd_menu/README.md).
- **Texturas do cenário remasterizadas (opcional, experimental, novo na 0.15)**: o mod lê texturas 4× ou 8× de `bin\hd\cena` (`[video] hd_scene`) no lugar das do jogo, e **Ctrl+F12** alterna na hora entre as novas e as originais, para comparar. Uma textura que aparece com outras cores em outra fase fica com a original. Nenhuma textura vem com o mod nem vai para este repositório: só a receita das escolhas (`tools/hd_cena/receita.json`, texto). As ferramentas usadas para gerá-las ([tools/hd_cena](tools/hd_cena/README.md) e [tools/ia](tools/ia/README.md): Real-ESRGAN e FLUX.2 klein rodando no PC, testadas numa RTX 3080) estão aqui como referência: ainda usam os caminhos do PC de testes (`C:\BBLIT2`, `C:\IA`), não baixam os modelos sozinhas, precisam do `texdump.bin` (`[fix] dump_textures=1`) e o `gerar.bat` fecha o Steam antes de rodar.
- **Telas Vídeo e Controles** do menu voltam a mostrar todos os itens (com a imagem ampliada, o jogo só redesenhava um item de cada vez).
- **Qualidade automática**: se o PC não segurar 30 quadros por segundo, o mod reduz o antisserrilhado sozinho.

**Controle**
- **Controle Xbox/XInput** convertido nas teclas que você configurou no jogo (o jogo lê o teclado pelo DirectInput; o controle é somado ali).
- **Controle nos menus do início** (1 jogador, Carregar jogo, Configuração): o jogo só deixa usar esses menus com o mouse. Com o controle, o direcional ou o analógico pula de item em item (o item fica realçado como se o mouse estivesse em cima), A ou Start confirma e B volta. Na tela de carregar, A no jogo salvo já leva o foco para "Carregar" (`menu_navigation`).
- **Botões do Xbox nas dicas**: com o controle conectado, as dicas e menus do jogo mostram Ⓐ Ⓑ Ⓧ Ⓨ, LB, RB e Menu no lugar das teclas (redondos, todos do mesmo tamanho e na altura das letras), e voltam às teclas na hora em que o controle é desconectado (`button_prompts`). Nos menus da pausa, o **B** volta ao menu anterior, como no Xbox.
- **Controle nos menus do início**: a seta do mouse some enquanto você navega pelo controle e volta quando o mouse se mexe.
- **Menus de opções centralizados**: os menus "nome ... valor" (como Opções > Som) ficam no meio da tela; em português os nomes longos empurravam tudo para a esquerda (`center_menus`).
- Câmera no analógico direito e em LT/RT, com inversão configurável.

| Controle | Ação |
|---|---|
| Analógico esquerdo / direcional | Andar |
| A | Pular (e Enter nos menus) |
| X | Chutar |
| B | Orelhas / escapar |
| Y | Ação |
| LB | Chamar o amigo |
| RB | Trocar a câmera |
| LT / RT ou analógico direito | Girar a câmera |
| Clique no analógico direito | Visão em primeira pessoa |
| Start | Pausa (Esc) |
| Back | Menu anterior (F4) |

**Outros**
- **Versão internacional** (novo na 0.17): o `bblit2.exe` internacional (6 idiomas, novembro de 2000) tem quase o mesmo código da brasileira, em outros endereços. Uma tabela gerada pelo `tools/versoes/mapa_enderecos.py` traduz cada endereço do mod, e todas as melhorias valem nela também.
- **Idioma detectado pelo CD**: a versão brasileira só tem as falas em `SPEECH\05`; se o registro estiver em outro idioma, o jogo fica em inglês e **sem vozes**. Agora menus e falas saem em português. No disco internacional, fica o idioma escolhido na instalação (o do registro), se o disco tiver as falas dele.
- **Jogo em segundo plano**: clicar no outro monitor ou em outra janela não derruba mais o jogo (o original destrói e recria a janela e o OpenGL a cada perda de foco). Alt+Tab funciona.
- Log de diagnóstico em `bin\bblit2fix.log`; os das sessões anteriores ficam em `bin\logs` (os 30 mais novos, `keep_logs` no `[fix]`).

**Para rodar em qualquer PC**
- Funciona com a pasta do jogo copiada para qualquer lugar, mesmo em um PC onde o jogo nunca foi instalado (sem a chave no registro). O jogo passa a usar a pasta de onde está rodando: `config.pc` e saves ficam na própria pasta `bin`.
- Já na primeira execução o jogo abre na resolução do monitor (a resolução é ajustada em memória, logo depois que o jogo lê o `config.pc`).
- Escala do Windows acima de 100% (notebooks costumam vir com 125% ou 150%) não reduz mais a resolução.
- Monitores 16:9, 16:10 e 21:9 em widescreen; monitores 5:4 ficam em 4:3 com faixas em cima e embaixo.
- Se a placa recusar alguma coisa (memória, limite de tamanho, falta de shaders), o mod tenta uma configuração mais leve, até desligar o recurso, e registra o que fez no log. Em monitores 4K o supersampling fica desligado (a imagem já é nítida e seria pesado demais).
- Se uma execução travar na abertura, o jogo cai sozinho para outro driver da lista dele (3dfx ou SGI por software) na vez seguinte; o mod devolve o OpenGL padrão do sistema (`force_opengl`), de que as melhorias dependem. O jogo só desenha em OpenGL 1.1: não tem DirectDraw nem Direct3D.

## Requisitos

- *Pernalonga e Taz: O Furacão do Tempo* para PC, com um destes `bblit2.exe` originais:
  - versão brasileira (janeiro de 2001): 880 640 bytes, SHA-256 `64427e4a7c24ffeb00a43aed00749d77b2a1b09525fa6fdc9bf9a452950dd5c3`
  - versão internacional, *Bugs Bunny & Taz: Time Busters* (6 idiomas, novembro de 2000): 880 640 bytes, SHA-256 `63483ea5205b8982e384e0b1863624cb8df4fce1601d0cd74393e5b69ecf78c1`
  
  Com qualquer outro `bblit2.exe`, o mod fica desligado por padrão (só o proxy do DirectInput continua ativo). A linha `exe:` no começo do `bin\bblit2fix.log` diz qual versão foi reconhecida. Para testar uma variante não catalogada de forma experimental, defina `experimental_aob=1` em `[fix]`.
- O CD (ou a ISO montada): o jogo lê as fases e as falas do disco.
- Placa de vídeo com OpenGL. Antisserrilhado e efeitos pedem OpenGL 3.0 ou superior (qualquer placa ou vídeo integrado dos últimos ~12 anos); sem isso, o mod desliga só esses recursos. Testado: NVIDIA RTX 3080, driver 616.92.

**Até a versão 0.15.1, o mod foi pensado para rodar em qualquer PC.** A partir da 0.16, as novidades podem exigir mais da máquina e usar recursos modernos da placa de vídeo. A referência passa a ser o PC de testes (RTX 3080). Em PC mais fraco, desligue primeiro o efeito mais pesado — a iluminação com sombras 2048×2048 (`[lighting] enabled=0` no ini ou tecla **F7** no jogo) — e, se precisar, também `outline=0`, `volume=0`, `rim=0` e `bounce_light=0` em `[toon]` e `supersampling=1` em `[video]` (ou use a 0.15.1).

## Instalação

1. Instale o jogo normalmente (ou copie a pasta instalada para um lugar fora de `Arquivos de Programas`, como `C:\BBLIT2`).
2. Copie `dist/dinput.dll` e `dist/bblit2fix.ini` deste repositório para a pasta `bin` do jogo, ao lado de `bblit2.exe`.
3. Monte a ISO do jogo (duplo clique) ou coloque o CD.
4. Abra `bin\bblit2.exe`.
5. No menu Configuração → Vídeo do jogo, deixe o **Nível de Detalhes em Alto** e o **Brilho perto do meio da barra** (o padrão do jogo).

Para desinstalar, apague `dinput.dll` (e, se quiser, `bblit2fix.ini` e `bblit2fix.log`).

## Menus em HD prontos (opcional)

Para quem não quer gerar os menus com os scripts de [tools/hd_menu](tools/hd_menu/README.md), há um pacote pronto, separado do mod: **[bblit2-fix-menus-hd-v1.zip](https://drive.google.com/file/d/11FNg1RgHlmaGncGJDZw9yxJzWjEtDMpE/view?usp=sharing)** (40,6 MB). Ele traz a pasta `hd` com:

- os ícones, logos e fundos dos menus ampliados 4×;
- o menu principal, a Configuração, o Som, o Vídeo, os Controles e a tela de carregar em 16:9, com arte ilustrada;
- as letras novas da pausa, do inventário e das dicas (fonte Lilita One, licença OFL), com a fita do título e a cenoura no item escolhido.

Para instalar, extraia a pasta `hd` para a pasta `bin` do jogo, ao lado do `dinput.dll`. Precisa do mod 0.16 ou mais novo. Desde a **v0.24**, os pacotes 16:9 também reconhecem os 7 idiomas da edição internacional (`menu16x9`, `carregar16x9`, `som16x9`, `video16x9`, `controles16x9` e `config16x9` com 4 botões visíveis ou pacote com 5º botão `Language`), porém as imagens prontas do pacote vêm com os textos pintados em português e a tela de Configuração cai para os anéis 16:9 se o 5º botão `Language` estiver visível. Para voltar aos menus de antes, apague ou renomeie a pasta `hd`. O HUD com medalhões e as texturas do cenário não vêm no pacote.

As imagens do pacote foram feitas a partir da arte do próprio jogo, para uso com o jogo original. Por isso o pacote fica fora deste repositório.

## Configuração (`bblit2fix.ini`)

| Chave | Seção | Padrão | O que faz |
|---|---|---|---|
| `aspect` | `[video]` | 2 | 2 = widescreen Hor+, 1 = 4:3 com barras, 0 = esticado |
| `msaa` | `[video]` | 4 | Antisserrilhado das bordas: 0, 2, 4, 8 |
| `supersampling` | `[video]` | 2 | Renderização interna N× maior (1 = desligado, até 4) |
| `mipmaps` | `[video]` | 1 | Mipmaps nas texturas filtradas |
| `anisotropy` | `[video]` | 16 | Filtro anisotrópico |
| `fov` | `[video]` | 100 | Campo de visão 3D, % do original (75–140; >100 amplia a visão) |
| `draw_distance` | `[video]` | 400 | Distância de visão, % da original (50–800, ou `0` = máximo 64000) |
| `terrain_max_lod` | `[video]` | 1 | 1 = mantém a malha detalhada do terreno até o corte final (zero pop-in no chão) |
| `object_distance` | `[video]` | 200 | Distância em que itens e personagens aparecem, % da original (100–1000, ou `0` = ilimitado com triggers originais) |
| `lod_distance` | `[video]` | 400 | Distância até a troca pelos modelos simplificados, % da original (100–2000, ou `0` = sempre detalhe máximo) |
| `model_matrix_fix` | `[video]` | 1 | Corrige palmeiras, pedras que quebram e outros objetos com escala própria, achatados e virados em resolução alta; 0 = como o original |
| `double_sided_models` | `[video]` | 1 | Evita buracos transparentes em malhas abertas de personagens (como a boca do Taz); 0 = culling original |
| `scene_fade` | `[video]` | 1 | Cenas escurecem e clareiam em 1 s, como no PS1, e a fala termina inteira (0 = como o PC original) |
| `auto_quality` | `[video]` | 1 | Reduz o antisserrilhado se o PC não segurar 30 fps |
| `force_opengl` | `[video]` | 1 | Volta para o OpenGL padrão se o jogo tiver caído para outro driver (3dfx, SGI por software) |
| `background` | `[video]` | 1 | Continua rodando sem foco (0 = comportamento original) |
| `borderless` | `[video]` | 1 | 1 = tela cheia sem bordas, 0 = modo janela (também alternável ao vivo no Overlay) |
| `monitor` | `[video]` | 0 | 0 = monitor principal automático, 1–8 = índice do monitor de exibição |
| `native_res` | `[video]` | 1 | Grava no `config.pc` a resolução certa para o monitor |
| `vsync` | `[video]` | 1 | Sincronia vertical |
| `fps` | `[video]` | 0 | Quadros por segundo: 0 = taxa do monitor (de 60 a 240), 31 a 360 = esse valor, 30 = original (sem quadros intermediários) |
| `fps_jump` | `[video]` | 500 | Distância, em unidades do mundo, a partir da qual um movimento entre dois ticks conta como corte e não é interpolado |
| `hd_textures` | `[video]` | 1 | Fonte, HUD e desenhos da pausa em 4× (xBR) |
| `hd_scene` | `[video]` | 1 | Texturas do cenário remasterizadas de `hd\cena`, se existirem (Ctrl+F12 alterna com as originais) |
| `stable_brightness` | `[video]` | 1 | O Brilho do menu Vídeo fica onde você deixou (no original, ele sobe um pouco sozinho toda vez que a tela Vídeo abre; 0 = como o original) |
| `color_adjust_scene` | `[video]` | 1 | Ajuste de cor do menu Vídeo na cena 3D, pixel a pixel; 0 = nas paletas das texturas, como no original |
| `menu_fill` | `[video]` | 3 | Telas 2D: 3 = 16:9 com o fundo continuando até as bordas, 1 = laterais desfocadas, 2 = esticadas, 0 = barras pretas |
| `menu_hd` | `[video]` | 1 | Usa o pacote HD dos menus (pasta `hd`), se existir |
| `hud_hd` | `[video]` | 1 | HUD da fase: exporta as texturas para `hd\hud\fonte` e usa o pacote `hd\hud` (gerado pelo `make_pack.py`); 0 = xBR |
| `shadow` | `[hud]` | 45 | Sombra suave atrás do HUD, % de opacidade (0 = sem sombra) |
| `show_fps` | `[hud]` | 0 | Contador discreto de FPS, 1% pior e frametime no canto da tela |
| `hires_menu` | `[video]` | 1 | Textos dos menus 2D na resolução do monitor |
| `button_prompts` | `[pad]` | 2 | Dicas com o controle conectado: 2 = ícones do Xbox, 1 = nomes (A, B, LB…), 0 = teclas |
| `center_menus` | `[game]` | 1 | Centraliza os menus "nome ... valor" (Opções > Som etc.); 0 = posição original |
| `menu_navigation` | `[pad]` | 1 | Controle nos menus do início (direcional/analógico, A/Start, B volta) |
| `xinput` | `[pad]` | 1 | Controle XInput |
| `invert_camera_stick` | `[pad]` | 1 | Inverte o giro da câmera no analógico direito |
| `invert_camera_triggers` | `[pad]` | 1 | Inverte o giro da câmera em LT/RT |
| `analog_stick` | `[pad]` | 1 | Analógico esquerdo 360° nativo proporcional nas fases (0 = 8 direções) |
| `analog_deadzone` | `[pad]` | 15 | Zona morta radial do analógico 360°, % (0–50) |
| `analog_curve` | `[pad]` | 135 | Curva de resposta do analógico 360°, % (100 = linear, 135 = ajuste fino no início) |
| `rumble` | `[pad]` | 100 | Intensidade da vibração PS1 DualShock nos motores XInput, % (0–100) |
| `analog_camera` | `[pad]` | 1 | Câmera analógica proporcional no stick direito + mira twin-stick em 1ª pessoa (0 = giro digital) |
| `camera_deadzone` | `[pad]` | 15 | Zona morta do stick direito da câmera, % (0–50) |
| `camera_sensitivity` | `[pad]` | 110 | Sensibilidade da câmera e mira do stick direito, % (30–250) |
| `camera_curve` | `[pad]` | 140 | Curva de resposta do stick direito da câmera, % (100–250) |
| `camera_vertical` | `[pad]` | 1 | Ajuste vertical de altura da câmera em 3ª pessoa pelo stick direito Y |
| `invert_camera_y` | `[pad]` | 0 | Inverte o eixo vertical da câmera e da mira em 1ª pessoa |
| `deadzone` | `[pad]` | 30 | Zona morta do analógico esquerdo nos menus/fallback digital, % |
| `language` | `[game]` | -1 | -1 = o do registro, se o CD tiver as falas dele; senão pelas falas do CD. 0 = inglês … 5 = português |
| `enabled` | `[postfx]` | 1 | Liga os efeitos de imagem (0 desliga todos) |
| `bloom` | `[postfx]` | 25 | Brilho suave em volta das partes claras (0–100) |
| `bloom_threshold` | `[postfx]` | 70 | A partir de que claridade o bloom age (0–100) |
| `sharpen` | `[postfx]` | 40 | Nitidez adaptativa (CAS), 0–100 |
| `saturation` | `[postfx]` | 110 | Saturação das cores, % |
| `contrast` | `[postfx]` | 105 | Contraste, % |
| `vignette` | `[postfx]` | 20 | Cantos levemente escurecidos (0–100) |
| `brightness` | `[postfx]` | 100 | Brilho por gama, % (50–200): acima de 100 clareia os tons médios sem manchar as cores; abaixo escurece (contribuição de [LeLordWHO](https://github.com/LeLordWHO), PR #1) |
| `outline` / `outline_width` / `outline_strength` | `[toon]` | 1 / 2 / 85 | **Toon Outline**: traço de desenho animado nos personagens e objetos (liga, espessura em px, força %) |
| `volume` | `[toon]` | 60 | Volume nos personagens e objetos: luz de cima e da esquerda (0–100) |
| `rim` | `[toon]` | 30 | **Rim Light**: brilho na borda do lado da sombra (0–100) |
| `bounce_light` | `[toon]` | 40 | Luz rebatida: a cor de uma superfície tinge o que está perto (0–100; precisa de `[postfx] enabled=1`) |
| `enabled` | `[lighting]` | 1 | Liga a Iluminação Cartoon Moderna e o Shadow Map em espaço de mundo (**F7** alterna ao vivo) |
| `preset` | `[lighting]` | 0 | Perfil de luz: 0 = Auto por Era, 1 = Manual, 2 = Padrao, 3 = Templo, 4 = Arabe, 5 = Viking, 6 = Transilvania |
| `hide_blob_shadow` | `[lighting]` | 1 | 1 = oculta a sombra circular preta original do PS1 quando as sombras 3D reais estão ativas |
| `sun_azimuth` / `sun_elevation` | `[lighting]` | 225 / 48 | Direção fixa do sol no mundo: azimute (0–359°) e elevação acima do horizonte (10–85°) |
| `sun_strength` / `shadows` | `[lighting]` | 70 / 70 | Força da luz solar estilizada (0–100) e opacidade das sombras reais projetadas (0–100) |
| `shadow_resolution` / `shadow_radius` | `[lighting]` | 2048 / 1800 | Resolução do Shadow Map (1024, 2048 ou 4096) e raio em unidades do mundo (1000–6000) |
| `scenery_shadows` | `[lighting]` | 0 | 0 = só personagens, inimigos, itens e objetos projetam sombra; 1 = cenário também projeta |
| `specular` | `[lighting]` | 30 | Brilho especular suave sob a luz do sol (0–100) |
| `fog` / `fog_start` / `fog_end` | `[lighting]` | 35 / 2400 / 16000 | Neblina atmosférica adaptativa pela cor do céu (força 0–100, início e fim em unidades do mundo) |
| `gothic_fog_start` / `gothic_fog_end` / `gothic_fog_density` | `[lighting]` | 0 / 0 / 0 | Ajuste manual da neblina gótica da Transilvânia (0 = automático; densidade 1–100) |
| `experimental_aob` | `[fix]` | 0 | 1 = tenta ativar o mod por assinatura de bytes em versões desconhecidas do `bblit2.exe` (experimental) |
| `emissive_lights` | `[lighting]` | 65 | Luzes dinâmicas automáticas para tochas, chamas, portais e magias, até 8 em 3D (0–100) |
| `water_effects` / `gold_sheen` | `[lighting]` | 60 / 40 | Reflexos do céu e brilhos animados na água (0–100) e brilho suave no ouro (0–100) |
| `enabled` | `[pbr]` | 1 | Evolução PBR (v0.25): mapas `_n.bmp`/`_r.bmp` de `hd\cena`, gerados com `tools/hd_pbr/gerar_pbr.py` |
| `normal_strength` / `roughness_scale` / `ao_strength` | `[pbr]` | 75 / 100 / 55 | Força do relevo (0–150%), escala da rugosidade (50–200%) e AO de fendas (0–100%) |
| `skybox_hd` / `water_ssr` | `[pbr]` | 100 / 75 | Céu HD pintado por Era (`hd\sky\<era>.bmp` opcional) e reflexo SSR na água (0–100%) |

**Select (Back) + Start** (controle) ou **Insert** / **F1** (teclado) abrem e fecham o menu overlay ao vivo (57 opções). **F6** alterna o Modo Foto (oculta o HUD para capturas). **F7** alterna a iluminação cartoon moderna ao vivo. **F12** salva uma captura da tela do jogo, na resolução do monitor e sem perdas, em `bin\capturas\`. **Ctrl+F12** alterna o cenário entre as texturas remasterizadas (`hd\cena`) e as originais.

Com `debug=1` (seção `[fix]`), algumas teclas ajudam a comparar: **Shift+F7** alterna vistas de diagnóstico da iluminação (luz, shadow map e normais), **F9** passa pelas combinações de alcance dos objetos e LOD do mod e originais, **Shift+F9** alterna presets de FOV ao vivo, **F10** liga/desliga o analógico 360° nativo, **Shift+F10** alterna a câmera analógica proporcional do stick direito, **F11** liga e desliga os efeitos de imagem e o contorno, **Shift+F11** mostra cada efeito separado (máscara do contorno, profundidade e luz rebatida), **Ctrl+F11** alterna a luz rebatida entre o valor do ini, desligada e o dobro, **F2** pinta o que não está sendo interpolado (por cor, conforme o motivo), **F3** desliga os quadros intermediários (volta aos 30 do jogo, para comparar) e **F8** finge que o controle foi desconectado/conectado (para testar as dicas). Com `debug=1`, o F12 também grava uma cópia pequena em `capturas\ultima.bmp`; e o log registra os erros do OpenGL com o texto do driver e o trecho do mod em que apareceram. O log de fps traz também o "1% pior" (fps médio do 1% de quadros mais lentos). Com `debug=1`, as teclas Esc, Enter, setas, F4, Q, W, E, R, A, S, D e F apertadas no Windows também chegam ao jogo (para testar a distância, por acesso remoto). `dump_textures=1` grava as texturas carregadas em `texdump.bin`, com a assinatura usada pela lista HD; uma lista extra pode ir em `bin\bblit2fix_hd.txt` (uma assinatura hexadecimal por linha).

## Limitações conhecidas

- Com `fps` acima de 30, a imagem fica 1 tick (~33 ms) atrás do jogo. A lógica continua a 30 Hz: animações que o próprio jogo só avança a cada 2 ticks continuam no mesmo ritmo. Os 60 fps só foram testados num PC com monitor de 144 Hz: se em outra máquina algo travar ou tremer, `fps=30` no ini volta ao comportamento original.
- Ao girar a câmera rápido, objetos 3D que entram pela borda da tela são reprojetados de forma atômica em espaço de mundo da câmera atual para a anterior (desde a v0.24), eliminando o pulo de 1 tick em objetos parados ou lentos sem alterar o teste de tela nem os gatilhos originais do motor.
- Na tela dividida (2 jogadores), os quadros intermediários não são interpolados.
- O ajuste de cor do menu Vídeo do jogo (matiz, saturação e brilho) vale para a cena 3D (`[video] color_adjust_scene=1`): o HUD e os menus ficam com as cores originais. Com `color_adjust_scene=0` ele volta para as paletas das texturas, como no original (e, com o Brilho alto, a peça dos olhos da Vovó e do Piu-Piu volta a sair mais clara que a cabeça).
- DLSS e ray tracing não se aplicam: o jogo usa OpenGL 1.x e projeta a geometria na CPU, como o PlayStation; a placa só recebe triângulos 2D, sem vetores de movimento nem profundidade.
- Objetos muito distantes ainda obedecem ao limite de ativação do motor (`object_distance`, `100–1000` ou `0` = ilimitado mantendo os gatilhos no alcance original).
- Foram mapeadas a versão brasileira e a internacional do `bblit2.exe`. Desde a v0.24, o reconhecimento dos menus 16:9 funciona nos 7 idiomas da versão internacional (`menu16x9`, `carregar16x9`, `som16x9`, `video16x9`, `controles16x9`, além de `config16x9` quando há 4 botões visíveis ou em pacotes personalizados de 5 botões com `Language`); no pacote pronto v1, a arte dos menus ilustrados permanece com textos pintados em português (e a Configuração usa o fundo 16:9 de anéis se o 5º botão `Language` aparecer). Os demais pacotes opcionais (HUD com medalhões, letras novas e texturas do cenário) continuam voltados à brasileira.
- Com dois discos do jogo nos drives ao mesmo tempo, o jogo usa o primeiro drive (pela letra) que tiver os arquivos dele, mesmo que seja o da outra versão. Deixe só o disco da versão que vai jogar.
- O "Brilho" do menu Vídeo do jogo realça só as cores das texturas. Acima do meio da barra, o jogo deixava cores claras "darem a volta" e virarem manchas escuras; desde a 0.14 o mod segura essas cores no máximo. Para cores mais vivas, `saturation`/`contrast` em `[postfx]` valem para a imagem inteira.

### Fase sem som, com texturas brancas ou que trava

Se uma fase entra sem nenhum som (música, efeitos e vozes somem até fechar o jogo), com manchas brancas no chão, nas sombras e no HUD, ou trava num diálogo, mesmo sem o mod, o problema costuma ser a cópia do disco: uma imagem feita de um CD riscado traz os setores ilegíveis preenchidos com zeros, e o jogo não confere os dados. Ao encontrar um efeito sonoro estragado, o jogo desliga todo o áudio.

- `python tools/disco/verificar_disco.py H:\` (a letra do disco, ou a pasta do jogo; precisa do Python 3.6 ou mais novo) lista os arquivos danificados, e também os que nem podem ser lidos, como acontece no próprio CD riscado. No cmd, não termine um caminho entre aspas com barra (`"C:\Jogos\"` vira outro caminho).
- O jogo procura cada fase em `BZE` ao lado da pasta `bin` (por exemplo `C:\BBLIT2\BZE\AZQ02.bze`) antes do disco: copie para lá a fase de uma cópia íntegra. As músicas ficam na pasta `track` do jogo; para uma fala danificada (pasta `SPEECH`), use outra cópia do disco.
- Uma fase da edição europeia (novembro de 2000) funciona na brasileira; ela só não tem três texturas pequenas e pequenas revisões de texto que a brasileira ganhou depois.
- Com `debug=1`, o log mostra as mensagens do próprio jogo, como `L'entete du son n'est pas de type AIFF` e `Sound will be disable`.

## Como funciona (resumo técnico)

- O jogo importa `DINPUT.dll`, que não é uma "KnownDLL": o Windows carrega o `dinput.dll` da pasta do jogo, que repassa as chamadas para o `dinput.dll` do sistema e, ao carregar, instala os ganchos.
- Ganchos de IAT (`GetProcAddress`, `ChangeDisplaySettingsA`, `EnumDisplaySettingsA`, `GetDeviceCaps`, `CreateWindowExA`, funções GDI…) e da tabela de funções OpenGL que o jogo monta via `GetProcAddress`.
- Widescreen: a função de tela do motor (`0x405ef0`, chamada com a base 512×240 do PlayStation) roda com uma largura 4:3, o que mantém as escalas, e depois os limites de tela e de recorte recebem a largura real.
- Distância de visão: `0x409840(a, b)` define o corte de profundidade de cada parte do cenário conforme o Nível de Detalhes.
- Controle: gancho no `IDirectInputDevice::GetDeviceState` do teclado (vtable) somando as teclas do controle (códigos DIK lidos do `config.pc`).
- Antisserrilhado: o jogo desenha num framebuffer multisample (FBO) separado, que é resolvido e reduzido na troca de quadros, sem mexer no formato de pixel da janela (que o jogo recusa).
- Pós-processamento: a imagem resolvida vira textura e passa por shaders GLSL (redução do supersampling, bloom em 1/4 da tela com desfoque gaussiano separável, e um passe final com CAS, cor e vinheta).
- Objetos: a lista de visão (`0x45eee0`) desliga cada objeto além do alcance `+0x76` medido da câmera (`0x45f36b`) e troca os modelos por LOD conforme `+0x121`/`+0x122` × 256 (`0x45f3f2`). Os dois ganchos multiplicam essas distâncias; no widescreen, os três testes de frustum recebem o x corrigido para a tela larga. Os objetos de lógica (categoria `+0x31` = `0x10`: gatilhos e pontos, sem modelo) ficam com o alcance original: ligados de longe, eles puxavam o Piu-Piu para pontos distantes. Quem fica fora do alcance "dorme" por (distância − alcance), contados conforme o jogador anda (`+0x50`).
- 60 fps: com `fps` acima de 30, cada comando de desenho do tick é gravado (argumentos crus, antes das camadas do mod). Na espera do jogo (`0x415700`, que gira o QPC até o próximo tick), o mod desenha os quadros intermediários repetindo o instantâneo com cada vértice interpolado entre o tick anterior (A) e o último (B). Os vértices vêm de um pool de registros de 16 bytes {X, Y, z, visível} que o jogo preenche na CPU; o endereço muda de um tick para o outro, então cada posição do pool ganha uma chave de quem a escreveu: bloco do cenário (`0x405470`), peça de malha (`0x406d90`/`0x406df0`, pelo nó da peça) ou primitiva 2D (ponteiros do renderizador, pelo local da chamada), com a ocorrência no quadro e o índice. A interpolação é feita no espaço de vista, (X·z, Y·z, z), e o q da textura é refeito do z novo. Salto (distância de vista / K > 0,5·|z| + `fps_jump`, regra do Remaster), ponto sem par ou objeto novo saem como em B. O jogo só transforma o cenário que a câmera do tick vê (`0x409950`); durante a árvore de salas os limites de tela são alargados (1,75× na largura, 1,5× na altura), para os quadros intermediários terem o que fica logo fora da tela.
- 60 fps, cenário: um bloco com um ponto "saltado" (distância no espaço de vista acima de 0,5·|z| + `fps_jump`) sairia inteiro como em B; no cenário (parado no mundo) o salto vem do giro da câmera, então o bloco continua interpolado, a não ser que a câmera do tick (copiada na árvore de salas, `0x639e60`/`0x639ea0`) gire mais de 25° ou ande mais de 3000 unidades (`ip_cam_cut`).
- HUD em HD: o HUD 2D é desenhado em `glOrtho` com `glBegin(GL_TRIANGLES)`, dois triângulos por sprite. As texturas do HUD (lista por assinatura do desenho) são exportadas em BMP 32 bits (linha 0 da textura = primeira do arquivo) com o hash exato das cores em `.txt`; o `bin\hd\hud\<assinatura>.bmp` de 4× entra no lugar do xBR. No script, o contorno das silhuetas passa pelo meio das arestas dos pixels (marching squares), degraus rasos viram retas (Douglas-Peucker) e as quinas são arredondadas com raio limitado (Chaikin); o contorno branco é o preto alargado com largura igual.
- Sombra do HUD: o `glBegin`..`glEnd` de cada sprite do HUD é guardado em vez de ir ao OpenGL; sem o `glBegin` real, as chamadas de cor e coordenada do jogo só mudam o valor corrente, que é lido em cada vértice. No `glEnd`, o mod desenha a sombra (alfa da versão HD desfocado com sigma por eixo, porque os sprites são esticados de forma diferente em x e y) e repete o desenho do jogo igual. O estado do OpenGL é salvo com `glPushAttrib`.
- Matriz dos modelos: a câmera (`0x639e60`) já traz a escala de tela, que cresce com a resolução. Objetos embaixo de um nó com escala própria (palmeiras, pedras que quebram: 2×) passam de 8,0 no produto câmera × nó, e `MulMatrix0` (`0x4048b0`) guarda cada termo em short 4.12: o valor dá a volta (−11,3 vira +4,7). As posições dos nós são de 32 bits e ficam certas, mas a malha de cada nó sai virada e achatada, e os vértices divididos entre dois nós (média dos dois, `0x408d00` com o bit `0x8000`) caem perto da base. O invólucro de `0x405820` refaz o produto em 64 bits e, se algum termo deu a volta (e os outros batem com o do jogo), a conversão para float (`0x404c30`) recebe a rotação certa.
- HUD: `0x404d40` posiciona os modelos 3D presos à tela em x × largura / 512; no widescreen essa conta passa a usar a largura 4:3.
- Versão internacional: o `tools/versoes/mapa_enderecos.py` alinha o código das duas versões (99% das instruções iguais, fora os endereços absolutos) e gera `src/addr_int.h`, com os trechos de código e de dados e o deslocamento de cada um. Na versão internacional, cada endereço do mod passa por `GA()`, e os testes de bytes antes de cada gancho comparam o código pela tradução (`addr_code_match`).
- `config.pc`: gancho logo após a leitura (`0x415e10`) para ajustar resolução e renderizador na memória; o jogo grava o arquivo sozinho em seguida.
- Texturas HD: no `glTexImage2D` (e no `glTexSubImage2D` que preenche a textura inteira), cada textura recebe uma assinatura do desenho: alfa e número de cada cor na ordem em que aparece, sem as cores em si. O ajuste de cor do menu Vídeo (matiz/brilho/saturação aplicados às paletas em `0x407d30`) muda as cores, mas não o desenho; um gancho nessa função impede que duas cores diferentes virem uma só. As que estão na lista são ampliadas em 4× por xBR (regras do Hyllian, implementação própria) e enviadas no lugar; atualizações parciais seguintes vão na posição ×4. Os nomes de textura são esquecidos ao serem apagados ou reenviados, e cada pedaço confere o tamanho real da textura.
- Botões do Xbox: o texto do jogo pede o caractere da tecla na operação `0x14` (`0x467667`); com o controle conectado, o mod devolve o caractere de um símbolo do PlayStation que existe na fonte e não é usado no PC (✕ □ △ ○ em `0xac`–`0xaf`, R1 `0x10`, L1 `0x12`; tabela de glifos em `0x4cf270`), e a textura desse símbolo é trocada por um ícone desenhado na hora, redondo no quadro em que o jogo desenha aquele glifo. Enter e Esc têm as duas versões guardadas e trocam ao conectar/desconectar. A dica do F4 ("menu anterior") é escrita a cada quadro; enquanto ela está na tela, o B também manda F4.
- Textos do jogo: cada mensagem é uma sequência de operações (byte da operação, tamanho de 2 bytes, dados): `0x07`/`0x08`/`0x09` = x alinhado à esquerda/centro/direita, `0x04` = y, `0x0a` = texto, `0x18` = fim. O mod lê cada mensagem na entrada da função de texto (`0x466ce0`) e, nos menus com nome à direita e valor à esquerda na mesma linha, soma o mesmo deslocamento aos x para centralizar o bloco.
- Controle nos menus do início: cada tela é uma lista de painéis (`[0x639324 + 36 × menu]`, encadeados em `+0x18`) com itens de tipo, retângulo (640×480) e estado; o mod escolhe o vizinho na direção apertada, põe o cursor no centro dele (o jogo realça como faria com o mouse) e manda o clique. As linhas da lista de jogos salvos têm 22 pixels.
- Menus 2D: as chamadas GDI do menu são desenhadas numa tela virtual na resolução do monitor (fontes escaladas, recorte do `BeginPaint` respeitado) e copiadas para a janela. Cada bitmap 640×480 que o jogo carrega (`LoadImageA`) é medido na hora: um modelo de anéis elípticos (centro e achatamento por busca, com uma segunda passada que ignora painéis e ícones desenhados na própria imagem; cor de cada raio pela mediana; período dos anéis por autocorrelação para ir além do último raio medido) ou cor lisa. Com isso o mod monta uma imagem do tamanho da janela (o bitmap ampliado no meio e os anéis continuando nas laterais) e, quando o jogo desenha o fundo, copia dessa imagem: a tela 16:9 sai inteira de uma vez. Ficam prontas no máximo 3 dessas imagens e elas são liberadas durante as fases. Fundos que não são reconhecidos ficam com as laterais desfocadas. Com o pacote HD, o meio vem da imagem 4× (`hd\<nome>.bmp`), o perfil dos anéis das laterais é medido de novo nela (faixas 4× mais finas, para as bordas ficarem tão nítidas quanto o meio), e `hd\1x\<nome>.bmp` substitui a imagem original na medição e nos ícones. Os ícones do jogo trazem um pedaço do fundo desenhado junto: o mod compara o ícone com o fundo na posição em que ele é desenhado e, onde é só fundo, usa a imagem pronta.

## Compilação

Precisa do MinGW-w64 para i686:

```sh
# Ubuntu/Debian: sudo apt install gcc-mingw-w64-i686
./build.sh        # gera build/dinput.dll
```

A `dinput.dll` pronta de cada versão fica em `dist/`.

## Licença

MIT, ver `LICENSE`. *Pernalonga*, *Taz* e *Looney Tunes* são marcas da Warner Bros.; o jogo é da Infogrames/Behaviour Interactive. Este repositório não contém nenhum arquivo do jogo: você precisa ter o seu.
