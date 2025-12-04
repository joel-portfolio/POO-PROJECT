/**
 * @file teacher.cpp
 * @brief Implementação da classe Teacher.
 * @author Tiago Xu (pvXXXXX)
 * @version 1.0
 */

#include "./teacher.h"
#include "./settings.h"

extern G_List<Settings>* s_l;

/**
 * @brief Construtor padrão da classe Teacher.
 */
Teacher::Teacher() : Reader() {}

/**
 * @brief Construtor da classe Teacher com nome.
 * @param _name Nome do professor.
 */
Teacher::Teacher(string _name) : Reader(_name) {}

/**
 * @brief Construtor da classe Teacher com código e nome.
 * @param _cod Código do professor.
 * @param _name Nome do professor.
 */
Teacher::Teacher(int _cod, string _name) : Reader(_cod, _name) {}

/**
 * @brief Exibe o menu de opções para o professor.
 * @return Opção selecionada no menu.
 */
int Teacher::_menu() {
    vector<function<void()>> func_arr = {
        [this]() { addReader(); },
        [this]() { removeReader(); },
        [this]() { updateReader(); },
        [this]() { listReader(); },
        [this]() { searchReader(); }
    };
    return menu(func_arr, { "Add Teacher", "Remove Teacher", "Update Teacher", "List Teacher", "Search Teacher" }, "Teacher Readers");
}

/**
 * @brief Atualiza as informações de um professor.
 */
void Teacher::updateReader() {
    string _old = str_cin("Actual name:");
    NODE<Reader>* temp_node = r_l->filtered_list(0)->find(new Teacher(_old), cmpReaderName);
    if (temp_node) {
        Teacher* temp_reader = (Teacher*)temp_node->_data();
        string _new = str_cin("Actual Name: " + temp_reader->_name() + "\n New Name: ");
        if (!r_l->filtered_list(0)->find(new Teacher(_new), cmpReaderName)) {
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
 * @brief Adiciona um novo professor.
 */
void Teacher::addReader() {
    cout << "=====Add Teacher's Reader=====" << endl;
    string _name = str_cin("Teacher's Reader name:");
    if (!r_l->find(new Teacher(_name), cmpReaderName)) {
        r_l->_push_back(new Teacher(_name));
        cout << _name << " added successfully!" << endl;
    }
    else {
        cout << _name << " already in use, please try a different one!" << endl;
    }
}

/**
 * @brief Remove um professor existente.
 */
void Teacher::removeReader() {
    cout << "=====Remove Teacher's Reader=====" << endl;
    string _name = str_cin("Teacher's Reader name:");
    NODE<Reader>* temp_node = r_l->find(new Teacher(_name), cmpReaderName);
    if (temp_node) {
        r_l->remove(temp_node);
        cout << _name << " removed successfully!" << endl;
    }
    else {
        cout << _name << " not found, please try a different one!\n" << endl;
    }
}

/**
 * @brief Lista todos os professores.
 */
void Teacher::listReader() {
    cout << "=====List Teacher's Reader's=====" << endl;
    r_l->show_filtered_data(2);
}

/**
 * @brief Procura um professor específico.
 */
void Teacher::searchReader() {
    cout << "=====List Teacher's Reader=====" << endl;
    string _name = str_cin("Teacher's Reader name:");
    NODE<Reader>* temp_node = r_l->find(new Teacher(_name), cmpReaderName);
    if (temp_node) {
        temp_node->show_data();
    }
    else {
        cout << _name << " not found, please try a different one!\n" << endl;
    }
}