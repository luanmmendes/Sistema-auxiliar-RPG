# Sistema Auxiliar de Mestre de RPG (em C)

Projeto desenvolvido para a disciplina de **Algoritmos e Estruturas de Dados 2** (4º Período).

**Feito por:**
- Luan Da Cruz Mendes

---

## Sobre o Projeto

O programa tem como intuito implementar um sistema auxiliar completo para mestres de RPG de mesa diretamente no terminal. Com ele, o mestre consegue gerenciar fichas de personagens (com inventário, equipamentos e dano de armas), carregar e manter um bestiário de 50 espécies a partir de arquivo, gerar propostas de encontros contextualizadas e simular o combate turno a turno até o resultado final.

O projeto foi construído com foco em boas práticas de programação em C : ponteiros, modularização de código em arquivos `.c` e `.h`, tratamento de buffers do teclado e compilação sem warnings.

---

## Funcionalidades

### Gerenciamento de Personagens
- **Cadastro Completo**: Nome, Raça (Humano, Elfo, Anão, etc.), Classe (Guerreiro, Mago, Ladino, etc.), Nível, HP (Máximo e Atual), Ataque, Defesa, Iniciativa e Poder.
- **Validação de ID**: Não permite o cadastro de personagens com IDs duplicados.
- **Consulta por ID**: Visualização rápida e detalhada da ficha de um personagem específico.
- **Alteração de Atributos**: Modificação de valores da ficha sem perder os itens e equipamentos.
- **Remoção de Personagem**: Exclusão segura do personagem com reorganização automática do vetor de registros.
- **Listagem Geral**: Visão panorâmica de todos os aventureiros cadastrados e suas estatísticas.

### Sistema de Inventário e Mochila
- **Capacidade e Volume**: Cada personagem possui um inventário com limite de até **50 espaços**. Cada item cadastrado ocupa uma quantidade específica de espaços (`espacosGastos`), simulando o peso/volume real na mochila.
- **Cadastro e Consulta de Itens**: Adição de itens no inventário com verificação para evitar IDs duplicados no mesmo personagem.
- **Remoção de Itens**: Descarte de itens da mochila com liberação imediata dos espaços ocupados.
- **Listagem com Ocupação**: Exibição dos itens guardados e do total de espaços ocupados vs disponíveis.

### Sistema de Equipamentos, Armas e Bônus
- **9 Slots de Equipamento**: Cabeça, Tronco, Pernas, Pés, Mão Direita, Mão Esquerda, Acessório 1 e Acessório 2.
- **Verificação de Compatibilidade**: O sistema só permite equipar um item no slot condizente com a sua categoria (ex: espada nas mãos, elmo na cabeça) e trata armas de duas mãos bloqueando ambos os braços.
- **Dano das Armas**: Itens do tipo arma (`ARMA_UMA_MAO` e `ARMA_DUAS_MAOS`) possuem expressão de dano (`Dado`, ex: `1d8`, `2d4+1`); ataques sem arma equipada causam `1d2`.
- **Atributos Totais e Bônus em Tempo Real**: Cálculo dinâmico dos atributos do personagem (Atributo Base + Modificadores dos Itens Equipados).

### Bestiário (Etapa 2)
- **Carregamento via Arquivo**: Leitura automática de `bestiario.txt` (50 espécies iniciais) com `fgets`, ignorando comentários (`#`) e linhas vazias, com diagnóstico de erro por linha/chave.
- **Mini-CRUD e Persistência**: Consulta por ID ou nome, cadastro, alteração, remoção contígua, listagem e gravação em `bestiario-saida.txt` sem perda de informação.
- **Filtros Ecológicos**: Filtragem de espécies por terreno e período de atividade (`DIURNO`, `NOTURNO`, `QUALQUER_HORARIO`).

### Gerador de Encontros (Etapa 3)
- **Grupo de Aventura**: Seleção de 1 a 6 personagens cadastrados (sem repetição) com cálculo automático do poder total do grupo.
- **Contexto e Faixas de Dificuldade**: Definição de terreno, período (`DIA`/`NOITE`) e dificuldade (`FACIL` 60–80%, `MEDIA` 90–110%, `DIFICIL` 120–150%) com aritmética inteira.
- **Propostas Contextualizadas**: Filtragem prévia de candidatos compatíveis, sorteio ponderado pela frequência da espécie, rolagem de `numeroEncontrado`, cálculo de poder contextual e geração de até 3 propostas distintas para escolha do Mestre.

### Simulador de Combate (Etapa 4)
- **Materialização Independente**: Criação de exemplares individuais (`MonstroCombate` e `PersonagemCombate`) sem alterar as fichas permanentes durante a batalha.
- **Iniciativa e Turnos**: Rolagem de iniciativa (`1d20 + Itotal` / `1d20`) com desempate determinístico, regra comum de acerto (`20 - CA` / `20 - THAC0`, 1 natural erra e 20 natural acerta) e ataques múltiplos de monstros.
- **Encerramento e Resumo**: Condições de parada por derrota de um dos lados ou limite de 100 rodadas (`MAX_RODADAS`), exibição do resumo com XP total dos derrotados e atualização segura dos PV restantes nas fichas dos personagens.

---

## Estrutura e Modularidade

Por questões de modularidade e organização do código, criamos arquivos dedicados exclusivamente à interface (`interface.c` e `interface.h`). Assim, chamamos apenas a função `menu()` no `main.c`. 

- `main.c`: Ponto de entrada do programa, controle dos menus (`Personagens`, `Bestiario`, `Encontros`, `Combate`), inicialização de `srand` e ciclo de vida dos dados.
- `interface.c` / `interface.h`: Menus interativos no terminal, formatações de saída, leitura de dados de monstros, validações de enums e rotinas para limpeza de buffers (`limpaBuffer` e `limpaBarra`).
- `personagem.c` / `personagem.h`: Definição das estruturas `Personagem` e `Equipamentos`, alocação na Heap, operações de CRUD e cálculo dos atributos totais com bônus.
- `inventario.c` / `inventario.h`: Gerenciamento da struct `Inventario`, controle da mochila de 50 espaços e cálculo da soma dos espaços ocupados.
- `item.c` / `item.h`: Definição da struct `Item` (incluindo `Dado dano` para armas) e funções de entrada/cadastro de novos itens.
- `monstro.c` / `monstro.h`: Definição de `Monstro` e tipos auxiliares (`Dado`, `Movimento`, `Ataque`, `HabilidadeEspecial`, `Tendencia`, `PoderEncontro`), conversores texto ↔ enum, validações e exibição.
- `bestiario.c` / `bestiario.h`: Gerenciamento de `Bestiario` (até 100 monstros), leitura/gravação de arquivo (`bestiario.txt` / `bestiario-saida.txt`), Mini-CRUD e filtros ecológicos.
- `dados.c` / `dados.h`: Biblioteca compartilhada de rolagem de expressões `Dado` (`rolaDado`).
- `grupo.c` / `grupo.h`: Montagem e cálculo de poder do `GrupoAventura` (1 a 6 personagens).
- `encontro.c` / `encontro.h`: Filtragem de candidatos, cálculo de faixas de dificuldade, sorteio ponderado, geração de até 3 propostas distintas e escolha do Mestre.
- `combate.c` / `combate.h`: Preparação atômica do combate, iniciativa, resolução de ataques e danos, rodadas, resumo final com XP e atualização de PV das fichas.
- `Makefile`: Script para compilação automatizada com flags rigorosas (`-std=c11 -Wall -Wextra -pedantic -g`).

---

## Decisões de Projeto e Limitações Conhecidas

- **Núcleo Obrigatório:** Foram implementados todos os requisitos essenciais das Etapas 1 a 4. Extensões opcionais (moral/fuga, combate simultâneo com duas armas, magias, cura, automação de habilidades especiais, divisão de XP e tesouro) não fazem parte desta entrega; habilidades especiais dos monstros são alertadas no log de combate conforme especificado.
- **Integração entre Etapas:** Os módulos de `grupo`, `encontro` e `combate` operam diretamente sobre o vetor `Personagem *p` e `int quantidade` da Etapa 1, preservando as interfaces originais sem refatorações invasivas.
- **Alteração de Personagem:** Ao usar a opção de alterar personagem, inventário e equipamentos daquele registro são reinicializados.
- **Estabilidade durante Combate:** Não se deve remover registros de personagens enquanto houver um combate preparado em andamento, pois `PersonagemCombate` referencia diretamente a ficha no vetor.

---

## Como Compilar e Executar

### Pré-requisitos
- Compilador GCC instalado (suporte a C11).
- Utilitário Make (opcional, mas recomendado).
- Sistema Linux / terminal Bash.

### Opção 1: Usando o Makefile (Recomendado)

Para compilar o projeto:
```bash
make
```

Para rodar o programa logo em seguida:
```bash
make run
```

Para limpar os arquivos objetos (`.o`) e o executável:
```bash
make clean
```

### Opção 2: Compilação Manual via GCC

Caso não queira usar o Make, você pode compilar todos os arquivos diretamente:
```bash
gcc -std=c11 -Wall -Wextra -pedantic -g main.c personagem.c interface.c inventario.c item.c monstro.c bestiario.c grupo.c dados.c encontro.c combate.c -o personagens
./personagens
```
