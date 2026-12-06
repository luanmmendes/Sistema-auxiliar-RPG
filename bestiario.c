#include "bestiario.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int id;
    int nome;
    int descricao;
    int frequencia;
    int numeroEncontrado;
    int covil;
    int climas;
    int terrenos;
    int organizacao;
    int atividade;
    int dieta;
    int inteligencia;
    int tesouro;
    int ordem;
    int moralidade;
    int ca;
    int movimentos;
    int dv;
    int thac0;
    int ataques;
    int resistenciaMagia;
    int tamanho;
    int altura;
    int moral;
    int classificacaoMoral;
    int xp;
    int poderBase;
} CamposObrigatorios;

static int todosCamposPreenchidos(const CamposObrigatorios *c) {
    return c->id && c->nome && c->descricao && c->frequencia &&
           c->numeroEncontrado && c->covil && c->climas && c->terrenos &&
           c->organizacao && c->atividade && c->dieta && c->inteligencia &&
           c->tesouro && c->ordem && c->moralidade && c->ca &&
           c->movimentos && c->dv && c->thac0 && c->ataques &&
           c->resistenciaMagia && c->tamanho && c->altura && c->moral &&
           c->classificacaoMoral && c->xp && c->poderBase;
}

static void removeQuebraLinha(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        len--;
    }
}

static void copiaSegura(char *dest, size_t cap, const char *src) {
    if (cap == 0) return;
    strncpy(dest, src, cap - 1);
    dest[cap - 1] = '\0';
}

static int converteInteiroEstrito(const char *texto, int *out) {
    if (texto == NULL || texto[0] == '\0') return 0;
    char *fim = NULL;
    long v = strtol(texto, &fim, 10);
    if (fim == texto || *fim != '\0') return 0;
    *out = (int)v;
    return 1;
}

static int comparaSemCase(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return (*a == '\0' && *b == '\0');
}

static void inicializaMonstroVazio(Monstro *m) {
    memset(m, 0, sizeof(*m));
    m->poder.limiteGrupoGrande = 1;
}

static int parseListaClimas(const char *valor, Monstro *m, int numLinha) {
    char buf[256];
    copiaSegura(buf, sizeof(buf), valor);
    char *atual = buf;
    m->quantidadeClimas = 0;

    while (atual != NULL && *atual != '\0') {
        char *virgula = strchr(atual, ',');
        if (virgula != NULL) *virgula = '\0';

        if (m->quantidadeClimas >= MAX_CLIMAS) {
            printf("Erro linha %d: climas excede o limite de %d.\n", numLinha, MAX_CLIMAS);
            return 0;
        }
        Clima c;
        if (!converteTextoClima(atual, &c)) {
            printf("Erro linha %d: climas valor invalido '%s'.\n", numLinha, atual);
            return 0;
        }
        m->climas[m->quantidadeClimas++] = c;
        atual = (virgula != NULL) ? (virgula + 1) : NULL;
    }
    return m->quantidadeClimas > 0;
}

static int parseListaTerrenos(const char *valor, Monstro *m, int numLinha) {
    char buf[256];
    copiaSegura(buf, sizeof(buf), valor);
    char *atual = buf;
    m->quantidadeTerrenos = 0;

    while (atual != NULL && *atual != '\0') {
        char *virgula = strchr(atual, ',');
        if (virgula != NULL) *virgula = '\0';

        if (m->quantidadeTerrenos >= MAX_TERRENOS) {
            printf("Erro linha %d: terrenos excede o limite de %d.\n", numLinha, MAX_TERRENOS);
            return 0;
        }
        Terreno t;
        if (!converteTextoTerreno(atual, &t)) {
            printf("Erro linha %d: terrenos valor invalido '%s'.\n", numLinha, atual);
            return 0;
        }
        m->terrenos[m->quantidadeTerrenos++] = t;
        atual = (virgula != NULL) ? (virgula + 1) : NULL;
    }
    return m->quantidadeTerrenos > 0;
}

static int parseMovimentos(const char *valor, Monstro *m, int numLinha) {
    char buf[256];
    copiaSegura(buf, sizeof(buf), valor);
    char *atual = buf;
    m->quantidadeMovimentos = 0;

    while (atual != NULL && *atual != '\0') {
        char *barra = strchr(atual, '|');
        if (barra != NULL) *barra = '\0';

        if (m->quantidadeMovimentos >= MAX_MOVIMENTOS) {
            printf("Erro linha %d: movimentos excede o limite de %d.\n", numLinha, MAX_MOVIMENTOS);
            return 0;
        }

        char *sep1 = strchr(atual, ':');
        if (sep1 == NULL) {
            printf("Erro linha %d: movimentos formato invalido '%s'.\n", numLinha, atual);
            return 0;
        }
        *sep1 = '\0';
        char *parteDesloc = sep1 + 1;
        char *sep2 = strchr(parteDesloc, ':');
        if (sep2 != NULL) *sep2 = '\0';

        Movimento mov;
        mov.manobrabilidade = MANOB_NENHUMA;
        if (!converteTextoTipoMovimento(atual, &mov.tipo)) {
            printf("Erro linha %d: movimentos tipo invalido '%s'.\n", numLinha, atual);
            return 0;
        }
        if (!converteInteiroEstrito(parteDesloc, &mov.deslocamento) || mov.deslocamento <= 0) {
            printf("Erro linha %d: movimentos deslocamento invalido '%s'.\n", numLinha, parteDesloc);
            return 0;
        }
        if (sep2 != NULL) {
            if (!converteTextoManobrabilidade(sep2 + 1, &mov.manobrabilidade)) {
                printf("Erro linha %d: movimentos manobrabilidade invalida '%s'.\n", numLinha, sep2 + 1);
                return 0;
            }
        }
        m->movimentos[m->quantidadeMovimentos++] = mov;
        atual = (barra != NULL) ? (barra + 1) : NULL;
    }
    return m->quantidadeMovimentos > 0;
}

static int parseAtaques(const char *valor, Monstro *m, int numLinha) {
    char buf[512];
    copiaSegura(buf, sizeof(buf), valor);
    char *atual = buf;
    m->quantidadeAtaques = 0;

    while (atual != NULL && *atual != '\0') {
        char *barra = strchr(atual, '|');
        if (barra != NULL) *barra = '\0';

        if (m->quantidadeAtaques >= MAX_ATAQUES) {
            printf("Erro linha %d: ataques excede o limite de %d.\n", numLinha, MAX_ATAQUES);
            return 0;
        }

        char *sep = strchr(atual, ':');
        if (sep == NULL) {
            printf("Erro linha %d: ataques formato invalido '%s'.\n", numLinha, atual);
            return 0;
        }
        *sep = '\0';

        Ataque atq;
        copiaSegura(atq.nome, sizeof(atq.nome), atual);
        if (atq.nome[0] == '\0' || !converteTextoDado(sep + 1, &atq.dano)) {
            printf("Erro linha %d: ataques dado ou nome invalido '%s:%s'.\n", numLinha, atual, sep + 1);
            return 0;
        }
        m->ataques[m->quantidadeAtaques++] = atq;
        atual = (barra != NULL) ? (barra + 1) : NULL;
    }
    return m->quantidadeAtaques > 0;
}

static int parseEspeciais(const char *chave, const char *valor, HabilidadeEspecial dest[], int *qtd, int numLinha) {
    *qtd = 0;
    if (strcmp(valor, "NENHUM") == 0 || strcmp(valor, "NENHUMA") == 0) {
        return 1;
    }

    char buf[512];
    copiaSegura(buf, sizeof(buf), valor);
    char *atual = buf;

    while (atual != NULL && *atual != '\0') {
        char *barra = strchr(atual, '|');
        if (barra != NULL) *barra = '\0';

        if (*qtd >= MAX_ESPECIAIS) {
            printf("Erro linha %d: %s excede o limite de %d.\n", numLinha, chave, MAX_ESPECIAIS);
            return 0;
        }

        char *sep1 = strchr(atual, ':');
        char *sep2 = (sep1 != NULL) ? strchr(sep1 + 1, ':') : NULL;
        if (sep1 == NULL || sep2 == NULL) {
            printf("Erro linha %d: %s formato invalido '%s'.\n", numLinha, chave, atual);
            return 0;
        }
        *sep1 = '\0';
        *sep2 = '\0';

        HabilidadeEspecial hab;
        if (!converteTextoTipoEspecial(atual, &hab.tipo)) {
            printf("Erro linha %d: %s tipo desconhecido '%s'.\n", numLinha, chave, atual);
            return 0;
        }
        if (!converteInteiroEstrito(sep1 + 1, &hab.valor)) {
            printf("Erro linha %d: %s valor numerico invalido '%s'.\n", numLinha, chave, sep1 + 1);
            return 0;
        }
        copiaSegura(hab.descricao, sizeof(hab.descricao), sep2 + 1);
        dest[(*qtd)++] = hab;

        atual = (barra != NULL) ? (barra + 1) : NULL;
    }
    return 1;
}

static int parseModTerreno(const char *valor, Monstro *m, int numLinha) {
    char buf[256];
    copiaSegura(buf, sizeof(buf), valor);
    char *atual = buf;

    while (atual != NULL && *atual != '\0') {
        char *virgula = strchr(atual, ',');
        if (virgula != NULL) *virgula = '\0';

        char *sep = strchr(atual, ':');
        if (sep == NULL) {
            printf("Erro linha %d: modTerreno formato invalido '%s'.\n", numLinha, atual);
            return 0;
        }
        *sep = '\0';

        Terreno t;
        int mod;
        if (!converteTextoTerreno(atual, &t)) {
            printf("Erro linha %d: modTerreno terreno invalido '%s'.\n", numLinha, atual);
            return 0;
        }
        if (!converteInteiroEstrito(sep + 1, &mod)) {
            printf("Erro linha %d: modTerreno valor invalido '%s'.\n", numLinha, sep + 1);
            return 0;
        }
        m->poder.modTerreno[t] = mod;
        m->poder.terrenoModAtivo[t] = 1;

        atual = (virgula != NULL) ? (virgula + 1) : NULL;
    }
    return 1;
}

static int aplicaChaveValor(Monstro *m, const char *chave, const char *valor, CamposObrigatorios *campos, int numLinha) {
    if (strcmp(chave, "id") == 0) {
        if (!converteInteiroEstrito(valor, &m->id)) {
            printf("Erro linha %d: id nao e inteiro valido.\n", numLinha);
            return 0;
        }
        campos->id = 1;
    } else if (strcmp(chave, "nome") == 0) {
        if (strlen(valor) >= sizeof(m->nome)) {
            printf("Erro linha %d: nome excede capacidade de %zu.\n", numLinha, sizeof(m->nome) - 1);
            return 0;
        }
        copiaSegura(m->nome, sizeof(m->nome), valor);
        campos->nome = 1;
    } else if (strcmp(chave, "descricao") == 0) {
        copiaSegura(m->descricao, sizeof(m->descricao), valor);
        campos->descricao = 1;
    } else if (strcmp(chave, "descricaoCombate") == 0) {
        copiaSegura(m->descricaoCombate, sizeof(m->descricaoCombate), valor);
    } else if (strcmp(chave, "habitatSociedade") == 0) {
        copiaSegura(m->habitatSociedade, sizeof(m->habitatSociedade), valor);
    } else if (strcmp(chave, "descricaoEcologia") == 0) {
        copiaSegura(m->descricaoEcologia, sizeof(m->descricaoEcologia), valor);
    } else if (strcmp(chave, "frequencia") == 0) {
        if (!converteTextoFrequencia(valor, &m->frequencia)) {
            printf("Erro linha %d: frequencia desconhecida '%s'.\n", numLinha, valor);
            return 0;
        }
        campos->frequencia = 1;
    } else if (strcmp(chave, "numeroEncontrado") == 0) {
        if (!converteTextoDado(valor, &m->numeroEncontrado)) {
            printf("Erro linha %d: numeroEncontrado invalido '%s'.\n", numLinha, valor);
            return 0;
        }
        campos->numeroEncontrado = 1;
    } else if (strcmp(chave, "covil") == 0) {
        if (sscanf(valor, "%d,%d", &m->minimoCovil, &m->maximoCovil) != 2) {
            printf("Erro linha %d: covil formato invalido '%s'.\n", numLinha, valor);
            return 0;
        }
        campos->covil = 1;
    } else if (strcmp(chave, "climas") == 0) {
        if (!parseListaClimas(valor, m, numLinha)) return 0;
        campos->climas = 1;
    } else if (strcmp(chave, "terrenos") == 0) {
        if (!parseListaTerrenos(valor, m, numLinha)) return 0;
        campos->terrenos = 1;
    } else if (strcmp(chave, "organizacao") == 0) {
        copiaSegura(m->organizacao, sizeof(m->organizacao), valor);
        campos->organizacao = 1;
    } else if (strcmp(chave, "atividade") == 0) {
        if (!converteTextoAtividade(valor, &m->atividade)) {
            printf("Erro linha %d: atividade desconhecida '%s'.\n", numLinha, valor);
            return 0;
        }
        campos->atividade = 1;
    } else if (strcmp(chave, "dieta") == 0) {
        if (!converteTextoDieta(valor, &m->dieta)) {
            printf("Erro linha %d: dieta desconhecida '%s'.\n", numLinha, valor);
            return 0;
        }
        campos->dieta = 1;
    } else if (strcmp(chave, "inteligencia") == 0) {
        if (!converteInteiroEstrito(valor, &m->inteligencia)) {
            printf("Erro linha %d: inteligencia invalida.\n", numLinha);
            return 0;
        }
        campos->inteligencia = 1;
    } else if (strcmp(chave, "tesouro") == 0) {
        copiaSegura(m->tesouro, sizeof(m->tesouro), valor);
        campos->tesouro = 1;
    } else if (strcmp(chave, "ordem") == 0) {
        if (!converteTextoOrdem(valor, &m->tendencia.ordem)) {
            printf("Erro linha %d: ordem desconhecida '%s'.\n", numLinha, valor);
            return 0;
        }
        campos->ordem = 1;
    } else if (strcmp(chave, "moralidade") == 0) {
        if (!converteTextoMoral(valor, &m->tendencia.moral)) {
            printf("Erro linha %d: moralidade desconhecida '%s'.\n", numLinha, valor);
            return 0;
        }
        campos->moralidade = 1;
    } else if (strcmp(chave, "ca") == 0) {
        if (!converteInteiroEstrito(valor, &m->classeArmadura)) {
            printf("Erro linha %d: ca invalido.\n", numLinha);
            return 0;
        }
        campos->ca = 1;
    } else if (strcmp(chave, "movimentos") == 0) {
        if (!parseMovimentos(valor, m, numLinha)) return 0;
        campos->movimentos = 1;
    } else if (strcmp(chave, "dv") == 0) {
        if (!converteTextoDado(valor, &m->dadosVida)) {
            printf("Erro linha %d: dv invalido '%s'.\n", numLinha, valor);
            return 0;
        }
        campos->dv = 1;
    } else if (strcmp(chave, "thac0") == 0) {
        if (!converteInteiroEstrito(valor, &m->thac0)) {
            printf("Erro linha %d: thac0 invalido.\n", numLinha);
            return 0;
        }
        campos->thac0 = 1;
    } else if (strcmp(chave, "ataques") == 0) {
        if (!parseAtaques(valor, m, numLinha)) return 0;
        campos->ataques = 1;
    } else if (strcmp(chave, "ataquesEspeciais") == 0) {
        if (!parseEspeciais(chave, valor, m->ataquesEspeciais, &m->quantidadeAtaquesEspeciais, numLinha)) return 0;
    } else if (strcmp(chave, "defesasEspeciais") == 0) {
        if (!parseEspeciais(chave, valor, m->defesasEspeciais, &m->quantidadeDefesasEspeciais, numLinha)) return 0;
    } else if (strcmp(chave, "resistenciaMagia") == 0) {
        if (!converteInteiroEstrito(valor, &m->resistenciaMagia) || m->resistenciaMagia < 0 || m->resistenciaMagia > 100) {
            printf("Erro linha %d: resistenciaMagia fora da faixa 0..100.\n", numLinha);
            return 0;
        }
        campos->resistenciaMagia = 1;
    } else if (strcmp(chave, "tamanho") == 0) {
        if (!converteTextoTamanho(valor, &m->tamanho)) {
            printf("Erro linha %d: tamanho desconhecido '%s'.\n", numLinha, valor);
            return 0;
        }
        campos->tamanho = 1;
    } else if (strcmp(chave, "altura") == 0) {
        if (sscanf(valor, "%f,%f", &m->alturaMinima, &m->alturaMaxima) != 2) {
            printf("Erro linha %d: altura formato invalido '%s'.\n", numLinha, valor);
            return 0;
        }
        campos->altura = 1;
    } else if (strcmp(chave, "moral") == 0) {
        if (!converteInteiroEstrito(valor, &m->moral)) {
            printf("Erro linha %d: moral invalido.\n", numLinha);
            return 0;
        }
        campos->moral = 1;
    } else if (strcmp(chave, "classificacaoMoral") == 0) {
        copiaSegura(m->classificacaoMoral, sizeof(m->classificacaoMoral), valor);
        campos->classificacaoMoral = 1;
    } else if (strcmp(chave, "xp") == 0) {
        if (!converteInteiroEstrito(valor, &m->valorXP)) {
            printf("Erro linha %d: xp invalido.\n", numLinha);
            return 0;
        }
        campos->xp = 1;
    } else if (strcmp(chave, "poderBase") == 0) {
        if (!converteInteiroEstrito(valor, &m->poder.poderBase)) {
            printf("Erro linha %d: poderBase invalido.\n", numLinha);
            return 0;
        }
        campos->poderBase = 1;
    } else if (strcmp(chave, "modDia") == 0) {
        if (!converteInteiroEstrito(valor, &m->poder.modDia)) {
            printf("Erro linha %d: modDia invalido.\n", numLinha);
            return 0;
        }
    } else if (strcmp(chave, "modNoite") == 0) {
        if (!converteInteiroEstrito(valor, &m->poder.modNoite)) {
            printf("Erro linha %d: modNoite invalido.\n", numLinha);
            return 0;
        }
    } else if (strcmp(chave, "modTerreno") == 0) {
        if (!parseModTerreno(valor, m, numLinha)) return 0;
    } else if (strcmp(chave, "bonusPorAdicional") == 0) {
        if (!converteInteiroEstrito(valor, &m->poder.bonusPorAdicional)) {
            printf("Erro linha %d: bonusPorAdicional invalido.\n", numLinha);
            return 0;
        }
    } else if (strcmp(chave, "limiteGrupoGrande") == 0) {
        if (!converteInteiroEstrito(valor, &m->poder.limiteGrupoGrande)) {
            printf("Erro linha %d: limiteGrupoGrande invalido.\n", numLinha);
            return 0;
        }
    } else if (strcmp(chave, "bonusGrupoGrande") == 0) {
        if (!converteInteiroEstrito(valor, &m->poder.bonusGrupoGrande)) {
            printf("Erro linha %d: bonusGrupoGrande invalido.\n", numLinha);
            return 0;
        }
    } else {
        printf("Erro linha %d: chave desconhecida '%s'.\n", numLinha, chave);
        return 0;
    }
    return 1;
}

void inicializaBestiario(Bestiario *b) {
    if (b != NULL) {
        b->quantidade = 0;
    }
}

int carregaBestiario(Bestiario *b, const char *nomeArquivo) {
    if (b == NULL || nomeArquivo == NULL) return BEST_ERRO_ARQUIVO;

    inicializaBestiario(b);
    FILE *fp = fopen(nomeArquivo, "r");
    if (fp == NULL) {
        printf("Erro: nao foi possivel abrir o arquivo '%s'.\n", nomeArquivo);
        return BEST_ERRO_ARQUIVO;
    }

    char linha[1024];
    int numLinha = 0;
    int dentroBloco = 0;
    Monstro atual;
    CamposObrigatorios campos;
    memset(&campos, 0, sizeof(campos));

    while (fgets(linha, sizeof(linha), fp) != NULL) {
        numLinha++;
        removeQuebraLinha(linha);

        if (linha[0] == '\0' || linha[0] == '#') {
            continue;
        }

        if (strcmp(linha, "[MONSTRO]") == 0) {
            if (dentroBloco) {
                printf("Erro linha %d: novo [MONSTRO] aberto antes de fechar o anterior.\n", numLinha);
                fclose(fp);
                return BEST_ERRO_INCOMPLETO;
            }
            dentroBloco = 1;
            inicializaMonstroVazio(&atual);
            memset(&campos, 0, sizeof(campos));
            continue;
        }

        if (strcmp(linha, "[/MONSTRO]") == 0) {
            if (!dentroBloco) {
                printf("Erro linha %d: [/MONSTRO] encontrado sem [MONSTRO] correspondente.\n", numLinha);
                fclose(fp);
                return BEST_ERRO_FORMATO;
            }
            if (!todosCamposPreenchidos(&campos)) {
                printf("Erro linha %d: registro de monstro incompleto (chaves obrigatorias ausentes).\n", numLinha);
                fclose(fp);
                return BEST_ERRO_INCOMPLETO;
            }
            if (!validaMonstro(&atual)) {
                printf("Erro linha %d: monstro ID %d ('%s') falhou na validacao dos limites.\n",
                       numLinha, atual.id, atual.nome);
                fclose(fp);
                return BEST_ERRO_VALIDACAO;
            }
            int st = insereMonstro(b, atual);
            if (st != BEST_OK) {
                printf("Erro linha %d: falha ao inserir monstro ID %d (codigo %d).\n", numLinha, atual.id, st);
                fclose(fp);
                return st;
            }
            dentroBloco = 0;
            continue;
        }

        if (!dentroBloco) {
            printf("Erro linha %d: conteudo fora de bloco [MONSTRO].\n", numLinha);
            fclose(fp);
            return BEST_ERRO_FORMATO;
        }

        char *igual = strchr(linha, '=');
        if (igual == NULL) {
            printf("Erro linha %d: formato invalido (esperado chave=valor).\n", numLinha);
            fclose(fp);
            return BEST_ERRO_FORMATO;
        }
        *igual = '\0';
        const char *chave = linha;
        const char *valor = igual + 1;

        if (!aplicaChaveValor(&atual, chave, valor, &campos, numLinha)) {
            fclose(fp);
            return BEST_ERRO_FORMATO;
        }
    }

    if (dentroBloco) {
        printf("Erro linha %d: fim de arquivo antes de [/MONSTRO] (registro incompleto).\n", numLinha);
        fclose(fp);
        return BEST_ERRO_INCOMPLETO;
    }

    fclose(fp);
    return BEST_OK;
}

int salvaBestiario(const Bestiario *b, const char *nomeArquivo) {
    if (b == NULL || nomeArquivo == NULL) return BEST_ERRO_ARQUIVO;

    FILE *fp = fopen(nomeArquivo, "w");
    if (fp == NULL) {
        printf("Erro: nao foi possivel criar o arquivo '%s'.\n", nomeArquivo);
        return BEST_ERRO_ARQUIVO;
    }

    fprintf(fp, "# BESTIARIO DO SISTEMA AUXILIAR DE MESTRE DE RPG\n");
    fprintf(fp, "# Codificacao: UTF-8\n\n");

    char bufDado[32];
    for (int i = 0; i < b->quantidade; i++) {
        const Monstro *m = &b->monstros[i];
        fprintf(fp, "[MONSTRO]\n");
        fprintf(fp, "id=%d\n", m->id);
        fprintf(fp, "nome=%s\n", m->nome);
        fprintf(fp, "descricao=%s\n", m->descricao);
        fprintf(fp, "frequencia=%s\n", frequenciaParaTexto(m->frequencia));

        dadoParaTexto(m->numeroEncontrado, bufDado, sizeof(bufDado));
        fprintf(fp, "numeroEncontrado=%s\n", bufDado);
        fprintf(fp, "covil=%d,%d\n", m->minimoCovil, m->maximoCovil);

        fprintf(fp, "climas=");
        for (int j = 0; j < m->quantidadeClimas; j++) {
            fprintf(fp, "%s%s", climaParaTexto(m->climas[j]), (j < m->quantidadeClimas - 1) ? "," : "");
        }
        fprintf(fp, "\n");

        fprintf(fp, "terrenos=");
        for (int j = 0; j < m->quantidadeTerrenos; j++) {
            fprintf(fp, "%s%s", terrenoParaTexto(m->terrenos[j]), (j < m->quantidadeTerrenos - 1) ? "," : "");
        }
        fprintf(fp, "\n");

        fprintf(fp, "organizacao=%s\n", m->organizacao);
        fprintf(fp, "atividade=%s\n", atividadeParaTexto(m->atividade));
        fprintf(fp, "dieta=%s\n", dietaParaTexto(m->dieta));
        fprintf(fp, "inteligencia=%d\n", m->inteligencia);
        fprintf(fp, "tesouro=%s\n", m->tesouro);
        fprintf(fp, "ordem=%s\n", ordemParaTexto(m->tendencia.ordem));
        fprintf(fp, "moralidade=%s\n", moralParaTexto(m->tendencia.moral));
        fprintf(fp, "ca=%d\n", m->classeArmadura);

        fprintf(fp, "movimentos=");
        for (int j = 0; j < m->quantidadeMovimentos; j++) {
            fprintf(fp, "%s:%d", tipoMovimentoParaTexto(m->movimentos[j].tipo), m->movimentos[j].deslocamento);
            if (m->movimentos[j].manobrabilidade != MANOB_NENHUMA) {
                fprintf(fp, ":%s", manobrabilidadeParaTexto(m->movimentos[j].manobrabilidade));
            }
            if (j < m->quantidadeMovimentos - 1) fprintf(fp, "|");
        }
        fprintf(fp, "\n");

        dadoParaTexto(m->dadosVida, bufDado, sizeof(bufDado));
        fprintf(fp, "dv=%s\n", bufDado);
        fprintf(fp, "thac0=%d\n", m->thac0);

        fprintf(fp, "ataques=");
        for (int j = 0; j < m->quantidadeAtaques; j++) {
            dadoParaTexto(m->ataques[j].dano, bufDado, sizeof(bufDado));
            fprintf(fp, "%s:%s%s", m->ataques[j].nome, bufDado, (j < m->quantidadeAtaques - 1) ? "|" : "");
        }
        fprintf(fp, "\n");

        fprintf(fp, "ataquesEspeciais=");
        if (m->quantidadeAtaquesEspeciais == 0) {
            fprintf(fp, "NENHUM\n");
        } else {
            for (int j = 0; j < m->quantidadeAtaquesEspeciais; j++) {
                fprintf(fp, "%s:%d:%s%s",
                        tipoEspecialParaTexto(m->ataquesEspeciais[j].tipo),
                        m->ataquesEspeciais[j].valor,
                        m->ataquesEspeciais[j].descricao,
                        (j < m->quantidadeAtaquesEspeciais - 1) ? "|" : "");
            }
            fprintf(fp, "\n");
        }

        fprintf(fp, "defesasEspeciais=");
        if (m->quantidadeDefesasEspeciais == 0) {
            fprintf(fp, "NENHUMA\n");
        } else {
            for (int j = 0; j < m->quantidadeDefesasEspeciais; j++) {
                fprintf(fp, "%s:%d:%s%s",
                        tipoEspecialParaTexto(m->defesasEspeciais[j].tipo),
                        m->defesasEspeciais[j].valor,
                        m->defesasEspeciais[j].descricao,
                        (j < m->quantidadeDefesasEspeciais - 1) ? "|" : "");
            }
            fprintf(fp, "\n");
        }

        fprintf(fp, "resistenciaMagia=%d\n", m->resistenciaMagia);
        fprintf(fp, "tamanho=%s\n", tamanhoParaTexto(m->tamanho));
        fprintf(fp, "altura=%.1f,%.1f\n", m->alturaMinima, m->alturaMaxima);
        fprintf(fp, "moral=%d\n", m->moral);
        fprintf(fp, "classificacaoMoral=%s\n", m->classificacaoMoral);
        fprintf(fp, "xp=%d\n", m->valorXP);
        fprintf(fp, "poderBase=%d\n", m->poder.poderBase);
        fprintf(fp, "modDia=%d\n", m->poder.modDia);
        fprintf(fp, "modNoite=%d\n", m->poder.modNoite);

        int temModTerreno = 0;
        for (int t = 0; t < MAX_TERRENOS; t++) {
            if (m->poder.terrenoModAtivo[t]) {
                temModTerreno = 1;
                break;
            }
        }
        if (temModTerreno) {
            fprintf(fp, "modTerreno=");
            int primeiro = 1;
            for (int t = 0; t < MAX_TERRENOS; t++) {
                if (m->poder.terrenoModAtivo[t]) {
                    fprintf(fp, "%s%s:%d", primeiro ? "" : ",", terrenoParaTexto((Terreno)t), m->poder.modTerreno[t]);
                    primeiro = 0;
                }
            }
            fprintf(fp, "\n");
        }

        fprintf(fp, "bonusPorAdicional=%d\n", m->poder.bonusPorAdicional);
        fprintf(fp, "limiteGrupoGrande=%d\n", m->poder.limiteGrupoGrande);
        fprintf(fp, "bonusGrupoGrande=%d\n", m->poder.bonusGrupoGrande);
        fprintf(fp, "descricaoCombate=%s\n", m->descricaoCombate);
        fprintf(fp, "habitatSociedade=%s\n", m->habitatSociedade);
        fprintf(fp, "descricaoEcologia=%s\n", m->descricaoEcologia);
        fprintf(fp, "[/MONSTRO]\n\n");
    }

    fclose(fp);
    return BEST_OK;
}

int insereMonstro(Bestiario *b, Monstro monstro) {
    if (b == NULL) return BEST_ERRO_VALIDACAO;
    if (b->quantidade >= MAX_MONSTROS) return BEST_CHEIO;
    if (!validaMonstro(&monstro)) return BEST_ERRO_VALIDACAO;
    if (consultaMonstroPorId(b, monstro.id) != NULL) return BEST_ID_DUPLICADO;

    b->monstros[b->quantidade++] = monstro;
    return BEST_OK;
}

Monstro *buscaMonstroPorId(Bestiario *b, int id) {
    if (b == NULL) return NULL;
    for (int i = 0; i < b->quantidade; i++) {
        if (b->monstros[i].id == id) {
            return &b->monstros[i];
        }
    }
    return NULL;
}

const Monstro *consultaMonstroPorId(const Bestiario *b, int id) {
    if (b == NULL) return NULL;
    for (int i = 0; i < b->quantidade; i++) {
        if (b->monstros[i].id == id) {
            return &b->monstros[i];
        }
    }
    return NULL;
}

Monstro *buscaMonstroPorNome(Bestiario *b, const char *nome) {
    if (b == NULL || nome == NULL) return NULL;
    for (int i = 0; i < b->quantidade; i++) {
        if (comparaSemCase(b->monstros[i].nome, nome)) {
            return &b->monstros[i];
        }
    }
    return NULL;
}

int alteraMonstro(Bestiario *b, int id, Monstro novosDados) {
    if (b == NULL) return BEST_ERRO_VALIDACAO;
    Monstro *alvo = buscaMonstroPorId(b, id);
    if (alvo == NULL) return BEST_NAO_ENCONTRADO;
    if (!validaMonstro(&novosDados)) return BEST_ERRO_VALIDACAO;

    if (novosDados.id != id && consultaMonstroPorId(b, novosDados.id) != NULL) {
        return BEST_ID_DUPLICADO;
    }

    *alvo = novosDados;
    return BEST_OK;
}

int removeMonstro(Bestiario *b, int id) {
    if (b == NULL) return BEST_NAO_ENCONTRADO;
    for (int i = 0; i < b->quantidade; i++) {
        if (b->monstros[i].id == id) {
            for (int j = i; j < b->quantidade - 1; j++) {
                b->monstros[j] = b->monstros[j + 1];
            }
            b->quantidade--;
            return BEST_OK;
        }
    }
    return BEST_NAO_ENCONTRADO;
}

void listaMonstros(const Bestiario *b) {
    if (b == NULL) return;
    printf("\n=================== BESTIARIO (%d especies) ===================\n", b->quantidade);
    if (b->quantidade == 0) {
        printf("Nenhum monstro cadastrado no bestiario.\n");
        printf("================================================================\n");
        return;
    }
    char bufDV[24];
    for (int i = 0; i < b->quantidade; i++) {
        const Monstro *m = &b->monstros[i];
        dadoParaTexto(m->dadosVida, bufDV, sizeof(bufDV));
        printf("[ID: %2d] %-22s | CA: %2d | DV: %-6s | XP: %4d | Poder: %2d\n",
               m->id, m->nome, m->classeArmadura, bufDV, m->valorXP, m->poder.poderBase);
    }
    printf("================================================================\n");
}

int viveNoTerreno(const Monstro *m, Terreno terreno) {
    if (m == NULL) return 0;
    for (int i = 0; i < m->quantidadeTerrenos; i++) {
        if (m->terrenos[i] == terreno) {
            return 1;
        }
    }
    return 0;
}

int ativoNoPeriodo(const Monstro *m, Atividade periodo) {
    if (m == NULL) return 0;
    if (periodo == QUALQUER_HORARIO) return 1;
    if (m->atividade == QUALQUER_HORARIO) return 1;
    return (m->atividade == periodo);
}

int listaMonstrosPorTerreno(
    const Bestiario *b,
    Terreno terreno,
    Monstro *resultado[],
    int capacidadeResultado
) {
    if (b == NULL || resultado == NULL || capacidadeResultado <= 0) return 0;
    int encontrados = 0;
    for (int i = 0; i < b->quantidade && encontrados < capacidadeResultado; i++) {
        if (viveNoTerreno(&b->monstros[i], terreno)) {
            resultado[encontrados++] = (Monstro *)&b->monstros[i];
        }
    }
    return encontrados;
}

int listaMonstrosPorAtividade(
    const Bestiario *b,
    Atividade periodo,
    Monstro *resultado[],
    int capacidadeResultado
) {
    if (b == NULL || resultado == NULL || capacidadeResultado <= 0) return 0;
    int encontrados = 0;
    for (int i = 0; i < b->quantidade && encontrados < capacidadeResultado; i++) {
        if (ativoNoPeriodo(&b->monstros[i], periodo)) {
            resultado[encontrados++] = (Monstro *)&b->monstros[i];
        }
    }
    return encontrados;
}
