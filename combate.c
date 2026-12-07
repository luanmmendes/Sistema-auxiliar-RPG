c#include "combate.h"
#include "dados.h"
#include <stdio.h>
#include <stdlib.h>

static Personagem *buscaPersonagemEditavel(Personagem *personagens, int qtdPersonagens, int id) {
    if (personagens == NULL) return NULL;
    for (int i = 0; i < qtdPersonagens; i++) {
        if (personagens[i].ID == id) {
            return &personagens[i];
        }
    }
    return NULL;
}

static void obtemArmaPrincipal(const Personagem *p, const char **nomeArma, Dado *danoArma) {
    *nomeArma = "Desarmado";
    *danoArma = (Dado){1, 2, 0};
    if (p == NULL) return;

    if (p->equipamentos.ocupado[MAO_DIREITA] &&
        (p->equipamentos.itens[MAO_DIREITA].categoria == ARMA_UMA_MAO ||
         p->equipamentos.itens[MAO_DIREITA].categoria == ARMA_DUAS_MAOS) &&
        validaDado(p->equipamentos.itens[MAO_DIREITA].dano)) {
        *nomeArma = p->equipamentos.itens[MAO_DIREITA].nome;
        *danoArma = p->equipamentos.itens[MAO_DIREITA].dano;
        return;
    }

    if (p->equipamentos.ocupado[MAO_ESQUERDA] &&
        (p->equipamentos.itens[MAO_ESQUERDA].categoria == ARMA_UMA_MAO ||
         p->equipamentos.itens[MAO_ESQUERDA].categoria == ARMA_DUAS_MAOS) &&
        validaDado(p->equipamentos.itens[MAO_ESQUERDA].dano)) {
        *nomeArma = p->equipamentos.itens[MAO_ESQUERDA].nome;
        *danoArma = p->equipamentos.itens[MAO_ESQUERDA].dano;
    }
}

void inicializaCombate(Combate *combate) {
    if (combate == NULL) return;
    combate->quantidadePersonagens = 0;
    combate->quantidadeMonstros = 0;
    combate->quantidadeOrdem = 0;
    combate->rodadaAtual = 0;
    combate->encerrado = 0;
    combate->vencedor = LADO_NENHUM;
}

int preparaCombate(Combate *combate,
                   Personagem *personagens,
                   int qtdPersonagens,
                   const GrupoAventura *grupo,
                   const Encontro *encontro,
                   const Bestiario *bestiario) {
    if (combate == NULL || personagens == NULL || grupo == NULL || encontro == NULL || bestiario == NULL) {
        return COMB_ERRO_PARAMETRO;
    }
    if (grupo->quantidade <= 0 || grupo->quantidade > MAX_PERSONAGENS_GRUPO) {
        return COMB_SEM_PERSONAGEM_ATIVO;
    }
    if (encontro->quantidadeEspecies <= 0 || encontro->quantidadeEspecies > MAX_ESPECIES_ENCONTRO ||
        encontro->quantidadeMonstros <= 0 || encontro->quantidadeMonstros > MAX_MONSTROS_ENCONTRO) {
        return COMB_ENCONTRO_INVALIDO;
    }

    Combate temp;
    inicializaCombate(&temp);

    int algumAtivo = 0;
    for (int i = 0; i < grupo->quantidade; i++) {
        Personagem *ficha = buscaPersonagemEditavel(personagens, qtdPersonagens, grupo->idsPersonagens[i]);
        if (ficha == NULL) {
            return COMB_ERRO_PARAMETRO;
        }
        int pvMaxTotal = calcularHPTotal(ficha);
        int pvInicial = ficha->HPatual;
        if (pvInicial > pvMaxTotal) pvInicial = pvMaxTotal;
        if (pvInicial < 0) pvInicial = 0;

        PersonagemCombate pc;
        pc.ficha = ficha;
        pc.pontosVidaMaximos = pvMaxTotal;
        pc.pontosVidaAtuais = pvInicial;
        pc.iniciativa = 0;
        pc.estado = (pvInicial > 0) ? COMBATENTE_ATIVO : COMBATENTE_DERROTADO;
        if (pc.estado == COMBATENTE_ATIVO) {
            algumAtivo = 1;
        }
        temp.personagens[temp.quantidadePersonagens++] = pc;
    }

    if (!algumAtivo) {
        return COMB_SEM_PERSONAGEM_ATIVO;
    }

    for (int i = 0; i < encontro->quantidadeEspecies; i++) {
        const Monstro *esp = consultaMonstroPorId(bestiario, encontro->componentes[i].idMonstro);
        int qtd = encontro->componentes[i].quantidade;
        if (esp == NULL || qtd <= 0 || !validaDado(esp->dadosVida)) {
            return COMB_ENCONTRO_INVALIDO;
        }
        if (temp.quantidadeMonstros + qtd > MAX_MONSTROS_ENCONTRO) {
            return COMB_ENCONTRO_INVALIDO;
        }

        for (int ex = 1; ex <= qtd; ex++) {
            int pv = rolaDado(esp->dadosVida);
            if (pv < 1) pv = 1;

            MonstroCombate mc;
            mc.numeroExemplar = ex;
            mc.especie = esp;
            mc.pontosVidaMaximos = pv;
            mc.pontosVidaAtuais = pv;
            mc.iniciativa = 0;
            mc.estado = COMBATENTE_ATIVO;
            temp.monstros[temp.quantidadeMonstros++] = mc;
        }
    }

    if (temp.quantidadeMonstros <= 0) {
        return COMB_ENCONTRO_INVALIDO;
    }

    rolaIniciativas(&temp);
    montaOrdemCombate(&temp);

    *combate = temp;
    return COMB_OK;
}

int contaPersonagensAtivos(const Combate *combate) {
    if (combate == NULL) return 0;
    int ativos = 0;
    for (int i = 0; i < combate->quantidadePersonagens; i++) {
        if (combate->personagens[i].estado == COMBATENTE_ATIVO) {
            ativos++;
        }
    }
    return ativos;
}

int contaMonstrosAtivos(const Combate *combate) {
    if (combate == NULL) return 0;
    int ativos = 0;
    for (int i = 0; i < combate->quantidadeMonstros; i++) {
        if (combate->monstros[i].estado == COMBATENTE_ATIVO) {
            ativos++;
        }
    }
    return ativos;
}

int combateTerminou(Combate *combate) {
    if (combate == NULL) return 1;
    if (combate->encerrado) return 1;

    int persAtivos = contaPersonagensAtivos(combate);
    int monsAtivos = contaMonstrosAtivos(combate);

    if (monsAtivos == 0) {
        combate->encerrado = 1;
        combate->vencedor = LADO_PERSONAGENS;
        return 1;
    }
    if (persAtivos == 0) {
        combate->encerrado = 1;
        combate->vencedor = LADO_MONSTROS;
        return 1;
    }
    if (combate->rodadaAtual >= MAX_RODADAS) {
        combate->encerrado = 1;
        combate->vencedor = LADO_NENHUM;
        return 1;
    }
    return 0;
}

void rolaIniciativas(Combate *combate) {
    if (combate == NULL) return;
    Dado d20 = {1, 20, 0};

    for (int i = 0; i < combate->quantidadePersonagens; i++) {
        int mod = calcularIniciativaTotal(combate->personagens[i].ficha);
        combate->personagens[i].iniciativa = rolaDado(d20) + mod;
    }
    for (int i = 0; i < combate->quantidadeMonstros; i++) {
        combate->monstros[i].iniciativa = rolaDado(d20);
    }
}

static int entradaVemAntes(const Combate *combate, EntradaOrdem a, EntradaOrdem b) {
    if (a.iniciativa != b.iniciativa) {
        return a.iniciativa > b.iniciativa;
    }
    if (a.lado != b.lado) {
        return a.lado == LADO_PERSONAGENS;
    }
    if (a.lado == LADO_PERSONAGENS) {
        return combate->personagens[a.indice].ficha->ID < combate->personagens[b.indice].ficha->ID;
    }
    const MonstroCombate *ma = &combate->monstros[a.indice];
    const MonstroCombate *mb = &combate->monstros[b.indice];
    if (ma->especie->id != mb->especie->id) {
        return ma->especie->id < mb->especie->id;
    }
    return ma->numeroExemplar < mb->numeroExemplar;
}

void montaOrdemCombate(Combate *combate) {
    if (combate == NULL) return;
    combate->quantidadeOrdem = 0;

    for (int i = 0; i < combate->quantidadePersonagens; i++) {
        if (combate->personagens[i].estado == COMBATENTE_ATIVO) {
            EntradaOrdem e = { LADO_PERSONAGENS, i, combate->personagens[i].iniciativa };
            combate->ordem[combate->quantidadeOrdem++] = e;
        }
    }
    for (int i = 0; i < combate->quantidadeMonstros; i++) {
        if (combate->monstros[i].estado == COMBATENTE_ATIVO) {
            EntradaOrdem e = { LADO_MONSTROS, i, combate->monstros[i].iniciativa };
            combate->ordem[combate->quantidadeOrdem++] = e;
        }
    }

    for (int i = 0; i < combate->quantidadeOrdem - 1; i++) {
        for (int j = i + 1; j < combate->quantidadeOrdem; j++) {
            if (entradaVemAntes(combate, combate->ordem[j], combate->ordem[i])) {
                EntradaOrdem tmp = combate->ordem[i];
                combate->ordem[i] = combate->ordem[j];
                combate->ordem[j] = tmp;
            }
        }
    }
}

void exibeOrdem(const Combate *combate) {
    if (combate == NULL) return;
    printf("\n============== ORDEM DE INICIATIVA (%d combatentes) ==============\n",
           combate->quantidadeOrdem);
    for (int i = 0; i < combate->quantidadeOrdem; i++) {
        EntradaOrdem e = combate->ordem[i];
        if (e.lado == LADO_PERSONAGENS) {
            const PersonagemCombate *pc = &combate->personagens[e.indice];
            printf("[%2d] [Personagem] %-20s | Ini: %2d | PV: %d/%d | %s\n",
                   i + 1, pc->ficha->nome, e.iniciativa, pc->pontosVidaAtuais, pc->pontosVidaMaximos,
                   (pc->estado == COMBATENTE_ATIVO) ? "ATIVO" : "DERROTADO");
        } else {
            const MonstroCombate *mc = &combate->monstros[e.indice];
            printf("[%2d] [Monstro]    %s %d (ID %d) | Ini: %2d | PV: %d/%d | %s\n",
                   i + 1, mc->especie->nome, mc->numeroExemplar, mc->especie->id,
                   e.iniciativa, mc->pontosVidaAtuais, mc->pontosVidaMaximos,
                   (mc->estado == COMBATENTE_ATIVO) ? "ATIVO" : "DERROTADO");
        }
    }
    printf("====================================================================\n");
}

int selecionaPersonagemAlvo(const Combate *combate) {
    if (combate == NULL) return -1;
    int validos[MAX_PERSONAGENS_GRUPO];
    int qtd = 0;
    for (int i = 0; i < combate->quantidadePersonagens; i++) {
        if (combate->personagens[i].estado == COMBATENTE_ATIVO) {
            validos[qtd++] = i;
        }
    }
    if (qtd == 0) return -1;
    return validos[rand() % qtd];
}

int selecionaMonstroAlvo(const Combate *combate) {
    if (combate == NULL) return -1;
    int validos[MAX_MONSTROS_ENCONTRO];
    int qtd = 0;
    for (int i = 0; i < combate->quantidadeMonstros; i++) {
        if (combate->monstros[i].estado == COMBATENTE_ATIVO) {
            validos[qtd++] = i;
        }
    }
    if (qtd == 0) return -1;
    return validos[rand() % qtd];
}

int defesaEquivalenteMonstro(const Monstro *monstro) {
    if (monstro == NULL) return 10;
    return 20 - monstro->classeArmadura;
}

int bonusAtaqueMonstro(const Monstro *monstro) {
    if (monstro == NULL) return 0;
    return 20 - monstro->thac0;
}

int verificaAcerto(int resultadoD20, int bonusAtaque, int defesaAlvo) {
    if (resultadoD20 == 1) return 0;
    if (resultadoD20 == 20) return 1;
    return (resultadoD20 + bonusAtaque) >= defesaAlvo;
}

int aplicaDanoPersonagem(PersonagemCombate *alvo, int dano) {
    if (alvo == NULL) return 0;
    if (dano < 0) dano = 0;

    alvo->pontosVidaAtuais -= dano;
    if (alvo->pontosVidaAtuais <= 0) {
        alvo->pontosVidaAtuais = 0;
        alvo->estado = COMBATENTE_DERROTADO;
    }
    return alvo->pontosVidaAtuais;
}

int aplicaDanoMonstro(MonstroCombate *alvo, int dano) {
    if (alvo == NULL) return 0;
    if (dano < 0) dano = 0;

    alvo->pontosVidaAtuais -= dano;
    if (alvo->pontosVidaAtuais <= 0) {
        alvo->pontosVidaAtuais = 0;
        alvo->estado = COMBATENTE_DERROTADO;
    }
    return alvo->pontosVidaAtuais;
}

int executaAtaquePersonagem(Combate *combate, int atacante, int alvo) {
    if (combate == NULL) return 0;
    if (atacante < 0 || atacante >= combate->quantidadePersonagens) return 0;
    if (alvo < 0 || alvo >= combate->quantidadeMonstros) return 0;

    PersonagemCombate *pc = &combate->personagens[atacante];
    MonstroCombate *mc = &combate->monstros[alvo];
    if (pc->estado != COMBATENTE_ATIVO || mc->estado != COMBATENTE_ATIVO) return 0;

    const char *nomeArma;
    Dado danoArma;
    obtemArmaPrincipal(pc->ficha, &nomeArma, &danoArma);

    int d20 = rolaDado((Dado){1, 20, 0});
    int bonus = calcularAtaqueTotal(pc->ficha);
    int defesa = defesaEquivalenteMonstro(mc->especie);
    int acertou = verificaAcerto(d20, bonus, defesa);

    printf("%s ataca %s %d com %s.\n",
           pc->ficha->nome, mc->especie->nome, mc->numeroExemplar, nomeArma);
    printf("Dado: %d. Bonus: %d. Total: %d. Defesa: %d. %s.\n",
           d20, bonus, d20 + bonus, defesa, acertou ? "ACERTO" : "ERROU");

    if (acertou) {
        int dano = rolaDado(danoArma);
        if (dano < 0) dano = 0;
        aplicaDanoMonstro(mc, dano);
        printf("Dano: %d. %s %d ficou com %d/%d PV.\n",
               dano, mc->especie->nome, mc->numeroExemplar,
               mc->pontosVidaAtuais, mc->pontosVidaMaximos);
        if (mc->estado == COMBATENTE_DERROTADO) {
            printf("%s %d foi derrotado.\n", mc->especie->nome, mc->numeroExemplar);
        }
    }
    return acertou;
}

int executaAtaquesMonstro(Combate *combate, int atacante, int alvo) {
    if (combate == NULL) return 0;
    if (atacante < 0 || atacante >= combate->quantidadeMonstros) return 0;
    if (alvo < 0 || alvo >= combate->quantidadePersonagens) return 0;

    MonstroCombate *mc = &combate->monstros[atacante];
    PersonagemCombate *pc = &combate->personagens[alvo];
    if (mc->estado != COMBATENTE_ATIVO || pc->estado != COMBATENTE_ATIVO) return 0;

    if (mc->especie->quantidadeAtaquesEspeciais > 0) {
        printf("ALERTA: %s %d possui ataques especiais (%s: %s) nao automatizados.\n",
               mc->especie->nome, mc->numeroExemplar,
               tipoEspecialParaTexto(mc->especie->ataquesEspeciais[0].tipo),
               mc->especie->ataquesEspeciais[0].descricao);
    }

    int acertos = 0;
    int bonus = bonusAtaqueMonstro(mc->especie);
    int defesa = calcularDefesaTotal(pc->ficha);

    for (int i = 0; i < mc->especie->quantidadeAtaques; i++) {
        if (pc->estado != COMBATENTE_ATIVO) {
            break;
        }
        const Ataque *atq = &mc->especie->ataques[i];
        int d20 = rolaDado((Dado){1, 20, 0});
        int acertou = verificaAcerto(d20, bonus, defesa);

        printf("%s %d ataca %s com %s.\n",
               mc->especie->nome, mc->numeroExemplar, pc->ficha->nome, atq->nome);
        printf("Dado: %d. Bonus: %d. Total: %d. Defesa: %d. %s.\n",
               d20, bonus, d20 + bonus, defesa, acertou ? "ACERTO" : "ERROU");

        if (acertou) {
            acertos++;
            int dano = rolaDado(atq->dano);
            if (dano < 0) dano = 0;
            aplicaDanoPersonagem(pc, dano);
            printf("Dano: %d. %s ficou com %d/%d PV.\n",
                   dano, pc->ficha->nome,
                   pc->pontosVidaAtuais, pc->pontosVidaMaximos);
            if (pc->estado == COMBATENTE_DERROTADO) {
                printf("%s foi derrotado.\n", pc->ficha->nome);
            }
        }
    }
    return acertos;
}

int executaTurno(Combate *combate, int posicaoOrdem) {
    if (combate == NULL || combateTerminou(combate)) return 0;
    if (posicaoOrdem < 0 || posicaoOrdem >= combate->quantidadeOrdem) return 0;

    EntradaOrdem ent = combate->ordem[posicaoOrdem];
    if (ent.lado == LADO_PERSONAGENS) {
        if (combate->personagens[ent.indice].estado != COMBATENTE_ATIVO) return 0;
        int alvo = selecionaMonstroAlvo(combate);
        if (alvo == -1) return 0;
        executaAtaquePersonagem(combate, ent.indice, alvo);
    } else {
        if (combate->monstros[ent.indice].estado != COMBATENTE_ATIVO) return 0;
        int alvo = selecionaPersonagemAlvo(combate);
        if (alvo == -1) return 0;
        executaAtaquesMonstro(combate, ent.indice, alvo);
    }

    combateTerminou(combate);
    return 1;
}

int executaRodada(Combate *combate) {
    if (combate == NULL || combateTerminou(combate)) return COMB_JA_ENCERRADO;

    combate->rodadaAtual++;
    printf("\n--- RODADA %d ---\n", combate->rodadaAtual);

    for (int i = 0; i < combate->quantidadeOrdem; i++) {
        if (combateTerminou(combate)) {
            break;
        }
        executaTurno(combate, i);
    }
    combateTerminou(combate);
    return COMB_OK;
}

int executaCombate(Combate *combate) {
    if (combate == NULL) return COMB_ERRO_PARAMETRO;
    if (combate->quantidadePersonagens == 0 || combate->quantidadeMonstros == 0) {
        return COMB_NAO_PREPARADO;
    }

    while (!combateTerminou(combate)) {
        executaRodada(combate);
    }
    return COMB_OK;
}

void exibeEstadoCombate(const Combate *combate) {
    if (combate == NULL) return;
    printf("\n============== ESTADO DO COMBATE (Rodada %d) ==============\n", combate->rodadaAtual);
    printf("Personagens (%d ativos):\n", contaPersonagensAtivos(combate));
    for (int i = 0; i < combate->quantidadePersonagens; i++) {
        const PersonagemCombate *pc = &combate->personagens[i];
        printf("  - %-20s | PV: %3d/%3d | %s\n",
               pc->ficha->nome, pc->pontosVidaAtuais, pc->pontosVidaMaximos,
               (pc->estado == COMBATENTE_ATIVO) ? "ATIVO" : "DERROTADO");
    }
    printf("Monstros (%d ativos):\n", contaMonstrosAtivos(combate));
    for (int i = 0; i < combate->quantidadeMonstros; i++) {
        const MonstroCombate *mc = &combate->monstros[i];
        printf("  - %s %d | PV: %3d/%3d | %s\n",
               mc->especie->nome, mc->numeroExemplar,
               mc->pontosVidaAtuais, mc->pontosVidaMaximos,
               (mc->estado == COMBATENTE_ATIVO) ? "ATIVO" : "DERROTADO");
    }
    printf("==========================================================\n");
}

int calculaXPDerrotados(const Combate *combate) {
    if (combate == NULL) return 0;
    int xp = 0;
    for (int i = 0; i < combate->quantidadeMonstros; i++) {
        if (combate->monstros[i].estado == COMBATENTE_DERROTADO) {
            xp += combate->monstros[i].especie->valorXP;
        }
    }
    return xp;
}

void exibeResumoCombate(const Combate *combate) {
    if (combate == NULL) return;

    printf("\n=================== RESUMO DO COMBATE ===================\n");
    if (combate->vencedor == LADO_PERSONAGENS) {
        printf("Vencedor: PERSONAGENS!\n");
    } else if (combate->vencedor == LADO_MONSTROS) {
        printf("Vencedor: MONSTROS!\n");
    } else {
        printf("Combate encerrado sem vencedor (limite de %d rodadas).\n", MAX_RODADAS);
    }
    printf("Rodadas disputadas: %d\n", combate->rodadaAtual);

    printf("\nPersonagens:\n");
    for (int i = 0; i < combate->quantidadePersonagens; i++) {
        const PersonagemCombate *pc = &combate->personagens[i];
        printf("  - %-20s | PV: %3d/%3d | %s\n",
               pc->ficha->nome, pc->pontosVidaAtuais, pc->pontosVidaMaximos,
               (pc->estado == COMBATENTE_ATIVO) ? "ATIVO" : "DERROTADO");
    }

    printf("\nMonstros:\n");
    for (int i = 0; i < combate->quantidadeMonstros; i++) {
        const MonstroCombate *mc = &combate->monstros[i];
        printf("  - %s %d | PV: %3d/%3d | %s\n",
               mc->especie->nome, mc->numeroExemplar,
               mc->pontosVidaAtuais, mc->pontosVidaMaximos,
               (mc->estado == COMBATENTE_ATIVO) ? "ATIVO" : "DERROTADO");
    }

    printf("\nDerrotados por especie:\n");
    int idsContados[MAX_MONSTROS_ENCONTRO];
    int qtdEspecies = 0;
    for (int i = 0; i < combate->quantidadeMonstros; i++) {
        if (combate->monstros[i].estado != COMBATENTE_DERROTADO) continue;
        int idEsp = combate->monstros[i].especie->id;
        int jaContou = 0;
        for (int k = 0; k < qtdEspecies; k++) {
            if (idsContados[k] == idEsp) { jaContou = 1; break; }
        }
        if (jaContou) continue;
        idsContados[qtdEspecies++] = idEsp;

        int cont = 0;
        for (int j = i; j < combate->quantidadeMonstros; j++) {
            if (combate->monstros[j].estado == COMBATENTE_DERROTADO &&
                combate->monstros[j].especie->id == idEsp) {
                cont++;
            }
        }
        printf("  - %dx %s (XP unitario: %d)\n", cont,
               combate->monstros[i].especie->nome, combate->monstros[i].especie->valorXP);
    }

    printf("\nXP total dos monstros derrotados: %d\n", calculaXPDerrotados(combate));
    printf("=========================================================\n");
}

int atualizaPersonagensAposCombate(const Combate *combate) {
    if (combate == NULL || !combate->encerrado) return COMB_ERRO_PARAMETRO;

    for (int i = 0; i < combate->quantidadePersonagens; i++) {
        Personagem *ficha = combate->personagens[i].ficha;
        if (ficha != NULL) {
            int pv = combate->personagens[i].pontosVidaAtuais;
            int pvMax = combate->personagens[i].pontosVidaMaximos;
            if (pv < 0) pv = 0;
            if (pv > pvMax) pv = pvMax;
            ficha->HPatual = pv;
        }
    }
    return COMB_OK;
}
