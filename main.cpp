#include "Sistema.h"
#include "Utils.h"
#include <iostream>

// Função principal
int main() {
    Sistema sistema;
    int opcao = 0;

    while (opcao != 9) {
        limparTela();
        std::cout << "========= MENU PRINCIPAL =========\n";
        std::cout << "1. Cadastrar Exercicio\n";
        std::cout << "2. Listar Exercicios\n";
        std::cout << "3. Excluir/Desativar Exercicio\n";
        std::cout << "4. Criar Ficha\n";
        std::cout << "5. Adicionar Exercicio a uma Ficha\n";
        std::cout << "6. Listar Fichas\n";
        std::cout << "7. Registrar Treino\n";
        std::cout << "8. Exibir Historico de Treinos\n";
        std::cout << "9. Sair\n";
        std::cout << "Escolha uma opcao: ";

        std::cin >> opcao;

        switch (opcao) {
            case 1: sistema.cadastrarExercicio(); break;
            case 2: sistema.listarExercicios(); break;
            case 3: sistema.excluirExercicio(); break;
            case 4: sistema.criarFicha(); break;
            case 5: sistema.adicionarExercicioFicha(); break;
            case 6: sistema.listarFichas(); break;
            case 7: sistema.registrarTreino(); break;
            case 8: sistema.exibirHistorico(); break;
            case 9: std::cout << "Saindo...\n"; break;
            default: std::cout << "Opcao invalida!\n"; pausar(); break;
        }
    }

    return 0;
}
