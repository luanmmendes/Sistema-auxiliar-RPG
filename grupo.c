#include "grupo.h"
#include <stdio.h>

static int buscaIndicePersonagem(const Personagem *personagens, int qtdPersonagens, int idPersonagem) {
    if (personagens == NULL) return -1;
    for (int i = 0; i < qtdPersonagens; i++) {
        if (personagens[i].ID == idPersonagem) {
            return i;
        }
    }
    return -1;
}

void inicializaGrupo(GrupoAventura *grupo) {
    if (grupo == NULL) return;
    grupo->quantidade = 0;
    grupo->poderTotal = 0;
}

int calculaPoderGrupo(GrupoAventura *grupo,
                      const Personagem *personagens,
                      int qtdPersonagens) {
    if (grupo == NULL || personagens == NULL) return 0;

    int soma = 0;
    for (int i = 0; i < grupo->quantidade; i++) {
        int idx = buscaIndicePersonagem(personagens, qtdPersonagens, grupo->idsPersonagens[i]);
        if (idx != -1) {
            soma += calcularPoderTotal(&personagens[idx]);
        }
    }
    grupo->poderTotal = soma;
    return soma;
}

int adicionaPersonagemGrupo(GrupoAventura *grupo,
                            const Personagem *personagens,
                            int qtdPersonagens,
                            int idPersonagem) {
    if (grupo == NULL || personagens == NULL) return GRUPO_INVALIDO;
    if (grupo->quantidade >= MAX_PERSONAGENS_GRUPO) return GRUPO_CHEIO;

    if (buscaIndicePersonagem(personagens, qtdPersonagens, idPersonagem) == -1) {
        return GRUPO_PERSONAGEM_INEXISTENTE;
    }

    for (int i = 0; i < grupo->quantidade; i++) {
        if (grupo->idsPersonagens[i] == idPersonagem) {
            return GRUPO_ID_REPETIDO;
        }
    }

    grupo->idsPersonagens[grupo->quantidade++] = idPersonagem;
    calculaPoderGrupo(grupo, personagens, qtdPersonagens);
    return GRUPO_OK;
}

int removePersonagemGrupo(GrupoAventura *grupo,
                          const Personagem *personagens,
                          int qtdPersonagens,
                          int idPersonagem) {
    if (grupo == NULL) return GRUPO_INVALIDO;

    for (int i = 0; i < grupo->quantidade; i++) {
        if (grupo->idsPersonagens[i] == idPersonagem) {
            for (int j = i; j < grupo->quantidade - 1; j++) {
                grupo->idsPersonagens[j] = grupo->idsPersonagens[j + 1];
            }
            grupo->quantidade--;
            calculaPoderGrupo(grupo, personagens, qtdPersonagens);
            return GRUPO_OK;
        }
    }
    return GRUPO_NAO_ENCONTRADO;
}

void exibeGrupo(const GrupoAventura *grupo,
                const Personagem *personagens,
                int qtdPersonagens) {
    if (grupo == NULL) return;

    printf("\n============== GRUPO DE AVENTURA (%d/%d) ==============\n",
           grupo->quantidade, MAX_PERSONAGENS_GRUPO);

    if (grupo->quantidade == 0) {
        printf("O grupo esta vazio.\n");
        printf("Poder Total do Grupo: 0\n");
        printf("======================================================\n");
        return;
    }

    int soma = 0;
    for (int i = 0; i < grupo->quantidade; i++) {
        int idx = buscaIndicePersonagem(personagens, qtdPersonagens, grupo->idsPersonagens[i]);
        if (idx != -1) {
            int poderP = calcularPoderTotal(&personagens[idx]);
            soma += poderP;
            printf("[%d] ID: %d | Nome: %-20s | Nivel: %2d | Poder Total: %d\n",
                   i + 1, personagens[idx].ID, personagens[idx].nome,
                   personagens[idx].Nivel, poderP);
        }
    }
    printf("Poder Total do Grupo: %d\n", soma);
    printf("======================================================\n");
}
