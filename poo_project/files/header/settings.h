/**
 * @file settings.h
 * @brief Ficheiro de cabeçalho para a classe Settings, que define configurações de empréstimos e descontos.
 * @author Joel Martins (pv28262)
 * @version 1.0
 */

#ifndef SETTINGS_H
#define SETTINGS_H

#include "./library.h"
#include <string>
#include <iostream>

using namespace std;

class Library;

/**
 * @brief Classe que define as configurações de empréstimos e descontos para diferentes tipos de utilizadores.
 * @details Esta classe armazena informações como dias de empréstimo, número máximo de livros, descontos e permissões de prorrogação.
 */
class Settings : public Library { // [0]->student / [1]->teacher / [2]->senior / [3]->common / [4]->book / [5]->magazine / [6]->newspaper
private:
    int cod; ///< Código único para as configurações.
    float loan_days; ///< Número de dias permitidos para empréstimo.
    int max_books; ///< Número máximo de livros que um utilizador pode requisitar.
    float discount; ///< Desconto aplicável a multas.
    bool can_prorrogation_reservation; ///< Indica se a prorrogação de reservas é permitida.
    static int last_cod; ///< Último código utilizado para gerar novos códigos de configuração.

public:
    /**
     * @brief Construtor da classe Settings.
     * @param _cod Código das configurações.
     * @param _loan_days Dias de empréstimo permitidos.
     * @param _max_books Número máximo de livros que podem ser requisitados.
     * @param _discount Desconto aplicável a multas.
     * @param _can_prorrogation_reservation Permite prorrogação de reservas.
     */
    Settings(int _cod, float _loan_days, int _max_books, float _discount, bool _can_prorrogation_reservation);

    /**
     * @brief Construtor da classe Settings com apenas o código.
     * @param _cod Código das configurações.
     */
    Settings(int _cod);

    /**
     * @brief Construtor padrão da classe Settings.
     * @details Inicializa todos os valores com zero ou falso.
     */
    Settings() {
        cod = 0;
        loan_days = 0.0;
        max_books = 0;
        discount = 0.0;
        can_prorrogation_reservation = false;
    }

    /**
     * @brief Destrutor da classe Settings.
     */
    ~Settings();

    // Métodos Setters
    void _cod(int val) { cod = val; } ///< Define o código das configurações.
    void _loan_days(float val) { loan_days = val; } ///< Define os dias de empréstimo.
    void _max_books(int val) { max_books = val; } ///< Define o número máximo de livros.
    void _discount(float val) { discount = val; } ///< Define o desconto aplicável.
    void _can_prorrogation_reservation(bool val) { can_prorrogation_reservation = val; } ///< Define se a prorrogação é permitida.
    static void _last_cod(int val) { last_cod = val; } ///< Define o último código utilizado.

    // Métodos Getters
    int _cod() const { return cod; } ///< Retorna o código das configurações.
    float _loan_days() const { return loan_days; } ///< Retorna os dias de empréstimo.
    int _max_books() const { return max_books; } ///< Retorna o número máximo de livros.
    float _discount() const { return discount; } ///< Retorna o desconto aplicável.
    bool _can_prorrogation_reservation() const { return can_prorrogation_reservation; } ///< Retorna se a prorrogação é permitida.
    static int _last_cod() { return last_cod; } ///< Retorna o último código utilizado.

    /**
     * @brief Retorna os dados das configurações num formato adequado para ficheiro.
     * @return String com os dados formatados.
     */
    virtual string file_data() const;

    /**
     * @brief Exibe os dados das configurações.
     * @param onlySettings Se verdadeiro, exibe apenas o código das configurações.
     */
    void show_data(bool onlySettings = false) const {
        cout << (onlySettings ? "Cod: " + to_string(cod) + "\n" : "")
             << "Loan Days: " << loan_days << '\n'
             << "Maximum Books: " << max_books << '\n'
             << "Discount: " << discount << '\n'
             << "Prorrogation: " << (!can_prorrogation_reservation ? "Not" : "") << "Possible" << endl;
    }
};

/**
 * @brief Função de comparação para ordenar configurações por código.
 * @tparam T Tipo genérico.
 * @param aux1 Primeiro objeto a ser comparado.
 * @param aux2 Segundo objeto a ser comparado.
 * @return Diferença entre os códigos das configurações.
 * @note Esta função é usada para ordenar objetos do tipo Settings.
 */
template <class T>
int cmpSettingsCod(T* aux1, T* aux2);

#endif