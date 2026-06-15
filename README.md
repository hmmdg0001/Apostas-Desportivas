# Apostas Desportivas

Projeto universitário — Programação de Computadores Orientada a Objetos.

Sistema de apostas desportivas em modo de consola, onde o utilizador pode registar-se, fazer login, visualizar jogos de uma jornada, criar boletins de aposta, simular resultados e consultar o seu perfil e saldo.

## Funcionalidades

- Registo e autenticação de utilizadores
- Listagem de equipas e jogos da jornada atual
- Geração de odds aleatórias para cada jogo
- Criação de boletins de apostas (múltiplas escolhas por boletim)
- Simulação de resultados dos jogos
- Validação automática dos boletins e atualização do saldo
- Avanço entre jornadas
- Persistência de dados em ficheiros de texto (utilizadores, jogos, boletins)

## Tecnologias e Ferramentas

- **Linguagem:** C (C11 / ANSI C)
- **Compilador:** GCC (MinGW)
- **Ambiente de Desenvolvimento:** Visual Studio Code
- **Sistema Operativo:** Windows (compatível com Linux através de compilação cruzada)

## Como Descarregar e Executar

### Pré-requisitos

- Ter o **MinGW (GCC)** instalado no Windows, ou o **build-essential** (gcc) no Linux.
- Ter o **Git** instalado (opcional, apenas para clonar o repositório).

### Passos

1.  Abrir a consola (Prompt de Comando / PowerShell / Terminal).

2.  Clonar o repositório (ou descarregar o ZIP e extrair):

    ```bash
    git clone https://github.com/OEUTEUNOME/Apostas-Desportivas.git
    cd Apostas-Desportivas
    ```

3.  Compilar o projeto com o GCC:

    ```bash
    cd Apostas.c
    gcc -Wall -Wextra -o apostas.exe main.c apostas.c jogos.c equipas.c utilizadores.c ficheiros.c
    ```

4.  Executar o programa:

    ```bash
    apostas.exe
    ```

    No Linux, compilar com:

    ```bash
    gcc -Wall -Wextra -o apostas main.c apostas.c jogos.c equipas.c utilizadores.c ficheiros.c
    ./apostas
    ```

### Compilação Alternativa (VS Code)

O projeto inclui um ficheiro `.vscode/tasks.json` com uma tarefa de compilação. Abrir a pasta `Apostas.c` no VS Code e premir `Ctrl+Shift+B` para compilar o ficheiro ativo.

## Estrutura do Projeto

```
Apostas.c/
├── main.c              # Ponto de entrada e menus
├── apostas.c / .h      # Lógica de odds, boletins e apostas
├── jogos.c / .h        # Gestão de jogos, jornadas e resultados
├── equipas.c / .h      # Dados das 10 equipas
├── utilizadores.c / .h # Registo, login e perfil
├── ficheiros.c / .h    # Leitura e escrita de ficheiros
├── .vscode/tasks.json  # Tarefa de compilação do VS Code
└── output/             # Executáveis compilados (ignorado pelo Git)
```

## Autor

Projeto desenvolvido no âmbito da unidade curricular de Programação de Computadores Orientada a Objetos.
