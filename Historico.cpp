#include "Historico.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>

// Adicionar registro ao histórico
void Historico::adicionarRegistro(const RegistroTreino& registro) {
    registros.push_back(registro);
}

// Exibir histórico completo
void Historico::exibirHistorico() const {
    if (registros.empty()) {
        std::cout << "Nenhum treino registrado ainda." << std::endl;
        return;
    }

    std::cout << "===== HISTORICO DE TREINOS =====" << std::endl;

    for (const auto& r : registros) {
        std::cout << r.dataHora << " | Ficha " << r.idFicha << " - " << r.nomeFicha
                  << " | Tempo: " << std::fixed << std::setprecision(2) << r.tempoTotal
                  << " min | Calorias: " << r.caloriasTotal << " kcal" << std::endl;
    }
}

// Getter de registros
const std::vector<RegistroTreino>& Historico::getRegistros() const {
    return registros;
}

// Carregar histórico do arquivo
void Historico::carregarDeArquivo() {
    registros.clear();
    std::ifstream arq("historico.txt");
    if (!arq.is_open()) return;

    std::string linha;
    while (std::getline(arq, linha)) {
        if (linha.empty()) continue;

        std::stringstream ss(linha);
        RegistroTreino r;

        std::getline(ss, r.dataHora, ';');

        std::string idFichaStr, tempoStr, caloriasStr;

        std::getline(ss, idFichaStr, ';');
        r.idFicha = std::stoi(idFichaStr);

        std::getline(ss, r.nomeFicha, ';');

        std::getline(ss, tempoStr, ';');
        r.tempoTotal = std::stod(tempoStr);

        std::getline(ss, caloriasStr, ';');
        r.caloriasTotal = std::stod(caloriasStr);

        registros.push_back(r);
    }

    arq.close();
}

// Salvar histórico no arquivo
void Historico::salvarEmArquivo() const {
    std::ofstream arq("historico.txt");
    if (!arq.is_open()) return;

    for (const auto& r : registros) {
        arq << r.dataHora << ";"
            << r.idFicha << ";"
            << r.nomeFicha << ";"
            << std::fixed << std::setprecision(2) << r.tempoTotal << ";"
            << r.caloriasTotal << "\n";
    }

    arq.close();
}