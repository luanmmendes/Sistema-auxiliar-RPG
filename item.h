#ifndef ITEM_H
#define ITEM_H
#include "monstro.h"

enum tipoItem{
    ELMO,
    PEITORAL, 
    MANOPLAS ,
    CALCA, 
    BOTAS, 
    ANEL, 
    COLAR,
    CINTO,
    ARMA_UMA_MAO,
    ARMA_DUAS_MAOS
};
enum equipadoEm{
    CABECA,
    PEITO,
    BRACOS,
    PERNAS, 
    PES,
    MAO_DIREITA,
    MAO_ESQUERDA,
    ACESSORIO1,
    ACESSORIO2,
};

typedef struct Item
{
    int ID;
    char nome[50];
    enum tipoItem categoria;
    enum equipadoEm equipado;
    int espacosGastos;
    int bonusAtaque;
    int bonusDefesa;
    int bonusVida;
    int bonusIniciativa;
    int poder;
    Dado dano;

}Item;
Item* iniciarItem(int capacidadeMax);
Item cadastrarItem(Item *itens);


#endif