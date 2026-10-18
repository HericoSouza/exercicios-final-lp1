<div align="center">

# 🏋️ Sistema de Gestão de Exercícios

**Aplicação de terminal em C++ para cadastrar exercícios, montar fichas de treino e consultar o histórico de atividades.**

![C++](https://img.shields.io/badge/C%2B%2B-11-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Paradigma](https://img.shields.io/badge/Paradigma-POO-6A5ACD?style=for-the-badge)
![Interface](https://img.shields.io/badge/Interface-Terminal-333333?style=for-the-badge&logo=windows-terminal&logoColor=white)
![Status](https://img.shields.io/badge/Projeto-Acad%C3%AAmico-blue?style=for-the-badge)

[📂 Repositório](https://github.com/HericoSouza/exercicios-final-lp1)

</div>

---

## 📖 Sobre o projeto

O **Sistema de Gestão de Exercícios** é um projeto acadêmico desenvolvido em C++ para praticar lógica de programação, organização de código em múltiplos arquivos e conceitos de **Programação Orientada a Objetos (POO)**.

A aplicação permite cadastrar exercícios de cardio e força, organizar esses exercícios em fichas, estimar duração e calorias e registrar a realização de uma ficha no histórico. Os dados são armazenados em arquivos de texto para que possam ser carregados novamente quando o programa for executado.

O sistema funciona em terminal e apresenta um menu interativo para acessar suas funcionalidades.

## ✨ Funcionalidades

- **Cadastrar exercícios:** registra exercícios do tipo cardio ou força.
- **Listar exercícios:** exibe os exercícios cadastrados e seus detalhes.
- **Desativar exercícios:** permite desativar um exercício sem removê-lo fisicamente do cadastro.
- **Criar fichas de treino:** cria uma ficha identificada por ID e nome.
- **Adicionar exercícios às fichas:** monta uma sequência de exercícios a partir dos registros disponíveis.
- **Listar fichas:** apresenta as fichas e seus exercícios, incluindo duração e estimativa de calorias.
- **Registrar treino:** registra a execução de uma ficha, com data e hora, duração estimada e calorias estimadas.
- **Consultar histórico:** exibe os registros de treinos armazenados.
- **Persistência em arquivos:** carrega e salva exercícios, fichas e histórico entre execuções.

## 🏃 Tipos de exercício

### ❤️ Cardio

Um exercício de cardio registra:

- Nome;
- Duração em minutos;
- Estimativa de calorias gastas por minuto.

A estimativa de calorias é calculada pela aplicação multiplicando a duração pelas calorias informadas por minuto.

### 💪 Força

Um exercício de força registra:

- Nome;
- Carga em quilogramas;
- Quantidade de séries;
- Quantidade de repetições;
- Tempo de descanso entre séries.

O sistema estima o tempo de execução com base nas séries, repetições e descanso. Também calcula uma estimativa de calorias a partir dos parâmetros registrados. Esses cálculos são simplificações para fins de estudo, não medições fisiológicas precisas.

## 🧭 Menu principal

Ao executar o programa, o menu oferece as seguintes opções:

| Opção | Funcionalidade |
|---:|---|
| 1 | Cadastrar exercício |
| 2 | Listar exercícios |
| 3 | Excluir/desativar exercício |
| 4 | Criar ficha |
| 5 | Adicionar exercício a uma ficha |
| 6 | Listar fichas |
| 7 | Registrar treino |
| 8 | Exibir histórico de treinos |
| 9 | Sair |

> **Observação:** a opção de exclusão desativa o exercício, preservando seu registro. O programa registra uma ficha como realizada e armazena seus totais estimados; não é um aplicativo de monitoramento físico em tempo real.

## 🛠️ Tecnologias e requisitos

- **C++11**;
- Compilador C++, como GCC/G++;
- Terminal ou PowerShell;
- `make` é opcional, mas pode ser usado com o `Makefile` incluído.

O projeto utiliza recursos padrão de C++ e não exige bibliotecas externas adicionais.

## 🚀 Instalação e execução

### 1. Clonar o repositório

```bash
git clone https://github.com/HericoSouza/exercicios-final-lp1.git
cd exercicios-final-lp1
```

Você também pode baixar o repositório como ZIP pela página do GitHub e extrair os arquivos.

### 2. Verificar o compilador

Confira se o G++ está instalado:

```bash
g++ --version
```

Se o comando não for reconhecido, instale um compilador C++ e configure-o no `PATH`. No Windows, uma alternativa é utilizar o MSYS2 com o ambiente MinGW-w64.

### 3. Compilar no Windows

No PowerShell, dentro da pasta do projeto, execute:

```powershell
g++ -std=c++11 -Wall -Wextra main.cpp Sistema.cpp Exercicio.cpp Cardio.cpp Forca.cpp Ficha.cpp Historico.cpp -o sistema_treino.exe
```

### 4. Executar no Windows

```powershell
.\sistema_treino.exe
```

### 5. Compilar e executar no Linux ou macOS

Com G++ instalado, compile com:

```bash
g++ -std=c++11 -Wall -Wextra main.cpp Sistema.cpp Exercicio.cpp Cardio.cpp Forca.cpp Ficha.cpp Historico.cpp -o sistema_treino
```

Execute com:

```bash
./sistema_treino
```

### Alternativa: usar o Makefile

Se o utilitário `make` estiver instalado, você pode compilar e executar com:

```bash
make
make run
```

Para remover os arquivos objeto e o executável gerados pelo `Makefile`:

```bash
make clean
```

## 💾 Persistência dos dados

O sistema salva os dados em arquivos de texto no diretório de execução:

| Arquivo | Conteúdo |
|---|---|
| `exercicios.txt` | Exercícios cadastrados e seus atributos, incluindo o estado ativo/inativo. |
| `fichas.txt` | Fichas cadastradas e os IDs dos exercícios associados. |
| `historico.txt` | Registros de treinos, com data e hora, ficha, tempo estimado e calorias estimadas. |

Esses arquivos são criados ou atualizados pela aplicação ao salvar os dados. Mantenha-os junto ao local de execução se quiser conservar os registros entre sessões.

## 🧠 Conceitos de programação praticados

| Conceito | Aplicação no projeto |
|---|---|
| Classes e objetos | `Exercicio`, `Cardio`, `Forca`, `Ficha`, `Historico` e `Sistema` modelam as partes do domínio. |
| Herança | `Cardio` e `Forca` especializam a classe-base `Exercicio`. |
| Polimorfismo | Os tipos específicos de exercício implementam operações próprias, como exibição de detalhes, estimativa de tempo e cálculo de calorias. |
| Encapsulamento | Atributos e métodos organizam o estado e o comportamento das entidades. |
| Modularização | O código é dividido em arquivos `.h` e `.cpp`. |
| Estruturas de dados | Coleções mantêm exercícios, fichas e registros de treino. |
| Entrada e saída de arquivos | Os dados são carregados e salvos em arquivos de texto. |
| Lógica e matemática aplicada | Cálculos estimam duração total e calorias das fichas. |

## 📁 Estrutura do projeto

```text
exercicios-final-lp1/
├── main.cpp          # Ponto de entrada e menu principal
├── Sistema.h         # Declaração da classe que coordena o sistema
├── Sistema.cpp       # Menu operacional, cadastros e persistência
├── Exercicio.h       # Classe-base dos exercícios
├── Exercicio.cpp     # Implementação da classe Exercicio
├── Cardio.h          # Classe para exercícios de cardio
├── Cardio.cpp        # Implementação e cálculos de cardio
├── Forca.h           # Classe para exercícios de força
├── Forca.cpp         # Implementação e cálculos de força
├── Ficha.h           # Estrutura de uma ficha de treino
├── Ficha.cpp         # Associação de exercícios e cálculo dos totais
├── Historico.h       # Estruturas e operações do histórico
├── Historico.cpp     # Registro e persistência do histórico
├── Utils.h           # Funções auxiliares de terminal
└── Makefile          # Regras de compilação e execução
```

## 🔭 Possíveis melhorias futuras

- Validação mais robusta das entradas do usuário;
- Edição de exercícios e fichas existentes;
- Busca e filtragem de exercícios por nome ou tipo;
- Relatórios e estatísticas semanais ou mensais;
- Acompanhamento de evolução por período;
- Testes automatizados para os cálculos e operações;
- Migração da persistência em arquivos para um banco de dados.

Essas ideias são sugestões de evolução e não funcionalidades já implementadas na versão atual.

## 🎓 Objetivo acadêmico

O projeto tem como objetivo exercitar a construção de uma aplicação em C++, aplicando **lógica de programação, matemática básica, modularização e Programação Orientada a Objetos** a um problema prático: organizar exercícios físicos e acompanhar fichas e registros de treino.

---

<div align="center">

Desenvolvido por **Hérico Souza** como projeto de estudo em C++.

[⬆ Voltar ao início](#-sistema-de-gestão-de-exercícios)

</div>
