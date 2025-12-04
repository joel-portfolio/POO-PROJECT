/**
 * @file settings.cpp
 * @brief Implementação da classe Settings.
 * @author Joel Martins (pv28262)
 * @version 1.0
 */

#include "./settings.h"
extern G_List <Settings>* s_l;

int Settings::last_cod = 0; ///< Inicialização do último código utilizado.

/**
 * @brief Construtor da classe Settings.
 * @param _cod Código das configurações.
 * @param _loan_days Dias de empréstimo permitidos.
 * @param _max_books Número máximo de livros que podem ser requisitados.
 * @param _discount Desconto aplicável a multas.
 * @param _can_prorrogation_reservation Permite prorrogação de reservas.
 */
Settings::Settings(int _cod, float _loan_days, int _max_books, float _discount, bool _can_prorrogation_reservation) {
    cod = _cod;
    loan_days = _loan_days;
    max_books = _max_books;
    discount = _discount;
    can_prorrogation_reservation = _can_prorrogation_reservation;
}

/**
 * @brief Construtor da classe Settings com apenas o código.
 * @param _cod Código das configurações.
 */
Settings::Settings(int _cod) {
    cod = _cod;
    loan_days = discount = 0.0;
    max_books = 0;
    can_prorrogation_reservation = false;
}

/**
 * @brief Destrutor da classe Settings.
 */
Settings::~Settings() {
}

/**
 * @brief Retorna os dados das configurações num formato adequado para ficheiro.
 * @return String com os dados formatados.
 */
string Settings::file_data() const {
    return to_string(cod) + "\t" +
        to_string(loan_days) + "\t" +
        to_string(max_books) + "\t" +
        to_string(discount) + "\t" +
        to_string(can_prorrogation_reservation);
}

/**
 * @brief Função de comparação para ordenar configurações por código.
 * @tparam T Tipo genérico.
 * @param aux1 Primeiro objeto a ser comparado.
 * @param aux2 Segundo objeto a ser comparado.
 * @return Diferença entre os códigos das configurações.
 */
template <class T>
int cmpSettingsCod(T* aux1, T* aux2) {
    Settings* s1 = (Settings*)aux1;
    Settings* s2 = (Settings*)aux2;
    return s1->_cod() - s2->_cod();
}