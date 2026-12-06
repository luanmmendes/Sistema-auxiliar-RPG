//Dedicado ao menu
#include "interface.h"
#include <stdlib.h>
#include <stdio.h>

int menu(){
    int valor;
    printf("\n============================= MENU PRINCIPAL ======================\n");   
    printf("1 - Personagens\n");
    printf("2 - Bestiario\n");
    printf("3 - Encontros\n");
    printf("4 - Combate\n");
    printf("0 - Encerrar\n");
    printf("===================================================================\n");
    printf("Escolha uma opcao: ");
    scanf("%d", &valor);
    return valor;
}

int menuPersonagem(){
    int valor;
    printf("\n======================== MENU DE PERSONAGENS ======================\n");
    printf("1 - Cadastrar personagem\n");
    printf("2 - Consultar personagem por ID\n");
    printf("3 - Alterar personagem\n");
    printf("4 - Remover personagem\n");
    printf("5 - Listar personagens\n");
    printf("6 - Administrar inventário\n");
    printf("7 - Consultar equipamentos\n");
    printf("8 - Equipar item\n");
    printf("9 - Desequipar item\n");
    printf("10 - Exibir atributos totais\n");
    printf("0 - Voltar ao menu principal\n");
    printf("===================================================================\n");
    printf("Escolha uma opcao: ");
    scanf("%d", &valor);
    return valor;
}
int menuBestiario(){
    int valor;
    printf("\n========================= MENU DO BESTIARIO =======================\n");
    printf("1 - Consultar monstro por ID\n");
    printf("2 - Consultar monstro por nome\n");
    printf("3 - Cadastrar monstro\n");
    printf("4 - Alterar monstro\n");
    printf("5 - Remover monstro\n");
    printf("6 - Listar monstros\n");
    printf("7 - Filtrar por terreno\n");
    printf("8 - Filtrar por periodo de atividade\n");
    printf("9 - Salvar bestiario\n");
    printf("0 - Voltar ao menu principal\n");
    printf("===================================================================\n");
    printf("Escolha uma opcao: ");
    scanf("%d", &valor);
    return valor;
}

int menuEncontro(){
    int valor;
    printf("\n========================= MENU DE ENCONTROS =======================\n");
    printf("1 - Selecionar personagens do grupo\n");
    printf("2 - Exibir grupo e poder total\n");
    printf("3 - Informar terreno, periodo e dificuldade\n");
    printf("4 - Exibir monstros elegiveis\n");
    printf("5 - Gerar tres propostas\n");
    printf("6 - Escolher proposta do Mestre\n");
    printf("7 - Exibir encontro escolhido\n");
    printf("0 - Voltar ao menu principal\n");
    printf("===================================================================\n");
    printf("Escolha uma opcao: ");
    scanf("%d", &valor);
    return valor;
}

int menuCombate(){
    int valor;
    printf("\n========================== MENU DE COMBATE ========================\n");
    printf("1 - Preparar combate com o encontro escolhido\n");
    printf("2 - Exibir participantes e ordem\n");
    printf("3 - Executar uma rodada\n");
    printf("4 - Executar ate o encerramento\n");
    printf("5 - Exibir estado atual\n");
    printf("6 - Exibir resumo do ultimo combate\n");
    printf("0 - Voltar ao menu principal\n");
    printf("===================================================================\n");
    printf("Escolha uma opcao: ");
    scanf("%d", &valor);
    return valor;
}

int interfaceInventario(){
    int valor;
    printf("\n=========================== INVENTARIO ===========================\n");
    printf("1 - Cadastrar item no inventario\n");
    printf("2 - Consultar item por ID\n");
    printf("3 - Remover item do inventario\n");
    printf("4 - Listar itens e ocupacao\n");
    printf("0 - Voltar ao menu principal\n");
    printf("==================================================================\n");
    printf("Escolha uma opcao: ");
    scanf("%d", &valor);
    return valor;
}
// funções de limpeza:
//scanf sempre vai ler somente os valores brutos do que você digitar, portanto, ele guarda no buffer do teclado o \n necessitando de uma função para limpá-lo e nao carregar o \n para o fgets, que busca tudo que está no buffer do teclado.
//o fgets, por outro lado, como dito acima, ele guarda os valores diretamente numa variavel, de forma que se você digitar por exemplo nome: luan ele vai receber 'l','u','a','n','\n','\0', precisando que troquemos o \n por um \0 podendo travar o app caso contrário,pois como o buffer está vazio, ele espera uma entrada para conseguir limpar
//scanf salva os valores do que você digitou no buffer do teclado, finalizando com um \n, a confirmação que você deu 
void limpaBuffer(){ // é usado depois de scanf, para limpar o buffer do teclado.
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
  {;}
}
/// é 
void limpaBarra(char* texto){ //é usado depois de fgets para limpar a variável de '\n's
    int i = strlen(texto);
    if (texto[i-1] == '\n')
    {
      texto[i-1] = '\0';
    }
}
//funções de validação de dados:
int validaEnumClasse(char* texto){
  int i = strlen(texto); 
  if (texto[i-1] == '\n')
  {
    texto[i-1] = '\0';
  } 
   if (strcmp(texto,"GUERREIRO") == 0)return GUERREIRO;
   if (strcmp(texto,"CLERIGO")== 0) return CLERIGO;  
   if(strcmp(texto,"LADINO")== 0)return LADINO;  
   if(strcmp(texto,"MAGO")== 0) return MAGO;
   else return -1;
  }
int validaEnumRaca(char* texto){  
  int i = strlen(texto); 
  if (texto[i-1] == '\n')
  {
    texto[i-1] = '\0';
  }
  if(strcmp(texto, "HUMANO") == 0)return HUMANO;
  if(strcmp(texto,"ELFO") == 0)return ELFO;
  if(strcmp(texto,"ANAO") == 0)return ANAO;
  if(strcmp(texto,"HALFLING") == 0)return HALFLING;
  else return -1;
}
int validaEnumItem(char* texto){  
  int i = strlen(texto); 
  if (texto[i-1] == '\n')
  {
    texto[i-1] = '\0';
  }
  if(strcmp(texto, "ELMO") == 0)return ELMO;
  if(strcmp(texto,"PEITORAL") == 0)return PEITORAL;
  if(strcmp(texto,"MANOPLAS") == 0)return MANOPLAS;
  if(strcmp(texto,"CALCA") == 0)return CALCA;
  if(strcmp(texto,"BOTAS") == 0)return BOTAS;
  if(strcmp(texto,"ANEL") == 0)return ANEL;
  if(strcmp(texto,"COLAR") == 0)return COLAR;
  if(strcmp(texto,"CINTO") == 0)return CINTO;
  if(strcmp(texto,"ACESSORIO1") == 0)return ACESSORIO1;
  if(strcmp(texto,"ACESSORIO2") == 0)return ACESSORIO2;  
  if(strcmp(texto,"ARMA_UMA_MAO") == 0)return ARMA_UMA_MAO;
  if(strcmp(texto,"ARMA_DUAS_MAOS") == 0 )return ARMA_DUAS_MAOS; 
  else return -1;
}
int validaEnumEquipadoEm(char* texto){  
  int i = strlen(texto); 
  if (texto[i-1] == '\n')
  {
    texto[i-1] = '\0';
  }
  if(strcmp(texto, "CABECA") == 0)return CABECA;
  if(strcmp(texto,"PEITO") == 0)return PEITO;
  if(strcmp(texto,"BRACOS") == 0)return BRACOS;
  if(strcmp(texto,"PERNAS") == 0)return PERNAS;
  if(strcmp(texto, "PES") == 0)return PES;
  if(strcmp(texto,"MAO_DIREITA") == 0)return MAO_DIREITA;
  if(strcmp(texto,"MAO_ESQUERDA") == 0)return MAO_ESQUERDA;
  if(strcmp(texto,"ACESSORIO1") == 0)return ACESSORIO1;
  if(strcmp(texto,"ACESSORIO2") == 0)return ACESSORIO2;
  else return -1;
}
  
//variaveis de print, para deixarmos bonitinho a saida de dados.
void printaEnum(Personagem *p){
  if (p->raca == HUMANO)
  {
    printf("Raça:Humano\n");
  }
  else if (p->raca == ELFO)
  {
    printf("Raça:Elfo\n");
  }
  else if (p->raca == HALFLING)
  {
    printf("Raça:Halfling\n");
  }
  else if(p->raca == ANAO){
    printf("Raça:Anao\n");
  }
}
void printaClasse(Personagem *p){
  if (p->classe == GUERREIRO)
  {
    printf("Classe: Guerreiro\n");
  }
  if (p->classe == MAGO)
  {
    printf("Classe: Mago\n");
  }
  if (p->classe == LADINO )
  {
    printf("Classe:Ladino\n");
  }
  if (p->classe == CLERIGO)
  {
    printf("Classe: Clerigo\n");
  }
}

void listaID(Personagem *p, int quantidade, int ID) {
  int achou = 0;
  for (int i = 0; i < quantidade; i++) {
    if (p[i].ID == ID) {
      achou = 1;
      printf("\n========================= PERSONAGEM ID: %d ============================\n", ID);
      printf("Nome: %s\n", p[i].nome);
      printaEnum(&p[i]);
      printaClasse(&p[i]);
      printf("Nivel: %d\n", p[i].Nivel);
      printf("HP: %d (Atual: %d) | Total c/ Equip: %d\n", p[i].HP, p[i].HPatual, calcularHPTotal(&p[i]));
      printf("Ataque: %d | Total c/ Equip: %d\n", p[i].Ataque, calcularAtaqueTotal(&p[i]));
      printf("Defesa: %d | Total c/ Equip: %d\n", p[i].Defesa, calcularDefesaTotal(&p[i]));
      printf("Iniciativa: %d | Total c/ Equip: %d\n", p[i].Iniciativa, calcularIniciativaTotal(&p[i]));
      printf("Poder: %d | Total c/ Equip: %d\n", p[i].Poder, calcularPoderTotal(&p[i]));
      printf("Espacos Ocupados no Inventario: %d/50\n", calcularOcupacao(&p[i].inventario));
      printf("=======================================================================\n");
      break;
    }
  }
  if (!achou) {
    printf("Nao ha personagem cadastrado com este ID!\n");
  }
}

void listaPersonagens(Personagem *p, int quantidade) {
  if (quantidade == 0) {
    printf("Nenhum personagem cadastrado no momento.\n");
    return;
  }
  for (int i = 0; i < quantidade; i++) {
    printf("\n========================= PERSONAGEM %d (ID: %d) ============================\n", i + 1, p[i].ID);
    printf("Nome: %s\n", p[i].nome);
    printaEnum(&p[i]);
    printaClasse(&p[i]);
    printf("Nivel: %d\n", p[i].Nivel);
    printf("HP: %d/%d (Total: %d)\n", p[i].HPatual, p[i].HP, calcularHPTotal(&p[i]));
    printf("Ataque: %d (Total: %d) | Defesa: %d (Total: %d)\n",
           p[i].Ataque, calcularAtaqueTotal(&p[i]), p[i].Defesa, calcularDefesaTotal(&p[i]));
    printf("Iniciativa: %d (Total: %d) | Poder: %d (Total: %d)\n",
           p[i].Iniciativa, calcularIniciativaTotal(&p[i]), p[i].Poder, calcularPoderTotal(&p[i]));
    printf("Inventario: %d/50 espacos ocupados (%d itens)\n",
           calcularOcupacao(&p[i].inventario), p[i].inventario.quantidade);
    printf("===========================================================================\n");
  }
}

void exibeEquipamentosPersonagem(const Personagem *p) {
  if (p == NULL) return;
  printf("\n============= EQUIPAMENTOS DO PERSONAGEM (ID: %d) =============\n", p->ID);
  for (int i = 0; i < QTD_SLOTS_EQUIPAMENTO; i++) {
    printf("[%d] %-18s: ", i + 1, nomeSlotEquipado(i));
    if (p->equipamentos.ocupado[i]) {
      printf("%s [ID: %d, Atq: %+d, Def: %+d, Vida: %+d, Ini: %+d, Poder: %d]\n",
             p->equipamentos.itens[i].nome,
             p->equipamentos.itens[i].ID,
             p->equipamentos.itens[i].bonusAtaque,
             p->equipamentos.itens[i].bonusDefesa,
             p->equipamentos.itens[i].bonusVida,
             p->equipamentos.itens[i].bonusIniciativa,
             p->equipamentos.itens[i].poder);
    } else {
      printf("(vazio)\n");
    }
  }
  if (p->equipamentos.armaDuasMaosEquipada) {
    printf("* Nota: Arma de duas maos bloqueia ambas as maos.\n");
  }
  printf("==============================================================\n");
}

int lerDadosMonstro(Monstro *m) {
  if (m == NULL) return 0;
  char texto[500];

  memset(m, 0, sizeof(*m));

  printf("ID (inteiro positivo): ");
  scanf("%d", &m->id);
  while (m->id <= 0) {
    printf("Digite um ID positivo valido: ");
    scanf("%d", &m->id);
  }
  limpaBuffer();

  printf("Nome: ");
  fgets(m->nome, sizeof(m->nome), stdin);
  limpaBarra(m->nome);
  while (m->nome[0] == '\0') {
    printf("O nome nao pode ser vazio! Nome: ");
    fgets(m->nome, sizeof(m->nome), stdin);
    limpaBarra(m->nome);
  }

  printf("Descricao: ");
  fgets(m->descricao, sizeof(m->descricao), stdin);
  limpaBarra(m->descricao);
  while (m->descricao[0] == '\0') {
    printf("A descricao nao pode ser vazia! Descricao: ");
    fgets(m->descricao, sizeof(m->descricao), stdin);
    limpaBarra(m->descricao);
  }

  printf("Frequencia (MUITO_RARO, RARO, INCOMUM, COMUM, MUITO_COMUM): ");
  fgets(texto, sizeof(texto), stdin);
  limpaBarra(texto);
  while (!converteTextoFrequencia(texto, &m->frequencia)) {
    printf("Frequencia invalida (USE CAIXA ALTA): ");
    fgets(texto, sizeof(texto), stdin);
    limpaBarra(texto);
  }

  printf("Numero encontrado (ex: 4d10): ");
  fgets(texto, sizeof(texto), stdin);
  limpaBarra(texto);
  while (!converteTextoDado(texto, &m->numeroEncontrado)) {
    printf("Expressao de dado invalida (ex: 2d6): ");
    fgets(texto, sizeof(texto), stdin);
    limpaBarra(texto);
  }

  printf("Covil minimo e maximo (ex: 10 100): ");
  scanf("%d %d", &m->minimoCovil, &m->maximoCovil);
  while (m->minimoCovil < 0 || m->maximoCovil < m->minimoCovil) {
    printf("Faixa invalida! Digite minimo e maximo (>= 0, min <= max): ");
    scanf("%d %d", &m->minimoCovil, &m->maximoCovil);
  }
  limpaBuffer();

  printf("Clima principal (QUALQUER, TEMPERADO, TROPICAL, FRIO, ARIDO): ");
  fgets(texto, sizeof(texto), stdin);
  limpaBarra(texto);
  while (!converteTextoClima(texto, &m->climas[0])) {
    printf("Clima invalido (USE CAIXA ALTA): ");
    fgets(texto, sizeof(texto), stdin);
    limpaBarra(texto);
  }
  m->quantidadeClimas = 1;

  printf("Terreno principal (CAVERNA, RUINAS, FLORESTA, MONTANHA, PLANICIE, DESERTO, URBANO, PANTANO): ");
  fgets(texto, sizeof(texto), stdin);
  limpaBarra(texto);
  while (!converteTextoTerreno(texto, &m->terrenos[0])) {
    printf("Terreno invalido (USE CAIXA ALTA): ");
    fgets(texto, sizeof(texto), stdin);
    limpaBarra(texto);
  }
  m->quantidadeTerrenos = 1;

  printf("Organizacao (ex: TRIBO, SOLITARIO, BANDO): ");
  fgets(m->organizacao, sizeof(m->organizacao), stdin);
  limpaBarra(m->organizacao);
  while (m->organizacao[0] == '\0') {
    printf("Organizacao nao pode ser vazia: ");
    fgets(m->organizacao, sizeof(m->organizacao), stdin);
    limpaBarra(m->organizacao);
  }

  printf("Atividade (DIURNO, NOTURNO, QUALQUER_HORARIO): ");
  fgets(texto, sizeof(texto), stdin);
  limpaBarra(texto);
  while (!converteTextoAtividade(texto, &m->atividade)) {
    printf("Atividade invalida (USE CAIXA ALTA): ");
    fgets(texto, sizeof(texto), stdin);
    limpaBarra(texto);
  }

  printf("Dieta (CARNIVORO, HERBIVORO, ONIVORO, PARASITA, NAO_SE_ALIMENTA): ");
  fgets(texto, sizeof(texto), stdin);
  limpaBarra(texto);
  while (!converteTextoDieta(texto, &m->dieta)) {
    printf("Dieta invalida (USE CAIXA ALTA): ");
    fgets(texto, sizeof(texto), stdin);
    limpaBarra(texto);
  }

  printf("Inteligencia (0 a 30): ");
  scanf("%d", &m->inteligencia);
  while (m->inteligencia < 0 || m->inteligencia > 30) {
    printf("Digite inteligencia valida (0 a 30): ");
    scanf("%d", &m->inteligencia);
  }
  limpaBuffer();

  printf("Tesouro (ex: NENHUM ou K;O): ");
  fgets(m->tesouro, sizeof(m->tesouro), stdin);
  limpaBarra(m->tesouro);
  while (m->tesouro[0] == '\0') {
    printf("Tesouro nao pode ser vazio: ");
    fgets(m->tesouro, sizeof(m->tesouro), stdin);
    limpaBarra(m->tesouro);
  }

  printf("Ordem (LEAL, NEUTRO_ORDEM, CAOTICO): ");
  fgets(texto, sizeof(texto), stdin);
  limpaBarra(texto);
  while (!converteTextoOrdem(texto, &m->tendencia.ordem)) {
    printf("Ordem invalida (USE CAIXA ALTA): ");
    fgets(texto, sizeof(texto), stdin);
    limpaBarra(texto);
  }

  printf("Moralidade (BOM, NEUTRO_MORAL, MAU): ");
  fgets(texto, sizeof(texto), stdin);
  limpaBarra(texto);
  while (!converteTextoMoral(texto, &m->tendencia.moral)) {
    printf("Moralidade invalida (USE CAIXA ALTA): ");
    fgets(texto, sizeof(texto), stdin);
    limpaBarra(texto);
  }

  printf("CA (-10 a 20): ");
  scanf("%d", &m->classeArmadura);
  while (m->classeArmadura < -10 || m->classeArmadura > 20) {
    printf("Digite CA valida (-10 a 20): ");
    scanf("%d", &m->classeArmadura);
  }

  m->movimentos[0].tipo = TERRESTRE;
  m->movimentos[0].manobrabilidade = MANOB_NENHUMA;
  printf("Deslocamento terrestre (> 0): ");
  scanf("%d", &m->movimentos[0].deslocamento);
  while (m->movimentos[0].deslocamento <= 0) {
    printf("Digite deslocamento positivo: ");
    scanf("%d", &m->movimentos[0].deslocamento);
  }
  m->quantidadeMovimentos = 1;
  limpaBuffer();

  printf("Dados de Vida (d8, ex: 1d8-1 ou 2d8): ");
  fgets(texto, sizeof(texto), stdin);
  limpaBarra(texto);
  while (!converteTextoDado(texto, &m->dadosVida) || m->dadosVida.faces != 8) {
    printf("DV invalido! Deve usar dado de 8 faces (ex: 1d8, 2d8+1): ");
    fgets(texto, sizeof(texto), stdin);
    limpaBarra(texto);
  }

  printf("THAC0 (1 a 25): ");
  scanf("%d", &m->thac0);
  while (m->thac0 < 1 || m->thac0 > 25) {
    printf("Digite THAC0 valido (1 a 25): ");
    scanf("%d", &m->thac0);
  }
  limpaBuffer();

  printf("Nome do ataque principal (ex: ARMA ou MORDIDA): ");
  fgets(m->ataques[0].nome, sizeof(m->ataques[0].nome), stdin);
  limpaBarra(m->ataques[0].nome);
  while (m->ataques[0].nome[0] == '\0') {
    printf("Nome do ataque nao pode ser vazio: ");
    fgets(m->ataques[0].nome, sizeof(m->ataques[0].nome), stdin);
    limpaBarra(m->ataques[0].nome);
  }

  printf("Dano do ataque principal (ex: 1d6): ");
  fgets(texto, sizeof(texto), stdin);
  limpaBarra(texto);
  while (!converteTextoDado(texto, &m->ataques[0].dano)) {
    printf("Dado de dano invalido (ex: 1d6): ");
    fgets(texto, sizeof(texto), stdin);
    limpaBarra(texto);
  }
  m->quantidadeAtaques = 1;

  printf("Resistencia a magia (0 a 100): ");
  scanf("%d", &m->resistenciaMagia);
  while (m->resistenciaMagia < 0 || m->resistenciaMagia > 100) {
    printf("Resistencia a magia invalida (0 a 100): ");
    scanf("%d", &m->resistenciaMagia);
  }
  limpaBuffer();

  printf("Tamanho (PEQUENO, MEDIO, GRANDE, ENORME, GIGANTESCO): ");
  fgets(texto, sizeof(texto), stdin);
  limpaBarra(texto);
  while (!converteTextoTamanho(texto, &m->tamanho)) {
    printf("Tamanho invalido (USE CAIXA ALTA): ");
    fgets(texto, sizeof(texto), stdin);
    limpaBarra(texto);
  }

  printf("Altura minima e maxima em metros (ex: 1.0 1.5): ");
  scanf("%f %f", &m->alturaMinima, &m->alturaMaxima);
  while (m->alturaMinima < 0.0f || m->alturaMaxima < m->alturaMinima) {
    printf("Alturas invalidas! Digite minima e maxima (>= 0, min <= max): ");
    scanf("%f %f", &m->alturaMinima, &m->alturaMaxima);
  }

  printf("Moral (2 a 20): ");
  scanf("%d", &m->moral);
  while (m->moral < 2 || m->moral > 20) {
    printf("Digite moral valida (2 a 20): ");
    scanf("%d", &m->moral);
  }
  limpaBuffer();

  printf("Classificacao moral (ex: INSTAVEL, MEDIO, ESTAVEL, CAMPEAO, FANATICO): ");
  fgets(m->classificacaoMoral, sizeof(m->classificacaoMoral), stdin);
  limpaBarra(m->classificacaoMoral);
  while (m->classificacaoMoral[0] == '\0') {
    printf("Classificacao moral nao pode ser vazia: ");
    fgets(m->classificacaoMoral, sizeof(m->classificacaoMoral), stdin);
    limpaBarra(m->classificacaoMoral);
  }

  printf("XP (>= 0): ");
  scanf("%d", &m->valorXP);
  while (m->valorXP < 0) {
    printf("XP deve ser >= 0: ");
    scanf("%d", &m->valorXP);
  }

  printf("Poder base (>= 0): ");
  scanf("%d", &m->poder.poderBase);
  while (m->poder.poderBase < 0) {
    printf("Poder base deve ser >= 0: ");
    scanf("%d", &m->poder.poderBase);
  }

  m->poder.limiteGrupoGrande = 4;
  strcpy(m->descricaoCombate, "Comportamento padrao de combate.");
  strcpy(m->habitatSociedade, "Habitat padrao.");
  strcpy(m->descricaoEcologia, "Ecologia padrao.");

  return 1;
}
