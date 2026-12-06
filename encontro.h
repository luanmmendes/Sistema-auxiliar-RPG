#ifndef ENCONTRO_H
#define ENCONTRO_H

#include "monstro.h"
#include "bestiario.h"
#include "grupo.h"

#define MAX_CANDIDATOS MAX_MONSTROS
#define MAX_ESPECIES_ENCONTRO 4
#define MAX_MONSTROS_ENCONTRO 50
#define NUM_PROPOSTAS 3
#define MAX_TENTATIVAS_PROPOSTA 500

enum Dificuldade {
    FACIL,
    MEDIA,
    DIFICIL
};
typedef enum Dificuldade Dificuldade;

enum Periodo {
    PERIODO_DIA,
    PERIODO_NOITE
};
typedef enum Periodo Periodo;

enum StatusEncontro {
    ENC_OK = 0,
    ENC_GRUPO_VAZIO = -1,
    ENC_PODER_INVALIDO = -2,
    ENC_SEM_CANDIDATOS = -3,
    ENC_LIMITE_TENTATIVAS = -4,
    ENC_OPCAO_INVALIDA = -5,
    ENC_ERRO_PARAMETRO = -6
};
typedef enum StatusEncontro StatusEncontro;

typedef struct {
    Terreno terreno;
    Periodo periodo;
    Dificuldade dificuldade;
} ContextoEncontro;

typedef struct {
    const Monstro *itens[MAX_CANDIDATOS];
    int quantidade;
} ListaCandidatos;

typedef struct {
    int idMonstro;
    int quantidade;
    int poderCalculado;
} ComponenteEncontro;

typedef struct {
    ComponenteEncontro componentes[MAX_ESPECIES_ENCONTRO];
    int quantidadeEspecies;
    int quantidadeMonstros;
    int poderTotal;
} Encontro;

typedef struct {
    Encontro propostas[NUM_PROPOSTAS];
    int quantidade;
    int indiceEscolhido;
} ConjuntoPropostas;

void inicializaConjuntoPropostas(ConjuntoPropostas *conjunto);

void calculaFaixaDificuldade(int poderGrupo,
                             Dificuldade dificuldade,
                             int *minimo, int *maximo);

int monstroCompativel(const Monstro *m,
                      const ContextoEncontro *contexto);

int filtraCandidatos(const Bestiario *b,
                     const ContextoEncontro *contexto,
                     ListaCandidatos *saida);

int poderIndividualContextual(const Monstro *m,
                              const ContextoEncontro *contexto);

int poderComponente(const Monstro *m, int quantidade,
                    const ContextoEncontro *contexto);

int calculaPoderEncontro(Encontro *e, const Bestiario *b,
                         const ContextoEncontro *contexto);

const Monstro *sorteiaMonstroPonderado(const ListaCandidatos *candidatos);

int tentaGerarEncontro(const Bestiario *b,
                       const ListaCandidatos *candidatos,
                       const ContextoEncontro *contexto,
                       int poderMinimo, int poderMaximo,
                       Encontro *saida);

int encontrosIguais(const Encontro *a, const Encontro *b);

int geraPropostas(const Bestiario *b,
                  const GrupoAventura *grupo,
                  const ContextoEncontro *contexto,
                  ConjuntoPropostas *saida);

int escolheProposta(ConjuntoPropostas *conjunto, int opcao);

void exibeEncontro(const Encontro *e, const Bestiario *b);

int converteTextoDificuldade(const char *texto, Dificuldade *out);
const char *dificuldadeParaTexto(Dificuldade d);

int converteTextoPeriodo(const char *texto, Periodo *out);
const char *periodoParaTexto(Periodo p);

#endif
