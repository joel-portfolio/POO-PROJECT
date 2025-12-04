/**
 * @file senior.cpp
 * @brief Implementação da classe Senior.
 * @author Tiago Xu (pvXXXXX)
 * @version 1.0
 */

#include "./senior.h"
#include "./settings.h"

 /**
  * @brief Construtor padrão da classe Senior.
  */
Senior::Senior() : Reader() {}

/**
 * @brief Construtor da classe Senior com nome.
 * @param _name Nome do leitor sénior.
 */
Senior::Senior(string _name) : Reader(_name) {}

/**
 * @brief Construtor da classe Senior com código e nome.
 * @param _cod Código do leitor sénior.
 * @param _name Nome do leitor sénior.
 */
Senior::Senior(int _cod, string _name) : Reader(_cod, _name) {}

/**
 * @brief Destrutor da classe Senior.
 */
Senior::~Senior() {}

/**
 * @brief Retorna os dados do leitor sénior num formato adequado para ficheiro.
 * @return String com os dados formatados.
 */
string Senior::file_data() const {
    return "r_se" + Reader::file_data();
}

/**
 * @brief Exibe os dados do leitor sénior.
 * @param data Informação adicional a ser exibida.
 */
void Senior::show_data(string data) const {
    Reader::show_data();
}

/**
 * @brief Exibe o menu de opções para o leitor sénior.
 * @return Opção selecionada no menu.
 */
int Senior::_menu() {
    vector<function<void()>> func_arr = {
        [this]() { addReader(); },
        [this]() { removeReader(); },
        [this]() { updateReader(); },
        [this]() { listReader(); },
        [this]() { searchReader(); }
    };
    return menu(func_arr, { "Add Senior", "Remove Senior", "Update Senior", "List Senior", "Search Senior" }, "Senior Readers");
}

/**
 * @brief Atualiza as informações de um leitor sénior.
 */
void Senior::updateReader() {
    string _old = str_cin("Actual name:");
    NODE<Reader>* temp_node = r_l->filtered_list(0)->find(new Senior(_old), cmpReaderName);
    if (temp_node) {
        Senior* temp_reader = (Senior*)temp_node->_data();
        string _new = str_cin("Actual Name: " + temp_reader->_name() + "\n New Name: ");
        if (!r_l->filtered_list(0)->find(new Senior(_new), cmpReaderName)) {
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
 * @brief Adiciona um novo leitor sénior.
 */
void Senior::addReader() {
    cout << "=====Add Senior's Reader=====" << endl;
    string _name = str_cin("Senior's Reader name:");
    if (!r_l->find(new Senior(_name), cmpReaderName)) {
        r_l->_push_back(new Senior(_name));
        cout << _name << " added successfully!" << endl;
    }
    else {
        cout << _name << " already in use, please try a different one!" << endl;
    }
}

/**
 * @brief Remove um leitor sénior existente.
 */
void Senior::removeReader() {
    cout << "=====Remove Senior's Reader=====" << endl;
    string _name = str_cin("Senior's Reader name:");
    NODE<Reader>* temp_node = r_l->find(new Senior(_name), cmpReaderName);
    if (temp_node) {
        r_l->remove(temp_node);
        cout << _name << " removed successfully!" << endl;
    }
    else {
        cout << _name << " not found, please try a different one!\n" << endl;
    }
}

/**
 * @brief Lista todos os leitores seniores.
 */
void Senior::listReader() {
    cout << "=====List Senior's Reader's=====" << endl;
    r_l->show_filtered_data(1);
}

/**
 * @brief Procura um leitor sénior específico.
 */
void Senior::searchReader() {
    cout << "=====List Senior's Reader=====" << endl;
    string _name = str_cin("Senior's Reader name:");
    NODE<Reader>* temp_node = r_l->find(new Senior(_name), cmpReaderName);
    if (temp_node) {
        temp_node->show_data();
    }
    else {
        cout << _name << " not found, please try a different one!\n" << endl;
    }
}