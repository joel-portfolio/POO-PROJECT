/**
 * @file main.cpp
 * @brief Ficheiro principal que inicia a execução do programa da biblioteca.
 * @author Joel Martins (pv28262)
 * @version 1.0
 */

#include "./library.h"

using namespace std;

/**
 * @brief Variável global que representa a instância da biblioteca.
 * @details Esta variável é utilizada para acessar e gerenciar todas as funcionalidades da biblioteca.
 */
Library* library;

/**
 * @brief Função principal do programa.
 * @return 0 se o programa terminar com sucesso.
 * @details Esta função cria uma instância da biblioteca, inicia o processo de login e, após o término, libera a memória alocada.
 */
int main() {
    // Cria uma nova instância da biblioteca
    library = new Library();

    // Inicia o processo de login
    library->login();

    // Libera a memória alocada para a biblioteca
    delete library;

    return 0;
}