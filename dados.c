#include "dados.h"
#include <stdlib.h>

int rolaDado(Dado dado) {
    if (!validaDado(dado)) return 0;

    int soma = 0;
    for (int i = 0; i < dado.quantidade; i++) {
        soma += 1 + (rand() % dado.faces);
    }
    return soma + dado.modificador;
}
