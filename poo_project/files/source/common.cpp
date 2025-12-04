/**
 * @file common.cpp
 * @brief Implementação da classe Common.
 * @author Tiago Xu (pvXXXXX)
 * @version 1.0
 */

#include "./common.h"
#include "./settings.h"

 /**
  * @brief Construtor padrão da classe Common.
  */
Common::Common() : Reader() {}

/**
 * @brief Construtor da classe Common com nome.
 * @param _name Nome do leitor comum.
 */
Common::Common(string _name) : Reader(_name) {}

/**
 * @brief Construtor da classe Common com código e nome.
 * @param _cod Código do leitor comum.
 * @param _name Nome do leitor comum.
 */
Common::Common(int _cod, string _name) : Reader(_cod, _name) {}

/**
 * @brief Destrutor da classe Common.
 */
Common::~Common() {}

/**
 * @brief Retorna os dados do leitor comum num formato adequado para ficheiro.
 * @return String com os dados formatados.
 */
string Common::file_data() const {
    return "r_c" + Reader::file_data();
}

/**
 * @brief Exibe os dados do leitor comum.
 * @param data Informação adicional a ser exibida.
 */
void Common::show_data(string data) const {
    Reader::show_data();
}

/**
 * @brief Exibe o menu de opções para o leitor comum.
 * @return Opção selecionada no menu.
 */
int Common::_menu() {
    vector<function<void()>> func_arr = {
        [this]() { addReader(); },
        [this]() { removeReader(); },
        [this]() { updateReader(); },
        [this]() { listReader(); },
        [this]() { searchReader(); }
    };
    return menu(func_arr, { "Add Common", "Remove Common", "Update Common", "List Common", "Search Common" }, "Common Readers");
}

/**
 * @brief Atualiza as informações de um leitor comum.
 */
void Common::updateReader() {
    string _old = str_cin("Actual name:");
    NODE<Reader>* temp_node = r_l->filtered_list(0)->find(new Common(_old), cmpReaderName);
    if (temp_node) {
        Common* temp_reader = (Common*)temp_node->_data();
        string _new = str_cin("Actual Name: " + temp_reader->_name() + "\n New Name: ");
        if (!r_l->filtered_list(0)->find(new Common(_new), cmpReaderName)) {
            temp_reader->_name(_new);
            cout << "Name updated successfully from " << _old << " -> " << _new << "!" << endl;
        }
        else {
            cout << _new << " already in use, try a different one please!" << endl;
        }
    }
    else {
        cout << _old << " does not exist in the system! Try other name." << endl;
    }
}

/**
 * @brief Adiciona um novo leitor comum.
 */
void Common::addReader() {
    cout << "=====Add Common's Reader=====" << endl;
    string _name = str_cin("Common's Reader name:");
    if (!r_l->find(new Common(_name), cmpReaderName)) {
        r_l->_push_back(new Common(_name));
        cout << _name << " added successfully!" << endl;
    }
    else {
        cout << _name << " already in use, please try a different one!" << endl;
    }
}

/**
 * @brief Remove um leitor comum existente.
 */
void Common::removeReader() {
    cout << "=====Remove Common's Reader=====" << endl;
    string _name = str_cin("Common's Reader name:");
    NODE<Reader>* temp_node = r_l->find(new Common(_name), cmpReaderName);
    if (temp_node) {
        r_l->remove(temp_node);
        cout << _name << " removed successfully!" << endl;
    }
    else {
        cout << _name << " not found, please try a different one!\n" << endl;
    }
}

/**
 * @brief Lista todos os leitores comuns.
 */
void Common::listReader() {
    cout << "=====List Common's Reader's=====" << endl;
    r_l->show_filtered_data(0);
}

/**
 * @brief Procura um leitor comum específico.
 */
void Common::searchReader() {
    cout << "=====List Common's Reader=====" << endl;
    string _name = str_cin("Common's Reader name:");
    NODE<Reader>* temp_node = r_l->find(new Common(_name), cmpReaderName);
    if (temp_node) {
        temp_node->show_data();
    }
    else {
        cout << _name << " not found, please try a different one!\n" << endl;
    }
}