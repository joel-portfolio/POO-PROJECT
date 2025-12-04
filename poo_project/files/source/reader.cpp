/**
 * @file reader.cpp
 * @brief Implementação da classe Reader.
 * @author Tiago Xu (pvXXXXX)
 * @version 1.0
 */

#include "./common.h"
#include "./senior.h"
#include "./student.h"
#include "./teacher.h"
#include "./gen_list.h"
#include "./settings.h"

extern Library* library;

int Reader::last_cod = 0; ///< Inicialização do último código utilizado.

/**
 * @brief Construtor padrão da classe Reader.
 */
Reader::Reader() {
    cod = 0;
    name = "";
}

/**
 * @brief Construtor da classe Reader com código.
 * @param _cod Código do leitor.
 */
Reader::Reader(int _cod) {
    cod = _cod;
    name = "";
}

/**
 * @brief Construtor da classe Reader com nome.
 * @param _name Nome do leitor.
 */
Reader::Reader(string _name) {
    cod = 0;
    name = _name;
}

/**
 * @brief Construtor da classe Reader com código e nome.
 * @param _cod Código do leitor.
 * @param _name Nome do leitor.
 */
Reader::Reader(int _cod, string _name) {
    cod = _cod;
    name = _name;
}

/**
 * @brief Retorna os dados do leitor num formato adequado para ficheiro.
 * @return String com os dados formatados.
 */
string Reader::file_data() const {
    return to_string(cod) + "\t" + name;
}

/**
 * @brief Exibe os dados do leitor.
 * @param data Informação adicional a ser exibida.
 */
void Reader::show_data(string data) const {
    cout << "Cod: " << cod << '\n'
        << "Name: " << name << '\n';
    cout << data << endl; // Exibe informações adicionais.
}

/**
 * @brief Função de comparação para ordenar leitores por código.
 * @tparam T Tipo genérico.
 * @param aux1 Primeiro objeto a ser comparado.
 * @param aux2 Segundo objeto a ser comparado.
 * @return Diferença entre os códigos dos leitores.
 */
template <class T>
int cmpReaderCod(T* aux1, T* aux2) {
    Reader* r1 = (Reader*)aux1;
    Reader* r2 = (Reader*)aux2;
    return r1->_cod() - r2->_cod();
}

/**
 * @brief Função de comparação para ordenar leitores por nome.
 * @tparam T Tipo genérico.
 * @param aux1 Primeiro objeto a ser comparado.
 * @param aux2 Segundo objeto a ser comparado.
 * @return Resultado da comparação entre os nomes dos leitores.
 */
template <class T>
int cmpReaderName(T* aux1, T* aux2) {
    Reader* r1 = (Reader*)aux1;
    Reader* r2 = (Reader*)aux2;
    return r1->_name().compare(r2->_name());
}

/**
 * @brief Exibe o menu de opções para o leitor.
 * @return Opção selecionada no menu.
 */
int Reader::_menu() {
    vector<Reader*> items_arr = {
        new Common(),
        new Student(),
        new Teacher(),
        new Senior()
    };
    vector<function<void()>> func_arr = {
        [items_arr]() { items_arr[0]->_menu(); },
        [items_arr]() { items_arr[1]->_menu(); },
        [items_arr]() { items_arr[2]->_menu(); },
        [items_arr]() { items_arr[3]->_menu(); },
        [this]() { r_l->show_data(); },
        [this]() { r_l->exportData(); },
        [this]() { r_l->importData(); }
    };

    int opt = menu(func_arr, { "Common Reader Menu", "Student Reader Menu", "Teacher Reader Menu", "Senior Reader Menu", "List Readers", "Export Readers", "Import Readers" }, "Readers");

    for (auto item : items_arr)
        delete item;

    return opt;
}