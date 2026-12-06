#include "interface.h"
#include "personagem.h"
#include "item.h"
#include "bestiario.h"
#include "grupo.h"
#include "encontro.h"
#include "combate.h"

#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#define CAPACIDADE 20
#define CAPACIDADE_ITENS 50
// comando para rodar o codigo gcc -Wall *.c
int main(void)
{
    srand((unsigned int)time(NULL));
    int opcaoMenuPrincipal, opcaoPersonagem, opcaoBestiario, opcaoEncontro, opcaoCombate;
    int id, menuInventario;
    Personagem *p = iniciarPersonagem(CAPACIDADE);
    int quantidade = 0;

    GrupoAventura grupo;
    inicializaGrupo(&grupo);
    ContextoEncontro contexto;
    int contextoDefinido = 0;
    ConjuntoPropostas propostas;
    inicializaConjuntoPropostas(&propostas);

    Combate combate;
    inicializaCombate(&combate);
    int combatePreparado = 0;
    int fichasAtualizadas = 0;

    Bestiario bestiario;
    inicializaBestiario(&bestiario);
    if (carregaBestiario(&bestiario, "bestiario.txt") == BEST_OK)
    {
        printf("Bestiario carregado com sucesso: %d especies.\n", bestiario.quantidade);
    }
    else
    {
        printf("Aviso: nao foi possivel carregar 'bestiario.txt' completamente. Bestiario iniciado com %d especies.\n",
               bestiario.quantidade);
    }

    do
    {
        opcaoMenuPrincipal = menu();

        switch (opcaoMenuPrincipal)
        {
        case 1:
            do
            {
                opcaoPersonagem = menuPersonagem();

                switch (opcaoPersonagem)
                {
                case 1:
                    if (quantidade >= CAPACIDADE)
                    {
                        printf("Capacidade maxima de %d personagens atingida!\n", CAPACIDADE);
                        break;
                    }
                    {
                        Personagem novo = p[quantidade];
                        cadastrarPersonagem(&novo);
                        if (verificaID(p, quantidade, novo.ID))
                        {
                            printf("Ja existe um personagem com o ID %d! Operacao recusada, cadastro inalterado.\n", novo.ID);
                            break;
                        }
                        p[quantidade] = novo;
                        quantidade++;
                        printf("Personagem cadastrado com sucesso! Total: %d\n", quantidade);
                    }
                    break;
                case 2:
                    printf("qual o ID do personagem que você deseja buscar? ");
                    scanf("%d", &id);
                    listaID(p, quantidade, id);
                    break;
                case 3:
                    printf("qual o ID do personagem que você deseja alterar? ");
                    scanf("%d", &id);
                    alterarPersonagem(p, id, quantidade);
                    break;
                case 4:
                    printf("qual o ID do personagem que você deseja deletar? ");
                    scanf("%d", &id);
                    removerPersonagem(p, &quantidade, id);
                    break;
                case 5:
                    listaPersonagens(p, quantidade);
                    break;
                case 6:
                {
                    printf("Qual o ID do personagem cujo inventario deseja administrar? ");
                    scanf("%d", &id);
                    int pos = -1;
                    for (int k = 0; k < quantidade; k++)
                    {
                        if (p[k].ID == id) { pos = k; break; }
                    }
                    if (pos == -1)
                    {
                        printf("Personagem com ID %d nao encontrado!\n", id);
                        break;
                    }
                    do
                    {
                        menuInventario = interfaceInventario();
                        switch (menuInventario)
                        {
                        case 1:
                        {
                            Item itemTemp;
                            cadastrarItem(&itemTemp);
                            if (itemIDEmUso(&p[pos], itemTemp.ID))
                            {
                                printf("Ja existe um item com o ID %d neste personagem (inventario ou equipado)! Operacao recusada.\n", itemTemp.ID);
                                break;
                            }
                            adicionarItemInventario(&p[pos].inventario, itemTemp);
                            break;
                        }
                        case 2:
                        {
                            int idItem;
                            printf("Digite o ID do item que deseja consultar: ");
                            scanf("%d", &idItem);
                            int idx = buscarItemInventario(&p[pos].inventario, idItem);
                            if (idx != -1)
                            {
                                printf("Item encontrado:\n");
                                printf("  [ID: %d] %s | Espacos: %d | Atq: %+d | Def: %+d | Vida: %+d | Ini: %+d | Poder: %d\n",
                                       p[pos].inventario.itens[idx].ID,
                                       p[pos].inventario.itens[idx].nome,
                                       p[pos].inventario.itens[idx].espacosGastos,
                                       p[pos].inventario.itens[idx].bonusAtaque,
                                       p[pos].inventario.itens[idx].bonusDefesa,
                                       p[pos].inventario.itens[idx].bonusVida,
                                       p[pos].inventario.itens[idx].bonusIniciativa,
                                       p[pos].inventario.itens[idx].poder);
                            }
                            else
                            {
                                printf("Item com ID %d nao encontrado no inventario!\n", idItem);
                            }
                            break;
                        }
                        case 3:
                        {
                            int idItem;
                            printf("Digite o ID do item que deseja remover: ");
                            scanf("%d", &idItem);
                            removerItemInventario(&p[pos].inventario, idItem, NULL);
                            break;
                        }
                        case 4:
                            listarInventario(&p[pos].inventario);
                            break;
                        case 0:
                            printf("Retornando ao menu principal...\n");
                            break;
                        default:
                            printf("Digite um numero valido!\n");
                            break;
                        }
                    } while (menuInventario != 0);
                    break;
                }
                case 7:
                {
                    printf("Qual o ID do personagem para consultar equipamentos? ");
                    scanf("%d", &id);
                    int pos = -1;
                    for (int k = 0; k < quantidade; k++)
                    {
                        if (p[k].ID == id) { pos = k; break; }
                    }
                    if (pos == -1)
                    {
                        printf("Personagem com ID %d nao encontrado!\n", id);
                        break;
                    }
                    exibeEquipamentosPersonagem(&p[pos]);
                    break;
                }
                case 8:
                {
                    printf("Qual o ID do personagem que vai equipar o item? ");
                    scanf("%d", &id);
                    int pos = -1;
                    for (int k = 0; k < quantidade; k++)
                    {
                        if (p[k].ID == id) { pos = k; break; }
                    }
                    if (pos == -1)
                    {
                        printf("Personagem com ID %d nao encontrado!\n", id);
                        break;
                    }
                    listarInventario(&p[pos].inventario);
                    if (p[pos].inventario.quantidade > 0)
                    {
                        int idItem;
                        printf("Digite o ID do item que deseja equipar: ");
                        scanf("%d", &idItem);
                        exibeEquipamentosPersonagem(&p[pos]);
                        int slotEquipar;
                        printf("Digite o numero da posicao onde deseja equipar (1 a 9): ");
                        scanf("%d", &slotEquipar);
                        equiparItem(&p[pos], idItem, slotEquipar - 1);
                    }
                    break;
                }
                case 9:
                {
                    printf("Qual o ID do personagem que vai desequipar o item? ");
                    scanf("%d", &id);
                    int pos = -1;
                    for (int k = 0; k < quantidade; k++)
                    {
                        if (p[k].ID == id) { pos = k; break; }
                    }
                    if (pos == -1)
                    {
                        printf("Personagem com ID %d nao encontrado!\n", id);
                        break;
                    }
                    exibeEquipamentosPersonagem(&p[pos]);
                    int slot;
                    printf("Digite o numero do slot que deseja desequipar (1 a 9): ");
                    scanf("%d", &slot);
                    desequiparItem(&p[pos], slot - 1);
                    break;
                }
                case 10:
                {
                    printf("Qual o ID do personagem para exibir atributos totais? ");
                    scanf("%d", &id);
                    int pos = -1;
                    for (int k = 0; k < quantidade; k++)
                    {
                        if (p[k].ID == id) { pos = k; break; }
                    }
                    if (pos == -1)
                    {
                        printf("Personagem com ID %d nao encontrado!\n", id);
                        break;
                    }
                    printf("\n============ ATRIBUTOS TOTAIS (ID %d: %s) ============\n", p[pos].ID, p[pos].nome);
                    printf("Ataque Total    : %d (Base: %d, Modificador: %+d)\n",
                           calcularAtaqueTotal(&p[pos]), p[pos].Ataque, calcularAtaqueTotal(&p[pos]) - p[pos].Ataque);
                    printf("Defesa Total    : %d (Base: %d, Modificador: %+d)\n",
                           calcularDefesaTotal(&p[pos]), p[pos].Defesa, calcularDefesaTotal(&p[pos]) - p[pos].Defesa);
                    printf("Iniciativa Total: %d (Base: %d, Modificador: %+d)\n",
                           calcularIniciativaTotal(&p[pos]), p[pos].Iniciativa, calcularIniciativaTotal(&p[pos]) - p[pos].Iniciativa);
                    printf("HP Maximo Total : %d (Base: %d, Modificador: %+d) | HP Atual: %d\n",
                           calcularHPTotal(&p[pos]), p[pos].HP, calcularHPTotal(&p[pos]) - p[pos].HP, p[pos].HPatual);
                    printf("Poder Total     : %d (Base: %d, Modificador: %+d)\n",
                           calcularPoderTotal(&p[pos]), p[pos].Poder, calcularPoderTotal(&p[pos]) - p[pos].Poder);
                    printf("======================================================\n");
                    break;
                }
                case 0:
                    printf("Retornando ao menu principal...\n");
                    break;
                default:
                    printf("Digite um número válido!\n");
                    break;
                }
            } while (opcaoPersonagem != 0);
            break;

        case 2:
            do
            {
                opcaoBestiario = menuBestiario();
                switch (opcaoBestiario)
                {
                case 1:
                {
                    int idMonstro;
                    printf("Digite o ID do monstro: ");
                    scanf("%d", &idMonstro);
                    const Monstro *m = consultaMonstroPorId(&bestiario, idMonstro);
                    if (m != NULL)
                    {
                        exibeMonstro(m);
                    }
                    else
                    {
                        printf("Monstro com ID %d nao encontrado!\n", idMonstro);
                    }
                    break;
                }
                case 2:
                {
                    char nomeBusca[50];
                    limpaBuffer();
                    printf("Digite o nome do monstro: ");
                    fgets(nomeBusca, sizeof(nomeBusca), stdin);
                    limpaBarra(nomeBusca);
                    Monstro *m = buscaMonstroPorNome(&bestiario, nomeBusca);
                    if (m != NULL)
                    {
                        exibeMonstro(m);
                    }
                    else
                    {
                        printf("Monstro '%s' nao encontrado!\n", nomeBusca);
                    }
                    break;
                }
                case 3:
                {
                    Monstro novo;
                    lerDadosMonstro(&novo);
                    int st = insereMonstro(&bestiario, novo);
                    if (st == BEST_OK)
                    {
                        printf("Monstro '%s' (ID %d) cadastrado com sucesso! Total: %d\n",
                               novo.nome, novo.id, bestiario.quantidade);
                    }
                    else if (st == BEST_ID_DUPLICADO)
                    {
                        printf("Ja existe um monstro com ID %d! Operacao recusada.\n", novo.id);
                    }
                    else if (st == BEST_CHEIO)
                    {
                        printf("Bestiario cheio (maximo %d monstros)! Operacao recusada.\n", MAX_MONSTROS);
                    }
                    else
                    {
                        printf("Dados invalidos para o monstro! Operacao recusada.\n");
                    }
                    break;
                }
                case 4:
                {
                    int idAlvo;
                    printf("Digite o ID do monstro que deseja alterar: ");
                    scanf("%d", &idAlvo);
                    if (consultaMonstroPorId(&bestiario, idAlvo) == NULL)
                    {
                        printf("Monstro com ID %d nao encontrado!\n", idAlvo);
                        break;
                    }
                    Monstro novosDados;
                    lerDadosMonstro(&novosDados);
                    int st = alteraMonstro(&bestiario, idAlvo, novosDados);
                    if (st == BEST_OK)
                    {
                        printf("Monstro ID %d alterado com sucesso!\n", idAlvo);
                    }
                    else if (st == BEST_ID_DUPLICADO)
                    {
                        printf("O novo ID %d ja esta em uso por outro monstro! Alteracao recusada.\n", novosDados.id);
                    }
                    else
                    {
                        printf("Falha ao alterar monstro (dados invalidos).\n");
                    }
                    break;
                }
                case 5:
                {
                    int idRem;
                    printf("Digite o ID do monstro que deseja remover: ");
                    scanf("%d", &idRem);
                    if (removeMonstro(&bestiario, idRem) == BEST_OK)
                    {
                        printf("Monstro ID %d removido com sucesso! Total: %d\n", idRem, bestiario.quantidade);
                    }
                    else
                    {
                        printf("Monstro com ID %d nao encontrado!\n", idRem);
                    }
                    break;
                }
                case 6:
                    listaMonstros(&bestiario);
                    break;
                case 7:
                {
                    char txtTerreno[40];
                    limpaBuffer();
                    printf("Digite o terreno (CAVERNA, RUINAS, FLORESTA, MONTANHA, PLANICIE, DESERTO, URBANO, PANTANO): ");
                    fgets(txtTerreno, sizeof(txtTerreno), stdin);
                    limpaBarra(txtTerreno);
                    Terreno t;
                    if (!converteTextoTerreno(txtTerreno, &t))
                    {
                        printf("Terreno invalido!\n");
                        break;
                    }
                    Monstro *res[MAX_MONSTROS];
                    int qtd = listaMonstrosPorTerreno(&bestiario, t, res, MAX_MONSTROS);
                    printf("\n=== MONSTROS EM %s (%d encontrados) ===\n", terrenoParaTexto(t), qtd);
                    for (int k = 0; k < qtd; k++)
                    {
                        printf("[ID: %2d] %-22s | CA: %2d | XP: %4d | Poder: %2d\n",
                               res[k]->id, res[k]->nome, res[k]->classeArmadura, res[k]->valorXP, res[k]->poder.poderBase);
                    }
                    break;
                }
                case 8:
                {
                    char txtAtiv[40];
                    limpaBuffer();
                    printf("Digite o periodo de atividade (DIURNO, NOTURNO, QUALQUER_HORARIO): ");
                    fgets(txtAtiv, sizeof(txtAtiv), stdin);
                    limpaBarra(txtAtiv);
                    Atividade a;
                    if (!converteTextoAtividade(txtAtiv, &a))
                    {
                        printf("Periodo de atividade invalido!\n");
                        break;
                    }
                    Monstro *res[MAX_MONSTROS];
                    int qtd = listaMonstrosPorAtividade(&bestiario, a, res, MAX_MONSTROS);
                    printf("\n=== MONSTROS ATIVOS EM %s (%d encontrados) ===\n", atividadeParaTexto(a), qtd);
                    for (int k = 0; k < qtd; k++)
                    {
                        printf("[ID: %2d] %-22s | Atividade: %-16s | Poder: %2d\n",
                               res[k]->id, res[k]->nome, atividadeParaTexto(res[k]->atividade), res[k]->poder.poderBase);
                    }
                    break;
                }
                case 9:
                    if (salvaBestiario(&bestiario, "bestiario-saida.txt") == BEST_OK)
                    {
                        printf("Bestiario salvo com sucesso em 'bestiario-saida.txt' (%d especies)!\n",
                               bestiario.quantidade);
                    }
                    break;
                case 0:
                    printf("Retornando ao menu principal...\n");
                    break;
                default:
                    printf("Digite um numero valido!\n");
                    break;
                }
            } while (opcaoBestiario != 0);
            break;

        case 3:
            do
            {
                opcaoEncontro = menuEncontro();
                switch (opcaoEncontro)
                {
                case 1:
                {
                    int acaoGrupo, idP;
                    printf("1 - Adicionar personagem ao grupo | 2 - Remover personagem do grupo: ");
                    scanf("%d", &acaoGrupo);
                    if (acaoGrupo == 1)
                    {
                        printf("Digite o ID do personagem: ");
                        scanf("%d", &idP);
                        int st = adicionaPersonagemGrupo(&grupo, p, quantidade, idP);
                        if (st == GRUPO_OK)
                        {
                            printf("Personagem ID %d adicionado! Poder total do grupo: %d\n", idP, grupo.poderTotal);
                        }
                        else if (st == GRUPO_CHEIO)
                        {
                            printf("Grupo cheio (maximo %d personagens)!\n", MAX_PERSONAGENS_GRUPO);
                        }
                        else if (st == GRUPO_ID_REPETIDO)
                        {
                            printf("Este personagem ja esta no grupo!\n");
                        }
                        else
                        {
                            printf("Personagem com ID %d nao encontrado!\n", idP);
                        }
                    }
                    else if (acaoGrupo == 2)
                    {
                        printf("Digite o ID do personagem para remover do grupo: ");
                        scanf("%d", &idP);
                        if (removePersonagemGrupo(&grupo, p, quantidade, idP) == GRUPO_OK)
                        {
                            printf("Personagem ID %d removido do grupo! Poder total: %d\n", idP, grupo.poderTotal);
                        }
                        else
                        {
                            printf("Personagem ID %d nao esta no grupo!\n", idP);
                        }
                    }
                    else
                    {
                        printf("Opcao invalida!\n");
                    }
                    break;
                }
                case 2:
                    calculaPoderGrupo(&grupo, p, quantidade);
                    exibeGrupo(&grupo, p, quantidade);
                    break;
                case 3:
                {
                    char txt[40];
                    limpaBuffer();
                    printf("Terreno (CAVERNA, RUINAS, FLORESTA, MONTANHA, PLANICIE, DESERTO, URBANO, PANTANO): ");
                    fgets(txt, sizeof(txt), stdin);
                    limpaBarra(txt);
                    while (!converteTextoTerreno(txt, &contexto.terreno))
                    {
                        printf("Terreno invalido (USE CAIXA ALTA): ");
                        fgets(txt, sizeof(txt), stdin);
                        limpaBarra(txt);
                    }

                    printf("Periodo (DIA, NOITE): ");
                    fgets(txt, sizeof(txt), stdin);
                    limpaBarra(txt);
                    while (!converteTextoPeriodo(txt, &contexto.periodo))
                    {
                        printf("Periodo invalido (DIA ou NOITE): ");
                        fgets(txt, sizeof(txt), stdin);
                        limpaBarra(txt);
                    }

                    printf("Dificuldade (FACIL, MEDIA, DIFICIL): ");
                    fgets(txt, sizeof(txt), stdin);
                    limpaBarra(txt);
                    while (!converteTextoDificuldade(txt, &contexto.dificuldade))
                    {
                        printf("Dificuldade invalida (FACIL, MEDIA ou DIFICIL): ");
                        fgets(txt, sizeof(txt), stdin);
                        limpaBarra(txt);
                    }
                    contextoDefinido = 1;
                    printf("Contexto salvo: %s | %s | %s\n",
                           terrenoParaTexto(contexto.terreno),
                           periodoParaTexto(contexto.periodo),
                           dificuldadeParaTexto(contexto.dificuldade));
                    break;
                }
                case 4:
                {
                    if (!contextoDefinido)
                    {
                        printf("Informe o contexto primeiro (opcao 3)!\n");
                        break;
                    }
                    ListaCandidatos cand;
                    int qtdCand = filtraCandidatos(&bestiario, &contexto, &cand);
                    printf("\n=== MONSTROS ELEGIVEIS (%d encontrados) ===\n", qtdCand);
                    for (int k = 0; k < qtdCand; k++)
                    {
                        printf("[ID: %2d] %-22s | Freq: %-11s | Poder Ind: %d\n",
                               cand.itens[k]->id, cand.itens[k]->nome,
                               frequenciaParaTexto(cand.itens[k]->frequencia),
                               poderIndividualContextual(cand.itens[k], &contexto));
                    }
                    break;
                }
                case 5:
                {
                    if (!contextoDefinido)
                    {
                        printf("Informe o contexto primeiro (opcao 3)!\n");
                        break;
                    }
                    calculaPoderGrupo(&grupo, p, quantidade);
                    int st = geraPropostas(&bestiario, &grupo, &contexto, &propostas);
                    if (st == ENC_GRUPO_VAZIO)
                    {
                        printf("Grupo vazio! Adicione personagens primeiro.\n");
                    }
                    else if (st == ENC_PODER_INVALIDO)
                    {
                        printf("Poder do grupo deve ser positivo!\n");
                    }
                    else if (st == ENC_SEM_CANDIDATOS)
                    {
                        printf("Nenhum monstro elegivel para este terreno e periodo!\n");
                    }
                    else
                    {
                        int minP = 0, maxP = 0;
                        calculaFaixaDificuldade(grupo.poderTotal, contexto.dificuldade, &minP, &maxP);
                        printf("\nFaixa de poder (%s): [%d..%d] (Poder do grupo: %d)\n",
                               dificuldadeParaTexto(contexto.dificuldade), minP, maxP, grupo.poderTotal);
                        if (st == ENC_LIMITE_TENTATIVAS)
                        {
                            printf("Aviso: limite de tentativas atingido (%d proposta(s) gerada(s)).\n",
                                   propostas.quantidade);
                        }
                        for (int k = 0; k < propostas.quantidade; k++)
                        {
                            printf("\n--- Proposta %d ---\n", k + 1);
                            exibeEncontro(&propostas.propostas[k], &bestiario);
                        }
                    }
                    break;
                }
                case 6:
                {
                    if (propostas.quantidade <= 0)
                    {
                        printf("Nenhuma proposta disponivel! Gere propostas primeiro (opcao 5).\n");
                        break;
                    }
                    int esc;
                    printf("Escolha a proposta (1 a %d): ", propostas.quantidade);
                    scanf("%d", &esc);
                    if (escolheProposta(&propostas, esc) == ENC_OK)
                    {
                        printf("Proposta %d selecionada com sucesso!\n", esc);
                    }
                    else
                    {
                        printf("Opcao invalida! Nenhuma alteracao feita.\n");
                    }
                    break;
                }
                case 7:
                    if (propostas.indiceEscolhido < 0 || propostas.indiceEscolhido >= propostas.quantidade)
                    {
                        printf("Nenhuma proposta foi escolhida ainda.\n");
                    }
                    else
                    {
                        printf("\n=== ENCONTRO ESCOLHIDO (Proposta %d) ===\n", propostas.indiceEscolhido + 1);
                        exibeEncontro(&propostas.propostas[propostas.indiceEscolhido], &bestiario);
                    }
                    break;
                case 0:
                    printf("Retornando ao menu principal...\n");
                    break;
                default:
                    printf("Digite um numero valido!\n");
                    break;
                }
            } while (opcaoEncontro != 0);
            break;

        case 4:
            do
            {
                opcaoCombate = menuCombate();
                switch (opcaoCombate)
                {
                case 1:
                {
                    if (propostas.indiceEscolhido < 0 || propostas.indiceEscolhido >= propostas.quantidade)
                    {
                        printf("Nenhum encontro escolhido ainda! Gere e escolha uma proposta no menu Encontros.\n");
                        break;
                    }
                    int st = preparaCombate(&combate, p, quantidade, &grupo,
                                            &propostas.propostas[propostas.indiceEscolhido], &bestiario);
                    if (st == COMB_OK)
                    {
                        combatePreparado = 1;
                        fichasAtualizadas = 0;
                        printf("Combate preparado com sucesso! (%d personagens vs %d monstros)\n",
                               combate.quantidadePersonagens, combate.quantidadeMonstros);
                        exibeOrdem(&combate);
                    }
                    else if (st == COMB_SEM_PERSONAGEM_ATIVO)
                    {
                        printf("Falha na preparacao: o grupo precisa ter ao menos 1 personagem com PV > 0.\n");
                    }
                    else if (st == COMB_ENCONTRO_INVALIDO)
                    {
                        printf("Falha na preparacao: encontro invalido.\n");
                    }
                    else
                    {
                        printf("Falha na preparacao do combate (codigo %d).\n", st);
                    }
                    break;
                }
                case 2:
                    if (!combatePreparado)
                    {
                        printf("Prepare o combate primeiro (opcao 1)!\n");
                        break;
                    }
                    exibeOrdem(&combate);
                    break;
                case 3:
                    if (!combatePreparado)
                    {
                        printf("Prepare o combate primeiro (opcao 1)!\n");
                        break;
                    }
                    if (combate.encerrado)
                    {
                        printf("Este combate ja foi encerrado! Prepare um novo combate.\n");
                        break;
                    }
                    executaRodada(&combate);
                    if (combate.encerrado && !fichasAtualizadas)
                    {
                        atualizaPersonagensAposCombate(&combate);
                        fichasAtualizadas = 1;
                        exibeResumoCombate(&combate);
                    }
                    break;
                case 4:
                    if (!combatePreparado)
                    {
                        printf("Prepare o combate primeiro (opcao 1)!\n");
                        break;
                    }
                    if (combate.encerrado)
                    {
                        printf("Este combate ja foi encerrado! Prepare um novo combate.\n");
                        break;
                    }
                    executaCombate(&combate);
                    if (combate.encerrado && !fichasAtualizadas)
                    {
                        atualizaPersonagensAposCombate(&combate);
                        fichasAtualizadas = 1;
                    }
                    exibeResumoCombate(&combate);
                    break;
                case 5:
                    if (!combatePreparado)
                    {
                        printf("Prepare o combate primeiro (opcao 1)!\n");
                        break;
                    }
                    exibeEstadoCombate(&combate);
                    break;
                case 6:
                    if (!combatePreparado)
                    {
                        printf("Nenhum combate preparado/executado ainda.\n");
                        break;
                    }
                    exibeResumoCombate(&combate);
                    break;
                case 0:
                    printf("Retornando ao menu principal...\n");
                    break;
                default:
                    printf("Digite um numero valido!\n");
                    break;
                }
            } while (opcaoCombate != 0);
            break;

        case 0:
            printf("Encerrando o programa...\n");
            break;

        default:
            printf("Digite um número válido!\n");
            break;
        }
    } while (opcaoMenuPrincipal != 0);

    free(p);
    return 0;
}
