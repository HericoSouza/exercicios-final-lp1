#include "Sistema.h"
#include "Cardio.h"
#include "Forca.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <sstream>

Sistema::Sistema() {
    carregarDados();
}

Sistema::~Sistema() {
    salvarDados();
    for (auto* e : exercicios) delete e;
    for (auto* f : fichas) delete f;
}

// Carregar dados dos arquivos
void Sistema::carregarDados() {
    exercicios.clear();
    fichas.clear();

    std::ifstream arqEx("exercicios.txt");
    if (arqEx.is_open()) {
        std::string linha;

        while (std::getline(arqEx, linha)) {
            if (linha.empty()) continue;

            std::stringstream ss(linha);

            std::string tipoStr, idStr, nome, campo;
            int tipo;

            std::getline(ss, tipoStr, ';');
            tipo = std::stoi(tipoStr);

            std::getline(ss, idStr, ';');
            int id = std::stoi(idStr);

            std::getline(ss, nome, ';');

            if (tipo == 1) {
                std::getline(ss, campo, ';');
                int duracao = std::stoi(campo);

                std::getline(ss, campo, ';');
                double cal = std::stod(campo);

                std::getline(ss, campo, ';');
                bool ativo = std::stoi(campo);

                exercicios.push_back(new Cardio(id, nome, ativo, duracao, cal));
            } 
            else if (tipo == 2) {
                std::getline(ss, campo, ';');
                double carga = std::stod(campo);

                std::getline(ss, campo, ';');
                int series = std::stoi(campo);

                std::getline(ss, campo, ';');
                int repet = std::stoi(campo);

                std::getline(ss, campo, ';');
                int descanso = std::stoi(campo);

                std::getline(ss, campo, ';');
                bool ativo = std::stoi(campo);

                exercicios.push_back(new Forca(id, nome, ativo, carga, series, repet, descanso));
            }
        }

        arqEx.close();
    }

    std::ifstream arqFi("fichas.txt");
    if (arqFi.is_open()) {
        std::string linha;

        while (std::getline(arqFi, linha)) {
            if (linha.empty()) continue;

            std::stringstream ss(linha);
            std::string idStr, nome, totalStr;

            std::getline(ss, idStr, ';');
            int id = std::stoi(idStr);

            std::getline(ss, nome, ';');

            std::getline(ss, totalStr, ';');
            int total = std::stoi(totalStr);

            Ficha* f = new Ficha(id, nome);

            for (int i = 0; i < total; i++) {
                std::string exStr;
                std::getline(ss, exStr, ';');
                int idEx = std::stoi(exStr);

                Exercicio* e = buscarExercicioPorId(idEx);
                if (e != nullptr) f->adicionarExercicio(e);
            }

            fichas.push_back(f);
        }

        arqFi.close();
    }

    historico.carregarDeArquivo();
}

// Salvar dados nos arquivos
void Sistema::salvarDados() {
    std::ofstream arqEx("exercicios.txt");
    if (arqEx.is_open()) {
        for (auto* e : exercicios) {
            if (e->getTipo() == 1) {
                Cardio* c = (Cardio*)e;
                arqEx << "1;" << c->getId() << ";" << c->getNome() << ";"
                      << c->getDuracao() << ";" << c->getCaloriasPorMinuto() << ";"
                      << (c->isAtivo() ? 1 : 0) << "\n";
            } else {
                Forca* f = (Forca*)e;
                arqEx << "2;" << f->getId() << ";" << f->getNome() << ";"
                      << f->getCarga() << ";" << f->getSeries() << ";"
                      << f->getRepeticoes() << ";" << f->getTempoDescanso() << ";"
                      << (f->isAtivo() ? 1 : 0) << "\n";
            }
        }
        arqEx.close();
    }

    std::ofstream arqFi("fichas.txt");
    if (arqFi.is_open()) {
        for (auto* f : fichas) {
            arqFi << f->getId() << ";" << f->getNome() << ";"
                  << f->getExercicios().size();

            for (auto* e : f->getExercicios())
                arqFi << ";" << e->getId();

            arqFi << "\n";
        }
        arqFi.close();
    }

    historico.salvarEmArquivo();
}

// Buscar exercício por ID
Exercicio* Sistema::buscarExercicioPorId(int id) {
    for (auto* e : exercicios)
        if (e->getId() == id)
            return e;
    return nullptr;
}

// Buscar ficha por ID
Ficha* Sistema::buscarFichaPorId(int id) {
    for (auto* f : fichas)
        if (f->getId() == id)
            return f;
    return nullptr;
}

// Cadastrar novo exercício
void Sistema::cadastrarExercicio() {
    limparTela();
    std::cout << "1. Cardio\n2. Forca\nTipo: ";
    int tipo;
    std::cin >> tipo;

    std::string nome;
    std::cout << "Nome do exercicio: ";
    std::getline(std::cin >> std::ws, nome);

    if (tipo == 1) {
        int duracao;
        double cal;
        std::cout << "Duracao em minutos (ex: 30): ";
        std::cin >> duracao;
        std::cout << "Calorias por minuto (ex: 8.5): ";
        std::cin >> cal;

        exercicios.push_back(new Cardio(nome, duracao, cal));
    } 
    else if (tipo == 2) {
        double carga;
        int series, repet, descanso;

        std::cout << "Carga (kg): ";
        std::cin >> carga;
        std::cout << "Series (ex: 4): ";
        std::cin >> series;
        std::cout << "Repeticoes por serie (ex: 12): ";
        std::cin >> repet;
        std::cout << "Descanso entre series (segundos): ";
        std::cin >> descanso;

        exercicios.push_back(new Forca(nome, carga, series, repet, descanso));
    }

    std::cout << "Exercicio cadastrado!\n";
    pausar();
}

// Listar exercícios ativos
void Sistema::listarExercicios() {
    limparTela();
    std::cout << "=== EXERCICIOS ===\n";

    bool encontrou = false;

    for (auto* e : exercicios)
        if (e->isAtivo()) {
            e->exibirDetalhes();
            encontrou = true;
        }

    if (!encontrou)
        std::cout << "Nenhum exercicio cadastrado!" << std::endl;

    pausar();
}

// Desativar exercício
void Sistema::excluirExercicio() {
    limparTela();
    listarExercicios();
    std::cout << "ID para desativar: ";
    int id;
    std::cin >> id;

    Exercicio* e = buscarExercicioPorId(id);
    if (e == nullptr) {
        std::cout << "Nao encontrado.\n";
    } else {
        e->desativar();
        std::cout << "Exercicio desativado.\n";
    }

    pausar();
}

// Criar nova ficha
void Sistema::criarFicha() {
    limparTela();
    std::string nome;
    std::cout << "Nome da Ficha: ";
    std::getline(std::cin >> std::ws, nome);

    fichas.push_back(new Ficha(nome));

    std::cout << "Ficha criada!\n";
    pausar();
}

// Adicionar exercício à ficha
void Sistema::adicionarExercicioFicha() {
    limparTela();
    listarFichas();
    std::cout << "ID da ficha: ";
    int idF;
    std::cin >> idF;

    Ficha* ficha = buscarFichaPorId(idF);
    if (ficha == nullptr) {
        std::cout << "Ficha nao encontrada.\n";
        pausar();
        return;
    }

    listarExercicios();
    std::cout << "ID do exercicio: ";
    int idE;
    std::cin >> idE;

    Exercicio* e = buscarExercicioPorId(idE);
    if (e == nullptr || !e->isAtivo()) {
        std::cout << "Exercicio invalido.\n";
        pausar();
        return;
    }

    ficha->adicionarExercicio(e);
    std::cout << "Exercicio adicionado!\n";
    pausar();
}

// Listar todas as fichas
void Sistema::listarFichas() {
    limparTela();
    std::cout << "=== FICHAS ===\n";

    if (fichas.empty()) {
        std::cout << "Nenhuma ficha cadastrada!" << std::endl;
        pausar();
        return;
    }

    for (auto* f : fichas)
        f->exibirFicha();

    pausar();
}

// Registrar treino realizado
void Sistema::registrarTreino() {
    limparTela();
    listarFichas();

    std::cout << "ID da ficha realizada: ";
    int id;
    std::cin >> id;

    Ficha* f = buscarFichaPorId(id);
    if (f == nullptr) {
        std::cout << "Ficha nao encontrada.\n";
        pausar();
        return;
    }

    RegistroTreino r;
    r.dataHora = getDataHoraAtual();
    r.idFicha = f->getId();
    r.nomeFicha = f->getNome();
    r.tempoTotal = f->calcularTempoTotal();
    r.caloriasTotal = f->calcularCaloriasTotais();

    historico.adicionarRegistro(r);

    std::cout << "Treino registrado!\n";
    pausar();
}

// Exibir histórico de treinos
void Sistema::exibirHistorico() {
    limparTela();
    historico.exibirHistorico();
    pausar();
}
