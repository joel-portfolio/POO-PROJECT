/**
 * @file student.cpp
 * @brief Implementação da classe Student.
 * @author Tiago Xu (pvXXXXX)
 * @version 1.0
 */

#include "./student.h"
#include "./gen_list.h"

extern G_List<Settings>* s_l;

/**
 * @brief Construtor padrão da classe Student.
 */
Student::Student() : Reader() {
    department = "";
}

/**
 * @brief Construtor da classe Student com nome e departamento.
 * @param _name Nome do estudante.
 * @param _department Departamento do estudante.
 */
Student::Student(string _name, string _department) : Reader(_name) {
    department = _department;
}

/**
 * @brief Construtor da classe Student com código, nome e departamento.
 * @param _cod Código do estudante.
 * @param _name Nome do estudante.
 * @param _department Departamento do estudante.
 */
Student::Student(int _cod, string _name, string _department) : Reader(_cod, _name) {
    department = _department;
}

/**
 * @brief Exibe o menu de opções para o estudante.
 * @return Opção selecionada no menu.
 */
int Student::_menu() {
    vector<function<void()>> func_arr = {
        [this]() { addReader(); },
        [this]() { removeReader(); },
        [this]() { updateReader(); },
        [this]() { listReader(); },
        [this]() { searchReader(); }
    };
    return menu(func_arr, { "Add Student", "Remove Student", "Update Student", "List Student", "Search Student" }, "Student Readers");
}

/**
 * @brief Atualiza as informações de um estudante.
 */
void Student::updateReader() {
    G_List<Reader>* temp_list = NULL;
    int opt = opt_menu({ "Name", "Department" }, "Select what to edit:");
    if (opt == 1) {
        string _name = str_cin("From what student?");
        temp_list = r_l->count(new Student(_name, ""), cmpReaderName);
        if (temp_list->_size()) {
            temp_list->show_data();
            string _old_dep = str_cin("\nWhat department would you like to update?");
            NODE<Reader>* temp_node = temp_list->find(new Student(_name, _old_dep), cmpStudent);
            if (temp_node) {
                Student* temp_student = (Student*)temp_node->_data();
                string _dep = str_cin("Old department: " + _old_dep + "\nNew Department:");
                if (!(temp_list->find(new Student(_name, _dep), cmpStudent))) {
                    temp_student->_department(_dep);
                    cout << "Department updated successfully!" << endl;
                }
                else {
                    cout << _name << " already has the " << _dep << " department! Please try a different one!" << endl;
                }
            }
            else {
                cout << _name << " doesn't have the " << _old_dep << " department assigned yet! Please try a different one!" << endl;
            }
        }
        else {
            cout << _name << " not found! Please try a different one!" << endl;
        }
    }
    else {
        string _old_name = str_cin("What name would you like to update?");
        temp_list = r_l->count(new Student(_old_name, ""), cmpReaderName);
        if (temp_list->_size()) {
            string _name = str_cin("Old name: " + _old_name + "\nNew Name:");
            if (!(r_l->find(new Student(_name, ""), cmpReaderName))) {
                for (NODE<Reader>* temp_node = temp_list->_start(); temp_node != temp_list->_end(); temp_node = temp_node->_next()) {
                    Student* temp_student = (Student*)temp_node->_data();
                    temp_student->_name(_name);
                }
            }
            else {
                cout << _name << " already in use. Try a different one please!" << endl;
            }
        }
        else {
            cout << "No reader with the name " << _old_name << ". Try another name!" << endl;
        }
    }
}

/**
 * @brief Adiciona um novo estudante.
 */
void Student::addReader() {
    cout << "=====Add Student's Reader======" << endl;
    string _name = str_cin("Student's Reader name:"), _dep = str_cin("Student's Reader department:");
    if (!r_l->find(new Student(_name, _dep), cmpStudent)) {
        r_l->_push_back(new Student(_name, _dep));
        cout << _name << " from " << _dep << " added successfully!" << endl;
    }
    else {
        cout << _name << " already in use, please try a different one!" << endl;
    }
}

/**
 * @brief Remove um estudante existente.
 */
void Student::removeReader() {
    cout << "=====Remove Student's Reader======" << endl;
    string _name = str_cin("Student's Reader name:"), _dep = str_cin("Student's Reader Department:");
    NODE<Reader>* temp_node = r_l->find(new Student(_name, _dep), cmpStudent);
    if (temp_node) {
        r_l->remove(temp_node);
        cout << _name << " from " << _dep << " removed successfully!" << endl;
    }
    else {
        cout << _name << " from " << _dep << " not found, please try again!\n" << endl;
    }
}

/**
 * @brief Lista todos os estudantes.
 */
void Student::listReader() {
    cout << "=====List Student's Reader's======" << endl;
    r_l->show_filtered_data(2);
}

/**
 * @brief Procura um estudante específico.
 */
void Student::searchReader() {
    cout << "=====Search Student's Reader======" << endl;
    string _name = str_cin("Student's Reader name:"), _dep = str_cin("Student's Reader Department:");
    NODE<Reader>* temp_node = r_l->find(new Student(_name, _dep), cmpStudent);
    if (temp_node) {
        temp_node->show_data();
    }
    else {
        cout << _name << " from " << _dep << " not found, please try a different one!\n" << endl;
    }
}

/**
 * @brief Função de comparação para ordenar estudantes por nome e departamento.
 * @tparam T Tipo genérico.
 * @param v1 Primeiro objeto a ser comparado.
 * @param v2 Segundo objeto a ser comparado.
 * @return Resultado da comparação entre os nomes e departamentos dos estudantes.
 */
template <class T>
int cmpStudent(T* v1, T* v2) {
    Student* s1 = (Student*)v1;
    Student* s2 = (Student*)v2;
    return (s1->_department().compare(s2->_department())) && (s1->_name().compare(s2->_name()));
}