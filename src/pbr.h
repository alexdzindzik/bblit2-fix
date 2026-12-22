// Evolução PBR (Projeto 1, v0.25): índice de mapas _n.bmp/_r.bmp, cálculo de base tangente (TBN)
// por triângulo e referência matemática do sombreamento PBR-Cartoon. Puro C11 (sem Windows/OpenGL).
#ifndef PBR_H
#define PBR_H

enum {
    PBR_MAP_NONE = 0,
    PBR_MAP_NORM = 1, // <hash>_n.bmp (normal map em espaço tangente OpenGL)
    PBR_MAP_MAT  = 2  // <hash>_r.bmp (R=roughness, G=metallic, B=AO)
};

#define PBR_BIT_N 1u
#define PBR_BIT_R 2u

typedef struct {
    unsigned long long sig;
    unsigned char mask; // PBR_BIT_N | PBR_BIT_R
} PBR_ENT;

typedef struct {
    PBR_ENT *v;
    int n, cap;
} PBR_IDX;

// Extrai assinatura de 16 dígitos hex e tipo (_n.bmp ou _r.bmp, sem diferenciar caixa).
// Devolve 1 se válido (sig != 0), 0 caso contrário.
int pbr_sig_from_name(const char *name, unsigned long long *sig, int *kind);

// Adiciona uma entrada (assinatura + bit PBR_BIT_N/PBR_BIT_R) ao índice dinâmico. Devolve 1 em sucesso.
int pbr_idx_add(PBR_IDX *x, unsigned long long sig, unsigned char bit);

// Ordena o índice por assinatura e funde entradas duplicadas combinando suas máscaras de bits.
void pbr_idx_sort(PBR_IDX *x);

// Busca binária no índice ordenado; devolve a máscara (PBR_BIT_N | PBR_BIT_R) ou 0 se ausente.
unsigned char pbr_idx_mask(const PBR_IDX *x, unsigned long long sig);

// Libera a memória alocada pelo índice.
void pbr_idx_free(PBR_IDX *x);

// Converte coordenada projetiva (s, t, q) em UV real (s/q, t/q) com proteção contra q ~ 0.
void pbr_unproject_uv(const float tc[3], float out_uv[2]);

// Calcula a base tangente ortonormal (T, B, N) e lateralidade (handedness +1/-1) em espaço de vista
// para um triângulo com posições (p0, p1, p2) e UVs (uv0, uv1, uv2). Devolve 0 se área degenerada.
int pbr_tri_tbn(const float p0[3], const float p1[3], const float p2[3],
                const float uv0[2], const float uv1[2], const float uv2[2],
                float out_t[3], float out_b[3], float out_n[3], float *out_hand);

// Referência pura do sombreamento PBR-Cartoon aplicado em light_fs_scene:
// delta estilizado de relevo (Np vs Nf), AO de fendas e especular Blinn-Phong limitado pela rugosidade.
void pbr_shade_ref(const float albedo[3], const float Np[3], const float Nf[3],
                   const float V[3], const float L[3], const float sun_col[3],
                   float rough, float metal, float ao, float sm_vis,
                   float nstr, float rscale, float aostr, float out[3]);

// Paleta do Skybox HD pintado por Era (valores em [0, 1]).
typedef struct {
    int enabled;        // 0 para interiores (ex.: Templo Asteca)
    int night;          // 1 para atmosfera noturna com lua e estrelas (Transilvânia)
    float zenith[3];    // cor do zênite
    float horizon[3];   // cor do horizonte
    float cloud_lit[3]; // nuvens iluminadas pelo sol/lua
    float cloud_sh[3];  // sombra suave das nuvens
    float cloud_amt;    // cobertura de nuvens [0..1]
} PBR_SKY_PAL;

// Devolve a paleta de skybox para o índice de Era (LIGHT_ERA_*). Valores inválidos usam Granwich/Padrão.
void pbr_sky_palette(int era, PBR_SKY_PAL *out);

#endif
