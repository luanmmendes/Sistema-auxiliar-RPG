#include "encontro.h"
#include "dados.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void inicializaConjuntoPropostas(ConjuntoPropostas *conjunto) {
    if (conjunto == NULL) return;
    conjunto->quantidade = 0;
    conjunto->indiceEscolhido = -1;
}

int converteTextoDificuldade(const char *texto, Dificuldade *out) {
    if (texto == NULL || out == NULL) return 0;
    if (strcmp(texto, "FACIL") == 0) { *out = FACIL; return 1; }
    if (strcmp(texto, "MEDIA") == 0) { *out = MEDIA; return 1; }
    if (strcmp(texto, "DIFICIL") == 0) { *out = DIFICIL; return 1; }
    return 0;
}

const char *dificuldadeParaTexto(Dificuldade d) {
    switch (d) {
        case FACIL: return "FACIL";
        case MEDIA: return "MEDIA";
        case DIFICIL: return "DIFICIL";
        default: return "DESCONHECIDA";
    }
}

int converteTextoPeriodo(const char *texto, Periodo *out) {
    if (texto == NULL || out == NULL) return 0;
    if (strcmp(texto, "DIA") == 0 || strcmp(texto, "PERIODO_DIA") == 0) {
        *out = PERIODO_DIA;
        return 1;
    }
    if (strcmp(texto, "NOITE") == 0 || strcmp(texto, "PERIODO_NOITE") == 0) {
        *out = PERIODO_NOITE;
        return 1;
    }
    return 0;
}

const char *periodoParaTexto(Periodo p) {
    switch (p) {
        case PERIODO_DIA: return "DIA";
        case PERIODO_NOITE: return "NOITE";
        default: return "DESCONHECIDO";
    }
}

void calculaFaixaDificuldade(int poderGrupo,
                             Dificuldade dificuldade,
                             int *minimo, int *maximo) {
    if (minimo == NULL || maximo == NULL) return;

    int pMin = 0;
    int pMax = 0;
    switch (dificuldade) {
        case FACIL:
            pMin = 60;
            pMax = 80;
            break;
        case MEDIA:
            pMin = 90;
            pMax = 110;
            break;
        case DIFICIL:
            pMin = 120;
            pMax = 150;
            break;
        default:
            *minimo = 0;
            *maximo = 0;
            return;
    }

    *minimo = (poderGrupo * pMin + 99) / 100;
    *maximo = (poderGrupo * pMax) / 100;
}

int monstroCompativel(const Monstro *m, const ContextoEncontro *contexto) {
    if (m == NULL || contexto == NULL) return 0;
    if (!validaMonstro(m)) return 0;
    if (!viveNoTerreno(m, contexto->terreno)) return 0;

    Atividade ativNecessaria = (contexto->periodo == PERIODO_DIA) ? DIURNO : NOTURNO;
    if (!ativoNoPeriodo(m, ativNecessaria)) return 0;

    return 1;
}

int filtraCandidatos(const Bestiario *b,
                     const ContextoEncontro *contexto,
                     ListaCandidatos *saida) {
    if (b == NULL || contexto == NULL || saida == NULL) return 0;
    saida->quantidade = 0;

    for (int i = 0; i < b->quantidade && saida->quantidade < MAX_CANDIDATOS; i++) {
        if (monstroCompativel(&b->monstros[i], contexto)) {
            saida->itens[saida->quantidade++] = &b->monstros[i];
        }
    }
    return saida->quantidade;
}

int poderIndividualContextual(const Monstro *m, const ContextoEncontro *contexto) {
    if (m == NULL || contexto == NULL) return 1;

    int modTerreno = 0;
    if (contexto->terreno >= 0 && contexto->terreno < MAX_TERRENOS &&
        m->poder.terrenoModAtivo[contexto->terreno]) {
        modTerreno = m->poder.modTerreno[contexto->terreno];
    }

    int modPeriodo = (contexto->periodo == PERIODO_DIA) ? m->poder.modDia : m->poder.modNoite;
    int individual = m->poder.poderBase + modTerreno + modPeriodo;
    if (individual < 1) {
        individual = 1;
    }
    return individual;
}

int poderComponente(const Monstro *m, int quantidade, const ContextoEncontro *contexto) {
    if (m == NULL || contexto == NULL || quantidade <= 0) return 0;

    int individual = poderIndividualContextual(m, contexto);
    int bonusAdic = (quantidade - 1) * m->poder.bonusPorAdicional;
    int bonusGrupo = 0;
    if (m->poder.limiteGrupoGrande > 0 && quantidade >= m->poder.limiteGrupoGrande) {
        bonusGrupo = m->poder.bonusGrupoGrande;
    }
    return quantidade * individual + bonusAdic + bonusGrupo;
}

int calculaPoderEncontro(Encontro *e, const Bestiario *b, const ContextoEncontro *contexto) {
    if (e == NULL || b == NULL || contexto == NULL) return 0;

    int total = 0;
    for (int i = 0; i < e->quantidadeEspecies; i++) {
        const Monstro *m = consultaMonstroPorId(b, e->componentes[i].idMonstro);
        if (m != NULL) {
            e->componentes[i].poderCalculado = poderComponente(m, e->componentes[i].quantidade, contexto);
            total += e->componentes[i].poderCalculado;
        }
    }
    e->poderTotal = total;
    return total;
}

static int pesoFrequencia(Frequencia f) {
    switch (f) {
        case MUITO_RARO: return 1;
        case RARO: return 2;
        case INCOMUM: return 4;
        case COMUM: return 8;
        case MUITO_COMUM: return 12;
        default: return 1;
    }
}

const Monstro *sorteiaMonstroPonderado(const ListaCandidatos *candidatos) {
    if (candidatos == NULL || candidatos->quantidade <= 0) return NULL;

    int somaPesos = 0;
    for (int i = 0; i < candidatos->quantidade; i++) {
        somaPesos += pesoFrequencia(candidatos->itens[i]->frequencia);
    }
    if (somaPesos <= 0) return NULL;

    int sorteado = rand() % somaPesos;
    int acumulado = 0;
    for (int i = 0; i < candidatos->quantidade; i++) {
        acumulado += pesoFrequencia(candidatos->itens[i]->frequencia);
        if (sorteado < acumulado) {
            return candidatos->itens[i];
        }
    }
    return candidatos->itens[candidatos->quantidade - 1];
}

int tentaGerarEncontro(const Bestiario *b,
                       const ListaCandidatos *candidatos,
                       const ContextoEncontro *contexto,
                       int poderMinimo, int poderMaximo,
                       Encontro *saida) {
    if (b == NULL || candidatos == NULL || contexto == NULL || saida == NULL) return 0;
    if (candidatos->quantidade <= 0 || poderMinimo > poderMaximo) return 0;

    Encontro temp;
    temp.quantidadeEspecies = 0;
    temp.quantidadeMonstros = 0;
    temp.poderTotal = 0;

    for (int passo = 0; passo < MAX_ESPECIES_ENCONTRO * 2; passo++) {
        const Monstro *m = sorteiaMonstroPonderado(candidatos);
        if (m == NULL) return 0;

        int qtd = rolaDado(m->numeroEncontrado);
        if (qtd <= 0) return 0;

        if (temp.quantidadeMonstros + qtd > MAX_MONSTROS_ENCONTRO) {
            return 0;
        }

        int idxExistente = -1;
        for (int i = 0; i < temp.quantidadeEspecies; i++) {
            if (temp.componentes[i].idMonstro == m->id) {
                idxExistente = i;
                break;
            }
        }

        if (idxExistente != -1) {
            temp.componentes[idxExistente].quantidade += qtd;
            temp.quantidadeMonstros += qtd;
        } else {
            if (temp.quantidadeEspecies >= MAX_ESPECIES_ENCONTRO) {
                return 0;
            }
            int idx = temp.quantidadeEspecies;
            temp.componentes[idx].idMonstro = m->id;
            temp.componentes[idx].quantidade = qtd;
            temp.componentes[idx].poderCalculado = 0;
            temp.quantidadeEspecies++;
            temp.quantidadeMonstros += qtd;
        }

        int poder = calculaPoderEncontro(&temp, b, contexto);
        if (poder > poderMaximo) {
            return 0;
        }
        if (poder >= poderMinimo && poder <= poderMaximo) {
            *saida = temp;
            return 1;
        }
    }

    return 0;
}

int encontrosIguais(const Encontro *a, const Encontro *b) {
    if (a == NULL || b == NULL) return 0;
    if (a->quantidadeEspecies != b->quantidadeEspecies) return 0;

    for (int i = 0; i < a->quantidadeEspecies; i++) {
        int achou = 0;
        for (int j = 0; j < b->quantidadeEspecies; j++) {
            if (a->componentes[i].idMonstro == b->componentes[j].idMonstro &&
                a->componentes[i].quantidade == b->componentes[j].quantidade) {
                achou = 1;
                break;
            }
        }
        if (!achou) return 0;
    }
    return 1;
}

int geraPropostas(const Bestiario *b,
                  const GrupoAventura *grupo,
                  const ContextoEncontro *contexto,
                  ConjuntoPropostas *saida) {
    if (b == NULL || grupo == NULL || contexto == NULL || saida == NULL) {
        return ENC_ERRO_PARAMETRO;
    }

    inicializaConjuntoPropostas(saida);

    if (grupo->quantidade <= 0) return ENC_GRUPO_VAZIO;
    if (grupo->poderTotal <= 0) return ENC_PODER_INVALIDO;

    ListaCandidatos candidatos;
    if (filtraCandidatos(b, contexto, &candidatos) == 0) {
        return ENC_SEM_CANDIDATOS;
    }

    int poderMinimo = 0;
    int poderMaximo = 0;
    calculaFaixaDificuldade(grupo->poderTotal, contexto->dificuldade, &poderMinimo, &poderMaximo);

    for (int p = 0; p < NUM_PROPOSTAS; p++) {
        int gerou = 0;
        for (int tent = 0; tent < MAX_TENTATIVAS_PROPOSTA; tent++) {
            Encontro candidato;
            if (tentaGerarEncontro(b, &candidatos, contexto, poderMinimo, poderMaximo, &candidato)) {
                int repetido = 0;
                for (int j = 0; j < saida->quantidade; j++) {
                    if (encontrosIguais(&candidato, &saida->propostas[j])) {
                        repetido = 1;
                        break;
                    }
                }
                if (!repetido) {
                    saida->propostas[saida->quantidade++] = candidato;
                    gerou = 1;
                    break;
                }
            }
        }
        if (!gerou) {
            return ENC_LIMITE_TENTATIVAS;
        }
    }

    return ENC_OK;
}

int escolheProposta(ConjuntoPropostas *conjunto, int opcao) {
    if (conjunto == NULL || conjunto->quantidade <= 0) return ENC_OPCAO_INVALIDA;
    if (opcao < 1 || opcao > conjunto->quantidade) return ENC_OPCAO_INVALIDA;

    conjunto->indiceEscolhido = opcao - 1;
    return ENC_OK;
}

void exibeEncontro(const Encontro *e, const Bestiario *b) {
    if (e == NULL || b == NULL) return;

    printf("  Total de criaturas: %d | Poder do encontro: %d\n",
           e->quantidadeMonstros, e->poderTotal);
    for (int i = 0; i < e->quantidadeEspecies; i++) {
        const Monstro *m = consultaMonstroPorId(b, e->componentes[i].idMonstro);
        const char *nome = (m != NULL) ? m->nome : "Desconhecido";
        printf("    - %dx %s (ID %d) [Poder componente: %d]\n",
               e->componentes[i].quantidade,
               nome,
               e->componentes[i].idMonstro,
               e->componentes[i].poderCalculado);
    }
}
