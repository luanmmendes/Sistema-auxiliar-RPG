#ifndef GRUPO_H
#define GRUPO_H

#include "personagem.h"

#define MAX_PERSONAGENS_GRUPO 6

enum StatusGrupo {
    GRUPO_OK = 0,
    GRUPO_CHEIO = -1,
    GRUPO_ID_REPETIDO = -2,
    GRUPO_PERSONAGEM_INEXISTENTE = -3,
    GRUPO_NAO_ENCONTRADO = -4,
    GRUPO_INVALIDO = -5
};
typedef enum StatusGrupo StatusGrupo;

typedef struct {
    int idsPersonagens[MAX_PERSONAGENS_GRUPO];
    int quantidade;
    int poderTotal;
} GrupoAventura;

void inicializaGrupo(GrupoAventura *grupo);
int adicionaPersonagemGrupo(GrupoAventura *grupo,
                            const Personagem *personagens,
                            int qtdPersonagens,
                            int idPersonagem);
int removePersonagemGrupo(GrupoAventura *grupo,
                          const Personagem *personagens,
                          int qtdPersonagens,
                          int idPersonagem);
int calculaPoderGrupo(GrupoAventura *grupo,
                      const Personagem *personagens,
                      int qtdPersonagens);
void exibeGrupo(const GrupoAventura *grupo,
                const Personagem *personagens,
                int qtdPersonagens);

#endif
