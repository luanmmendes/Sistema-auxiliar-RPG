#ifndef MONSTRO_H
#define MONSTRO_H

#define MAX_CLIMAS 5
#define MAX_TERRENOS 8
#define MAX_MOVIMENTOS 4
#define MAX_ATAQUES 6
#define MAX_ESPECIAIS 6

enum Frequencia {
    MUITO_RARO,
    RARO,
    INCOMUM,
    COMUM,
    MUITO_COMUM
};
typedef enum Frequencia Frequencia;

enum Clima {
    CLIMA_QUALQUER,
    TEMPERADO,
    TROPICAL,
    FRIO,
    ARIDO
};
typedef enum Clima Clima;

enum Terreno {
    CAVERNA,
    RUINAS,
    FLORESTA,
    MONTANHA,
    PLANICIE,
    DESERTO,
    URBANO,
    PANTANO
};
typedef enum Terreno Terreno;

enum Atividade {
    DIURNO,
    NOTURNO,
    QUALQUER_HORARIO
};
typedef enum Atividade Atividade;

enum Dieta {
    CARNIVORO,
    HERBIVORO,
    ONIVORO,
    PARASITA,
    NAO_SE_ALIMENTA
};
typedef enum Dieta Dieta;

enum EixoOrdem {
    LEAL,
    NEUTRO_ORDEM,
    CAOTICO
};
typedef enum EixoOrdem EixoOrdem;

enum EixoMoral {
    BOM,
    NEUTRO_MORAL,
    MAU
};
typedef enum EixoMoral EixoMoral;

enum TipoMovimento {
    TERRESTRE,
    VOO,
    NATACAO,
    ESCAVACAO
};
typedef enum TipoMovimento TipoMovimento;

enum Manobrabilidade {
    MANOB_NENHUMA,
    MANOB_A,
    MANOB_B,
    MANOB_C,
    MANOB_D,
    MANOB_E
};
typedef enum Manobrabilidade Manobrabilidade;

enum TipoEspecial {
    ESP_NENHUM,
    ESP_ARMADILHA,
    ESP_FURIA,
    ESP_FORMACAO,
    ESP_RASTREAR,
    ESP_EMBOSCADA,
    ESP_DERRUBAR,
    ESP_ABRACO,
    ESP_INVESTIDA,
    ESP_AGARRAR,
    ESP_VENENO,
    ESP_TEIA,
    ESP_ECOLOCALIZACAO,
    ESP_DOENCA,
    ESP_LINGUA,
    ESP_MERGULHO,
    ESP_CANTO,
    ESP_DRENAR_SANGUE,
    ESP_PARALISIA,
    ESP_DRENO_NIVEL,
    ESP_DRENAR_FORCA,
    ESP_MEDO,
    ESP_ARREMESSAR_PEDRA,
    ESP_ORIENTACAO,
    ESP_ARQUEARIA,
    ESP_MUSICA,
    ESP_ENCANTO,
    ESP_PASSO_ARBOREO,
    ESP_INVISIBILIDADE,
    ESP_ILUSAO,
    ESP_ODOR,
    ESP_CANTO_ABISSAL,
    ESP_INCENDIAR,
    ESP_ENVOLVER,
    ESP_TREMOR,
    ESP_REDEMOINHO,
    ESP_CORROSAO,
    ESP_DISSOLVER,
    ESP_PETRIFICACAO,
    ESP_SOPRO,
    ESP_MAGIA,
    ESP_TENACIDADE,
    ESP_CAMUFLAGEM,
    ESP_ESCALADA,
    ESP_CARAPACA,
    ESP_VISAO_AGUCADA,
    ESP_IMUNIDADE,
    ESP_IMATERIAL,
    ESP_REGENERACAO,
    ESP_RESISTENCIA_MAGICA,
    ESP_RESPIRACAO_AQUATICA,
    ESP_PELE_PEDRA,
    ESP_TRANSPARENTE
};
typedef enum TipoEspecial TipoEspecial;

enum Tamanho {
    TAM_PEQUENO,
    TAM_MEDIO,
    TAM_GRANDE,
    TAM_ENORME,
    TAM_GIGANTESCO
};
typedef enum Tamanho Tamanho;

typedef struct {
    int quantidade;
    int faces;
    int modificador;
} Dado;

typedef struct {
    TipoMovimento tipo;
    int deslocamento;
    Manobrabilidade manobrabilidade;
} Movimento;

typedef struct {
    char nome[40];
    Dado dano;
} Ataque;

typedef struct {
    TipoEspecial tipo;
    int valor;
    char descricao[120];
} HabilidadeEspecial;

typedef struct {
    EixoOrdem ordem;
    EixoMoral moral;
} Tendencia;

typedef struct {
    int poderBase;
    int modDia;
    int modNoite;
    int modTerreno[MAX_TERRENOS];
    int terrenoModAtivo[MAX_TERRENOS];
    int bonusPorAdicional;
    int limiteGrupoGrande;
    int bonusGrupoGrande;
} PoderEncontro;

typedef struct {
    int id;
    char nome[50];
    char descricao[500];
    char descricaoCombate[500];
    char habitatSociedade[500];
    char descricaoEcologia[500];

    Frequencia frequencia;
    Dado numeroEncontrado;
    int minimoCovil, maximoCovil;

    Clima climas[MAX_CLIMAS];
    int quantidadeClimas;
    Terreno terrenos[MAX_TERRENOS];
    int quantidadeTerrenos;

    char organizacao[40];
    Atividade atividade;
    Dieta dieta;
    int inteligencia;
    char tesouro[80];
    Tendencia tendencia;

    int classeArmadura;
    Movimento movimentos[MAX_MOVIMENTOS];
    int quantidadeMovimentos;
    Dado dadosVida;
    int thac0;

    Ataque ataques[MAX_ATAQUES];
    int quantidadeAtaques;
    HabilidadeEspecial ataquesEspeciais[MAX_ESPECIAIS];
    int quantidadeAtaquesEspeciais;
    HabilidadeEspecial defesasEspeciais[MAX_ESPECIAIS];
    int quantidadeDefesasEspeciais;

    int resistenciaMagia;
    Tamanho tamanho;
    float alturaMinima, alturaMaxima;
    int moral;
    char classificacaoMoral[30];

    int valorXP;
    PoderEncontro poder;
} Monstro;

int converteTextoDado(const char *texto, Dado *dado);
void dadoParaTexto(Dado dado, char *destino, int tamanho);
int validaDado(Dado dado);
int validaMonstro(const Monstro *m);
void exibeMonstro(const Monstro *m);

int converteTextoFrequencia(const char *texto, Frequencia *out);
const char *frequenciaParaTexto(Frequencia f);

int converteTextoClima(const char *texto, Clima *out);
const char *climaParaTexto(Clima c);

int converteTextoTerreno(const char *texto, Terreno *out);
const char *terrenoParaTexto(Terreno t);

int converteTextoAtividade(const char *texto, Atividade *out);
const char *atividadeParaTexto(Atividade a);

int converteTextoDieta(const char *texto, Dieta *out);
const char *dietaParaTexto(Dieta d);

int converteTextoOrdem(const char *texto, EixoOrdem *out);
const char *ordemParaTexto(EixoOrdem o);

int converteTextoMoral(const char *texto, EixoMoral *out);
const char *moralParaTexto(EixoMoral m);

int converteTextoTipoMovimento(const char *texto, TipoMovimento *out);
const char *tipoMovimentoParaTexto(TipoMovimento tm);

int converteTextoManobrabilidade(const char *texto, Manobrabilidade *out);
const char *manobrabilidadeParaTexto(Manobrabilidade mb);

int converteTextoTipoEspecial(const char *texto, TipoEspecial *out);
const char *tipoEspecialParaTexto(TipoEspecial te);

int converteTextoTamanho(const char *texto, Tamanho *out);
const char *tamanhoParaTexto(Tamanho t);

#endif
