#include "monstro.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int codigo;
    const char *texto;
} MapaEnum;

static const MapaEnum TABELA_FREQUENCIA[] = {
    {MUITO_RARO, "MUITO_RARO"},
    {RARO, "RARO"},
    {INCOMUM, "INCOMUM"},
    {COMUM, "COMUM"},
    {MUITO_COMUM, "MUITO_COMUM"}
};

static const MapaEnum TABELA_CLIMA[] = {
    {CLIMA_QUALQUER, "QUALQUER"},
    {TEMPERADO, "TEMPERADO"},
    {TROPICAL, "TROPICAL"},
    {FRIO, "FRIO"},
    {ARIDO, "ARIDO"}
};

static const MapaEnum TABELA_TERRENO[] = {
    {CAVERNA, "CAVERNA"},
    {RUINAS, "RUINAS"},
    {FLORESTA, "FLORESTA"},
    {MONTANHA, "MONTANHA"},
    {PLANICIE, "PLANICIE"},
    {DESERTO, "DESERTO"},
    {URBANO, "URBANO"},
    {PANTANO, "PANTANO"}
};

static const MapaEnum TABELA_ATIVIDADE[] = {
    {DIURNO, "DIURNO"},
    {NOTURNO, "NOTURNO"},
    {QUALQUER_HORARIO, "QUALQUER_HORARIO"}
};

static const MapaEnum TABELA_DIETA[] = {
    {CARNIVORO, "CARNIVORO"},
    {HERBIVORO, "HERBIVORO"},
    {ONIVORO, "ONIVORO"},
    {PARASITA, "PARASITA"},
    {NAO_SE_ALIMENTA, "NAO_SE_ALIMENTA"}
};

static const MapaEnum TABELA_ORDEM[] = {
    {LEAL, "LEAL"},
    {NEUTRO_ORDEM, "NEUTRO_ORDEM"},
    {CAOTICO, "CAOTICO"}
};

static const MapaEnum TABELA_MORAL[] = {
    {BOM, "BOM"},
    {NEUTRO_MORAL, "NEUTRO_MORAL"},
    {MAU, "MAU"}
};

static const MapaEnum TABELA_MOVIMENTO[] = {
    {TERRESTRE, "TERRESTRE"},
    {VOO, "VOO"},
    {NATACAO, "NATACAO"},
    {ESCAVACAO, "ESCAVACAO"}
};

static const MapaEnum TABELA_MANOBRABILIDADE[] = {
    {MANOB_NENHUMA, "NENHUMA"},
    {MANOB_A, "A"},
    {MANOB_B, "B"},
    {MANOB_C, "C"},
    {MANOB_D, "D"},
    {MANOB_E, "E"}
};

static const MapaEnum TABELA_TAMANHO[] = {
    {TAM_PEQUENO, "PEQUENO"},
    {TAM_MEDIO, "MEDIO"},
    {TAM_GRANDE, "GRANDE"},
    {TAM_ENORME, "ENORME"},
    {TAM_GIGANTESCO, "GIGANTESCO"}
};

static const MapaEnum TABELA_ESPECIAL[] = {
    {ESP_NENHUM, "NENHUM"},
    {ESP_ARMADILHA, "ARMADILHA"},
    {ESP_FURIA, "FURIA"},
    {ESP_FORMACAO, "FORMACAO"},
    {ESP_RASTREAR, "RASTREAR"},
    {ESP_EMBOSCADA, "EMBOSCADA"},
    {ESP_DERRUBAR, "DERRUBAR"},
    {ESP_ABRACO, "ABRACO"},
    {ESP_INVESTIDA, "INVESTIDA"},
    {ESP_AGARRAR, "AGARRAR"},
    {ESP_VENENO, "VENENO"},
    {ESP_TEIA, "TEIA"},
    {ESP_ECOLOCALIZACAO, "ECOLOCALIZACAO"},
    {ESP_DOENCA, "DOENCA"},
    {ESP_LINGUA, "LINGUA"},
    {ESP_MERGULHO, "MERGULHO"},
    {ESP_CANTO, "CANTO"},
    {ESP_DRENAR_SANGUE, "DRENAR_SANGUE"},
    {ESP_PARALISIA, "PARALISIA"},
    {ESP_DRENO_NIVEL, "DRENO_NIVEL"},
    {ESP_DRENAR_FORCA, "DRENAR_FORCA"},
    {ESP_MEDO, "MEDO"},
    {ESP_ARREMESSAR_PEDRA, "ARREMESSAR_PEDRA"},
    {ESP_ORIENTACAO, "ORIENTACAO"},
    {ESP_ARQUEARIA, "ARQUEARIA"},
    {ESP_MUSICA, "MUSICA"},
    {ESP_ENCANTO, "ENCANTO"},
    {ESP_PASSO_ARBOREO, "PASSO_ARBOREO"},
    {ESP_INVISIBILIDADE, "INVISIBILIDADE"},
    {ESP_ILUSAO, "ILUSAO"},
    {ESP_ODOR, "ODOR"},
    {ESP_CANTO_ABISSAL, "CANTO_ABISSAL"},
    {ESP_INCENDIAR, "INCENDIAR"},
    {ESP_ENVOLVER, "ENVOLVER"},
    {ESP_TREMOR, "TREMOR"},
    {ESP_REDEMOINHO, "REDEMOINHO"},
    {ESP_CORROSAO, "CORROSAO"},
    {ESP_DISSOLVER, "DISSOLVER"},
    {ESP_PETRIFICACAO, "PETRIFICACAO"},
    {ESP_SOPRO, "SOPRO"},
    {ESP_MAGIA, "MAGIA"},
    {ESP_TENACIDADE, "TENACIDADE"},
    {ESP_CAMUFLAGEM, "CAMUFLAGEM"},
    {ESP_ESCALADA, "ESCALADA"},
    {ESP_CARAPACA, "CARAPACA"},
    {ESP_VISAO_AGUCADA, "VISAO_AGUCADA"},
    {ESP_IMUNIDADE, "IMUNIDADE"},
    {ESP_IMATERIAL, "IMATERIAL"},
    {ESP_REGENERACAO, "REGENERACAO"},
    {ESP_RESISTENCIA_MAGICA, "RESISTENCIA_MAGICA"},
    {ESP_RESPIRACAO_AQUATICA, "RESPIRACAO_AQUATICA"},
    {ESP_PELE_PEDRA, "PELE_PEDRA"},
    {ESP_TRANSPARENTE, "TRANSPARENTE"}
};

static int buscaCodigoPorTexto(const MapaEnum *tabela, int tamanho, const char *texto, int *out) {
    if (texto == NULL || out == NULL) return 0;
    for (int i = 0; i < tamanho; i++) {
        if (strcmp(tabela[i].texto, texto) == 0) {
            *out = tabela[i].codigo;
            return 1;
        }
    }
    return 0;
}

static const char *buscaTextoPorCodigo(const MapaEnum *tabela, int tamanho, int codigo) {
    for (int i = 0; i < tamanho; i++) {
        if (tabela[i].codigo == codigo) {
            return tabela[i].texto;
        }
    }
    return "DESCONHECIDO";
}

int converteTextoFrequencia(const char *texto, Frequencia *out) {
    int c;
    if (buscaCodigoPorTexto(TABELA_FREQUENCIA, (int)(sizeof(TABELA_FREQUENCIA) / sizeof(TABELA_FREQUENCIA[0])), texto, &c)) {
        *out = (Frequencia)c;
        return 1;
    }
    return 0;
}
const char *frequenciaParaTexto(Frequencia f) {
    return buscaTextoPorCodigo(TABELA_FREQUENCIA, (int)(sizeof(TABELA_FREQUENCIA) / sizeof(TABELA_FREQUENCIA[0])), (int)f);
}

int converteTextoClima(const char *texto, Clima *out) {
    int c;
    if (buscaCodigoPorTexto(TABELA_CLIMA, (int)(sizeof(TABELA_CLIMA) / sizeof(TABELA_CLIMA[0])), texto, &c)) {
        *out = (Clima)c;
        return 1;
    }
    return 0;
}
const char *climaParaTexto(Clima c) {
    return buscaTextoPorCodigo(TABELA_CLIMA, (int)(sizeof(TABELA_CLIMA) / sizeof(TABELA_CLIMA[0])), (int)c);
}

int converteTextoTerreno(const char *texto, Terreno *out) {
    int c;
    if (buscaCodigoPorTexto(TABELA_TERRENO, (int)(sizeof(TABELA_TERRENO) / sizeof(TABELA_TERRENO[0])), texto, &c)) {
        *out = (Terreno)c;
        return 1;
    }
    return 0;
}
const char *terrenoParaTexto(Terreno t) {
    return buscaTextoPorCodigo(TABELA_TERRENO, (int)(sizeof(TABELA_TERRENO) / sizeof(TABELA_TERRENO[0])), (int)t);
}

int converteTextoAtividade(const char *texto, Atividade *out) {
    int c;
    if (buscaCodigoPorTexto(TABELA_ATIVIDADE, (int)(sizeof(TABELA_ATIVIDADE) / sizeof(TABELA_ATIVIDADE[0])), texto, &c)) {
        *out = (Atividade)c;
        return 1;
    }
    return 0;
}
const char *atividadeParaTexto(Atividade a) {
    return buscaTextoPorCodigo(TABELA_ATIVIDADE, (int)(sizeof(TABELA_ATIVIDADE) / sizeof(TABELA_ATIVIDADE[0])), (int)a);
}

int converteTextoDieta(const char *texto, Dieta *out) {
    int c;
    if (buscaCodigoPorTexto(TABELA_DIETA, (int)(sizeof(TABELA_DIETA) / sizeof(TABELA_DIETA[0])), texto, &c)) {
        *out = (Dieta)c;
        return 1;
    }
    return 0;
}
const char *dietaParaTexto(Dieta d) {
    return buscaTextoPorCodigo(TABELA_DIETA, (int)(sizeof(TABELA_DIETA) / sizeof(TABELA_DIETA[0])), (int)d);
}

int converteTextoOrdem(const char *texto, EixoOrdem *out) {
    int c;
    if (buscaCodigoPorTexto(TABELA_ORDEM, (int)(sizeof(TABELA_ORDEM) / sizeof(TABELA_ORDEM[0])), texto, &c)) {
        *out = (EixoOrdem)c;
        return 1;
    }
    return 0;
}
const char *ordemParaTexto(EixoOrdem o) {
    return buscaTextoPorCodigo(TABELA_ORDEM, (int)(sizeof(TABELA_ORDEM) / sizeof(TABELA_ORDEM[0])), (int)o);
}

int converteTextoMoral(const char *texto, EixoMoral *out) {
    int c;
    if (buscaCodigoPorTexto(TABELA_MORAL, (int)(sizeof(TABELA_MORAL) / sizeof(TABELA_MORAL[0])), texto, &c)) {
        *out = (EixoMoral)c;
        return 1;
    }
    return 0;
}
const char *moralParaTexto(EixoMoral m) {
    return buscaTextoPorCodigo(TABELA_MORAL, (int)(sizeof(TABELA_MORAL) / sizeof(TABELA_MORAL[0])), (int)m);
}

int converteTextoTipoMovimento(const char *texto, TipoMovimento *out) {
    int c;
    if (buscaCodigoPorTexto(TABELA_MOVIMENTO, (int)(sizeof(TABELA_MOVIMENTO) / sizeof(TABELA_MOVIMENTO[0])), texto, &c)) {
        *out = (TipoMovimento)c;
        return 1;
    }
    return 0;
}
const char *tipoMovimentoParaTexto(TipoMovimento tm) {
    return buscaTextoPorCodigo(TABELA_MOVIMENTO, (int)(sizeof(TABELA_MOVIMENTO) / sizeof(TABELA_MOVIMENTO[0])), (int)tm);
}

int converteTextoManobrabilidade(const char *texto, Manobrabilidade *out) {
    int c;
    if (buscaCodigoPorTexto(TABELA_MANOBRABILIDADE, (int)(sizeof(TABELA_MANOBRABILIDADE) / sizeof(TABELA_MANOBRABILIDADE[0])), texto, &c)) {
        *out = (Manobrabilidade)c;
        return 1;
    }
    return 0;
}
const char *manobrabilidadeParaTexto(Manobrabilidade mb) {
    return buscaTextoPorCodigo(TABELA_MANOBRABILIDADE, (int)(sizeof(TABELA_MANOBRABILIDADE) / sizeof(TABELA_MANOBRABILIDADE[0])), (int)mb);
}

int converteTextoTipoEspecial(const char *texto, TipoEspecial *out) {
    if (texto == NULL || out == NULL) return 0;
    if (strcmp(texto, "NENHUMA") == 0) {
        *out = ESP_NENHUM;
        return 1;
    }
    if (strcmp(texto, "PASSO_ARBÓREO") == 0) {
        *out = ESP_PASSO_ARBOREO;
        return 1;
    }
    int c;
    if (buscaCodigoPorTexto(TABELA_ESPECIAL, (int)(sizeof(TABELA_ESPECIAL) / sizeof(TABELA_ESPECIAL[0])), texto, &c)) {
        *out = (TipoEspecial)c;
        return 1;
    }
    return 0;
}
const char *tipoEspecialParaTexto(TipoEspecial te) {
    return buscaTextoPorCodigo(TABELA_ESPECIAL, (int)(sizeof(TABELA_ESPECIAL) / sizeof(TABELA_ESPECIAL[0])), (int)te);
}

int converteTextoTamanho(const char *texto, Tamanho *out) {
    int c;
    if (buscaCodigoPorTexto(TABELA_TAMANHO, (int)(sizeof(TABELA_TAMANHO) / sizeof(TABELA_TAMANHO[0])), texto, &c)) {
        *out = (Tamanho)c;
        return 1;
    }
    return 0;
}
const char *tamanhoParaTexto(Tamanho t) {
    return buscaTextoPorCodigo(TABELA_TAMANHO, (int)(sizeof(TABELA_TAMANHO) / sizeof(TABELA_TAMANHO[0])), (int)t);
}

int validaDado(Dado dado) {
    return (dado.quantidade > 0 && dado.faces > 0);
}

int converteTextoDado(const char *texto, Dado *dado) {
    if (texto == NULL || dado == NULL || texto[0] == '\0') return 0;

    const char *p = texto;
    char *fim = NULL;

    if (!isdigit((unsigned char)*p)) return 0;
    long qtd = strtol(p, &fim, 10);
    if (fim == p || (*fim != 'd' && *fim != 'D')) return 0;

    p = fim + 1;
    if (!isdigit((unsigned char)*p)) return 0;
    long faces = strtol(p, &fim, 10);
    if (fim == p) return 0;

    long mod = 0;
    if (*fim == '+' || *fim == '-') {
        char sinal = *fim;
        p = fim + 1;
        if (!isdigit((unsigned char)*p)) return 0;
        long absMod = strtol(p, &fim, 10);
        if (fim == p || *fim != '\0') return 0;
        mod = (sinal == '-') ? -absMod : absMod;
    } else if (*fim != '\0') {
        return 0;
    }

    dado->quantidade = (int)qtd;
    dado->faces = (int)faces;
    dado->modificador = (int)mod;

    return validaDado(*dado);
}

void dadoParaTexto(Dado dado, char *destino, int tamanho) {
    if (destino == NULL || tamanho <= 0) return;
    if (dado.modificador > 0) {
        snprintf(destino, (size_t)tamanho, "%dd%d+%d", dado.quantidade, dado.faces, dado.modificador);
    } else if (dado.modificador < 0) {
        snprintf(destino, (size_t)tamanho, "%dd%d%d", dado.quantidade, dado.faces, dado.modificador);
    } else {
        snprintf(destino, (size_t)tamanho, "%dd%d", dado.quantidade, dado.faces);
    }
}

int validaMonstro(const Monstro *m) {
    if (m == NULL) return 0;
    if (m->id <= 0) return 0;
    if (m->nome[0] == '\0') return 0;
    if (m->descricao[0] == '\0') return 0;
    if (m->organizacao[0] == '\0') return 0;
    if (m->tesouro[0] == '\0') return 0;
    if (m->classificacaoMoral[0] == '\0') return 0;

    if (!validaDado(m->numeroEncontrado)) return 0;
    if (!validaDado(m->dadosVida) || m->dadosVida.faces != 8) return 0;

    if (m->minimoCovil < 0 || m->maximoCovil < 0 || m->minimoCovil > m->maximoCovil) return 0;

    if (m->quantidadeClimas <= 0 || m->quantidadeClimas > MAX_CLIMAS) return 0;
    if (m->quantidadeTerrenos <= 0 || m->quantidadeTerrenos > MAX_TERRENOS) return 0;
    if (m->quantidadeMovimentos <= 0 || m->quantidadeMovimentos > MAX_MOVIMENTOS) return 0;
    if (m->quantidadeAtaques <= 0 || m->quantidadeAtaques > MAX_ATAQUES) return 0;
    if (m->quantidadeAtaquesEspeciais < 0 || m->quantidadeAtaquesEspeciais > MAX_ESPECIAIS) return 0;
    if (m->quantidadeDefesasEspeciais < 0 || m->quantidadeDefesasEspeciais > MAX_ESPECIAIS) return 0;

    for (int i = 0; i < m->quantidadeMovimentos; i++) {
        if (m->movimentos[i].deslocamento <= 0) return 0;
    }

    for (int i = 0; i < m->quantidadeAtaques; i++) {
        if (m->ataques[i].nome[0] == '\0' || !validaDado(m->ataques[i].dano)) return 0;
    }

    if (m->inteligencia < 0 || m->inteligencia > 30) return 0;
    if (m->classeArmadura < -10 || m->classeArmadura > 20) return 0;
    if (m->thac0 < 1 || m->thac0 > 25) return 0;
    if (m->resistenciaMagia < 0 || m->resistenciaMagia > 100) return 0;
    if (m->alturaMinima < 0.0f || m->alturaMaxima < m->alturaMinima) return 0;
    if (m->moral < 2 || m->moral > 20) return 0;
    if (m->valorXP < 0) return 0;

    if (m->poder.poderBase < 0) return 0;
    if (m->poder.bonusPorAdicional < 0) return 0;
    if (m->poder.limiteGrupoGrande < 1) return 0;
    if (m->poder.bonusGrupoGrande < 0) return 0;

    return 1;
}

void exibeMonstro(const Monstro *m) {
    if (m == NULL) return;
    char bufDado[32];

    printf("\n========================= MONSTRO ID %d ============================\n", m->id);
    printf("Nome: %s\n", m->nome);
    printf("Descricao: %s\n", m->descricao);
    printf("Frequencia: %s | Tamanho: %s (%.1fm - %.1fm)\n",
           frequenciaParaTexto(m->frequencia), tamanhoParaTexto(m->tamanho),
           m->alturaMinima, m->alturaMaxima);

    dadoParaTexto(m->numeroEncontrado, bufDado, sizeof(bufDado));
    printf("Numero Encontrado: %s | Covil: %d a %d\n", bufDado, m->minimoCovil, m->maximoCovil);

    printf("Climas: ");
    for (int i = 0; i < m->quantidadeClimas; i++) {
        printf("%s%s", climaParaTexto(m->climas[i]), (i < m->quantidadeClimas - 1) ? ", " : "");
    }
    printf("\nTerrenos: ");
    for (int i = 0; i < m->quantidadeTerrenos; i++) {
        printf("%s%s", terrenoParaTexto(m->terrenos[i]), (i < m->quantidadeTerrenos - 1) ? ", " : "");
    }
    printf("\nOrganizacao: %s | Atividade: %s | Dieta: %s\n",
           m->organizacao, atividadeParaTexto(m->atividade), dietaParaTexto(m->dieta));
    printf("Inteligencia: %d | Tesouro: %s | Tendencia: %s / %s\n",
           m->inteligencia, m->tesouro,
           ordemParaTexto(m->tendencia.ordem), moralParaTexto(m->tendencia.moral));

    dadoParaTexto(m->dadosVida, bufDado, sizeof(bufDado));
    printf("CA: %d | DV: %s | THAC0: %d | RM: %d%%\n",
           m->classeArmadura, bufDado, m->thac0, m->resistenciaMagia);

    printf("Movimentos: ");
    for (int i = 0; i < m->quantidadeMovimentos; i++) {
        printf("%s (%d", tipoMovimentoParaTexto(m->movimentos[i].tipo), m->movimentos[i].deslocamento);
        if (m->movimentos[i].tipo == VOO && m->movimentos[i].manobrabilidade != MANOB_NENHUMA) {
            printf(" Manob:%s", manobrabilidadeParaTexto(m->movimentos[i].manobrabilidade));
        }
        printf(")%s", (i < m->quantidadeMovimentos - 1) ? " | " : "");
    }

    printf("\nAtaques: ");
    for (int i = 0; i < m->quantidadeAtaques; i++) {
        dadoParaTexto(m->ataques[i].dano, bufDado, sizeof(bufDado));
        printf("%s (%s)%s", m->ataques[i].nome, bufDado, (i < m->quantidadeAtaques - 1) ? " | " : "");
    }

    printf("\nAtaques Especiais: ");
    if (m->quantidadeAtaquesEspeciais == 0) {
        printf("Nenhum");
    } else {
        for (int i = 0; i < m->quantidadeAtaquesEspeciais; i++) {
            printf("%s(%d: %s)%s",
                   tipoEspecialParaTexto(m->ataquesEspeciais[i].tipo),
                   m->ataquesEspeciais[i].valor,
                   m->ataquesEspeciais[i].descricao,
                   (i < m->quantidadeAtaquesEspeciais - 1) ? " | " : "");
        }
    }

    printf("\nDefesas Especiais: ");
    if (m->quantidadeDefesasEspeciais == 0) {
        printf("Nenhuma");
    } else {
        for (int i = 0; i < m->quantidadeDefesasEspeciais; i++) {
            printf("%s(%d: %s)%s",
                   tipoEspecialParaTexto(m->defesasEspeciais[i].tipo),
                   m->defesasEspeciais[i].valor,
                   m->defesasEspeciais[i].descricao,
                   (i < m->quantidadeDefesasEspeciais - 1) ? " | " : "");
        }
    }

    printf("\nMoral: %d (%s) | XP: %d\n", m->moral, m->classificacaoMoral, m->valorXP);
    printf("Poder Encontro -> Base: %d | Dia: %+d | Noite: %+d | +Adic: %d | LimiteGG: %d (+%d)\n",
           m->poder.poderBase, m->poder.modDia, m->poder.modNoite,
           m->poder.bonusPorAdicional, m->poder.limiteGrupoGrande, m->poder.bonusGrupoGrande);
    printf("Combate: %s\n", m->descricaoCombate);
    printf("Habitat/Sociedade: %s\n", m->habitatSociedade);
    printf("Ecologia: %s\n", m->descricaoEcologia);
    printf("=======================================================================\n");
}
