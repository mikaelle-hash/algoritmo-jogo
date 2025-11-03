# 🎮 Jogo de Perguntas e Respostas em C

Este é um **jogo de perguntas e respostas** desenvolvido em **C**, utilizando JSON para armazenar as perguntas, com suporte a múltiplos níveis, dicas, troca de perguntas e controle de vida do jogador.

O projeto foi feito com foco em aprendizado e demonstração de conceitos de **estruturas, manipulação de arquivos, arrays dinâmicos e lógica de jogo em C**.

---

## 🛠 Tecnologias e Bibliotecas Utilizadas

* **Linguagem:** C
* **Bibliotecas padrão:**

  * `<stdio.h>`: Entrada e saída de dados.
  * `<stdlib.h>`: Alocação dinâmica de memória, funções de randomização e gerenciamento de memória.
  * `<string.h>`: Manipulação de strings.
  * `<time.h>`: Geração de números aleatórios.
  * `<locale.h>`: Suporte a caracteres UTF-8.
  * `<wchar.h>` e `<wctype.h>`: Suporte a caracteres largos e acentuação (UTF-8).
  * `<windows.h>`: Configuração do console UTF-8 no Windows.
* **Biblioteca externa:**

  * [`cJSON`](https://github.com/DaveGamble/cJSON): Para manipulação de arquivos JSON (leitura de perguntas).

---

## 📂 Estrutura do Código

O código está organizado em **funções específicas** para facilitar manutenção e leitura.

### 1. Estruturas Principais

```c
typedef struct {
    char *enunciado;
    char **alternativas;
    int alternativas_count;
    int resposta_correta;
    char *dica;
    int nivel;
} Pergunta;

typedef struct {
    Pergunta *perguntas;
    int quantidade;
} Nivel;

typedef struct {
    Nivel *niveis;
    int total_niveis;
} BancoPerguntas;

typedef struct {
    int vida;
    int nivel_atual;
    int total_niveis;
    int usou_trocar;
    int usou_dica;
} EstadoJogador;
```

---

## 🗃️ Estruturas de Dados Principais

O jogo utiliza quatro estruturas de dados centrais para gerenciar o conteúdo (perguntas) e o progresso do jogador.

| Estrutura            | Propósito                                                                                                                                                                                   |
| :------------------- | :------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| **`Pergunta`**       | Representa cada questão individual, contendo o **enunciado**, a lista de **alternativas**, uma **dica** opcional e a indicação do **nível** a que pertence.                                 |
| **`Nivel`**          | Agrupa um conjunto de várias estruturas **`Pergunta`** que pertencem ao mesmo nível de dificuldade do jogo.                                                                                 |
| **`BancoPerguntas`** | Estrutura principal que armazena **todos os níveis** do jogo, permitindo o acesso fácil a todas as questões.                                                                                |
| **`EstadoJogador`**  | Mantém o controle do **progresso** atual do jogador, incluindo o número de **vidas** restantes, o **nível** atual e o status dos **recursos especiais** disponíveis (**trocar**, **dica**). |

---

## 📝 Funções Principais

### 💾 Gerenciamento de Memória e Arquivos

| Função               | Descrição                                                                        |
| :------------------- | :------------------------------------------------------------------------------- |
| `strdup_local`       | Duplica strings (**versão própria** da função `strdup`).                         |
| `ler_arquivo`        | Lê um arquivo inteiro e retorna o conteúdo como **string**.                      |
| `carregar_perguntas` | Carrega o arquivo JSON com as perguntas e cria a estrutura **`BancoPerguntas`**. |
| `liberar`            | Libera **toda a memória** alocada dinamicamente, evitando *memory leaks*.        |

---

### 🕹️ Funções de Lógica de Jogo

| Função               | Descrição                                                                                            |
| :------------------- | :--------------------------------------------------------------------------------------------------- |
| `sortear_pergunta`   | Retorna o **índice** de uma pergunta aleatória do nível atual.                                       |
| `exibir_pergunta`    | Mostra a pergunta e suas **alternativas** no console.                                                |
| `menu_principal`     | Exibe o menu de opções do jogo e processa a escolha do jogador.                                      |
| `mostrar_estado`     | Exibe o estado atual do jogador (vidas, nível e recursos) de forma clara.                            |
| `responder_pergunta` | Controla o fluxo de tentativa da pergunta, incluindo **resposta**, **dica** e **troca de pergunta**. |

---

### 🛠️ Funções Auxiliares

* `limpar_buffer`: Limpa o *buffer* do `stdin` para evitar erros de leitura de entrada do usuário.
* `caixa_texto`: Exibe mensagens dentro de uma **caixa decorativa** no console para melhor visualização.

---

## 📄 Estrutura do Arquivo JSON (`perguntas.json`)

O arquivo `perguntas.json` é a principal fonte de dados do jogo. Ele utiliza uma estrutura aninhada de *Arrays* para organizar as questões por nível de dificuldade.

```json
[
  [
    {
      "enunciado": "O que é uma variável em programação?",
      "alternativas": ["Um número fixo", "Um espaço na memória para armazenar valores", "Um comando do sistema", "Um erro no código"],
      "resposta_correta": 2,
      "dica": "Serve para guardar informações temporárias.",
      "nivel": 1
    },
    {
      "enunciado": "Qual símbolo é usado para terminar uma instrução em C?",
      "alternativas": ["Ponto", "Dois-pontos", "Ponto e vírgula", "Vírgula"],
      "resposta_correta": 3,
      "dica": "É um sinal de pontuação usado ao final de cada linha de código.",
      "nivel": 1
    }
  ],
  [
    {
      "enunciado": "Qual tipo de dado em C é usado para armazenar números inteiros?",
      "alternativas": ["float", "int", "char", "string"],
      "resposta_correta": 2,
      "dica": "É uma abreviação de 'integer'.",
      "nivel": 2
    },
    {
      "enunciado": "Qual comando é usado para exibir texto na tela em C?",
      "alternativas": ["input()", "echo", "printf()", "print()"],
      "resposta_correta": 3,
      "dica": "Começa com a letra 'p' e termina com 'f'.",
      "nivel": 2
    }
  ],
]
```

---

## 🎮 Regras do Jogo

### 💖 Início do Jogo

* Você começa com **1 vida**.

### 🌟 Ações do Jogador

O jogador pode realizar as seguintes ações durante a partida:

1. **Responder perguntas** para progredir nos níveis.
2. **Usar recursos especiais** (limitados):

   * **Trocar pergunta:** Substitui a pergunta atual por uma nova do mesmo nível. Pode ser usada **uma vez por rodada** e é resetada quando você acerta a pergunta.
   * **Pedir dica:** Recebe uma dica sobre a questão atual. Pode ser usada **uma vez por rodada** e é resetada quando você acerta a pergunta.

### 🛑 Fim do Jogo

O jogo pode terminar de duas maneiras:

* **Derrota:** O jogador perde **todas as vidas**.
* **Vitória:** O jogador **completa todos os níveis** disponíveis no `BancoPerguntas`.

---

## ⚙️ Compilação do Projeto

O projeto pode ser compilado tanto via **Makefile** quanto via **arquivo `.bat`** no Windows.

### 1️⃣ Makefile

* Automatiza a compilação usando `gcc`.
* Define variáveis como `TARGET`, `CC`, `CFLAGS`, `SRC` e `OBJ`.
* Possui **targets** como `all` (compila o executável) e `clean` (remove arquivos temporários e executável).

### 2️⃣ Arquivo `.bat` (`compilar.bat`)

O arquivo `.bat` foi criado para **compilar automaticamente o projeto no Windows**, configurando UTF-8 e tratando erros.

```bat
@echo off
chcp 65001 > nul

del /f Quiz.exe > nul 2>&1

echo Iniciando a compilação...
gcc -std=c99 -Wall main.c cJSON.c -o Quiz.exe

if %errorlevel% equ 0 (
    echo.
    echo SUCESSO! O arquivo foi compilado e gerado o executavel Quiz.exe.
    echo.
) else (
    echo.
    echo ERRO! A compilação falhou. Verifique os avisos/erros acima.
    echo.
)

pause
```

#### Explicação:

1. `@echo off`: Evita que os comandos do `.bat` sejam exibidos no terminal.
2. `chcp 65001 > nul`: Configura a saída do console para UTF-8, evitando problemas com acentuação.
3. `del /f Quiz.exe > nul 2>&1`: Remove o executável antigo (`Quiz.exe`) silenciosamente.
4. `echo Iniciando a compilação...`: Mensagem informativa.
5. `gcc -std=c99 -Wall main.c cJSON.c -o Quiz.exe`: Compila os arquivos `main.c` e `cJSON.c` com padrão C99 e ativando todos os warnings, gerando `Quiz.exe`.
6. `if %errorlevel% equ 0 (...) else (...)`: Verifica se a compilação teve sucesso ou falha e exibe a mensagem correspondente.
7. `pause`: Mantém a janela aberta até que o usuário pressione uma tecla, permitindo visualizar mensagens.

Com isso, você pode **executar o `.bat`** em qualquer computador com GCC instalado para compilar rapidamente o jogo no Windows.
