#ifndef BESTIARIO_H
#define BESTIARIO_H

#include "monstro.h"

#define MAX_MONSTROS 100

enum StatusBestiario {
    BEST_OK = 0,
    BEST_ERRO_ARQUIVO = -1,
    BEST_ERRO_FORMATO = -2,
    BEST_ERRO_VALIDACAO = -3,
    BEST_ERRO_INCOMPLETO = -4,
    BEST_CHEIO = -5,
    BEST_ID_DUPLICADO = -6,
    BEST_NAO_ENCONTRADO = -7
};
typedef enum StatusBestiario StatusBestiario;

typedef struct {
    Monstro monstros[MAX_MONSTROS];
    int quantidade;
} Bestiario;

void inicializaBestiario(Bestiario *b);
int carregaBestiario(Bestiario *b, const char *nomeArquivo);
int salvaBestiario(const Bestiario *b, const char *nomeArquivo);

int insereMonstro(Bestiario *b, Monstro monstro);
Monstro *buscaMonstroPorId(Bestiario *b, int id);
const Monstro *consultaMonstroPorId(const Bestiario *b, int id);
Monstro *buscaMonstroPorNome(Bestiario *b, const char *nome);
int alteraMonstro(Bestiario *b, int id, Monstro novosDados);
int removeMonstro(Bestiario *b, int id);
void listaMonstros(const Bestiario *b);

int viveNoTerreno(const Monstro *m, Terreno terreno);
int ativoNoPeriodo(const Monstro *m, Atividade periodo);
int listaMonstrosPorTerreno(
    const Bestiario *b,
    Terreno terreno,
    Monstro *resultado[],
    int capacidadeResultado
);
int listaMonstrosPorAtividade(
    const Bestiario *b,
    Atividade periodo,
    Monstro *resultado[],
    int capacidadeResultado
);

#endif
