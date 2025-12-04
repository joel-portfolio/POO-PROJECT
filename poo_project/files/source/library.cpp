/**
 * @file library.cpp
 * @brief Implementação das funções e métodos da classe Library.
 * @author Joel Martins (pv28262)
 * @version 1.0
 */

#include "./common.h"
#include "./senior.h"
#include "./student.h"
#include "./teacher.h"
#include "./magazine.h"
#include "./educational.h"
#include "./scientific.h"
#include "./scifi.h"
#include "./newspaper.h"
#include "./reservation.h"
#include "./loan.h"

 /**
  * @brief Construtor da classe Library.
  * @details Inicializa as listas de configurações, itens, leitores, empréstimos e reservas.
  *          Define as configurações para livros, revistas e jornais.
  */
Library::Library() {
    s_l = new G_List<Settings>();
    i_l = new G_List<Item>();
    r_l = new G_List<Reader>();
    l_l = new G_List<Loan>();
    reservation_l = new G_List<Reservation>();

    // Define as configurações para livros, revistas e jornais
    Book::_settings(s_l->find(new Settings(4), cmpSettingsCod)->_data());
    Magazine::_settings(s_l->find(new Settings(5), cmpSettingsCod)->_data());
    Newspaper::_settings(s_l->find(new Settings(6), cmpSettingsCod)->_data());
}

/**
 * @brief Destrutor da classe Library.
 * @details Libera a memória alocada para as listas e redefine as configurações para NULL.
 */
Library::~Library() {
    Book::_settings(NULL);
    Magazine::_settings(NULL);
    Newspaper::_settings(NULL);
    delete reservation_l;
    delete l_l;
    delete r_l;
    delete i_l;
    delete s_l;
}

/**
 * @brief Realiza o login de um leitor na biblioteca.
 * @details Solicita o nome do leitor e verifica se ele está registrado.
 *          Se o leitor estiver registrado, exibe o menu principal.
 *          Caso contrário, exibe uma mensagem de erro.
 */
void Library::login() {
    string name;
    do {
        name = "";
        cout << "\nLogin:\n\tName:";
        _getline(cin, name);
        NODE<Reader>* aux = r_l->find(new Reader(name), cmpReaderName);
        if (aux) {
            curr_reader = aux->_data();
            break;
        }
        else {
            system("cls");
            cout << "No " << name << " in our records!" << endl;
        }
    } while (true);

    if (!curr_reader) exit(1);

    // Verifica se o leitor tem empréstimos pendentes
    G_List<Loan>* temp_list = l_l->count(new Loan(curr_reader), countReaderLoan);
    if (temp_list->_size()) {
        if (Library::getReaderSettings(curr_reader)->_can_prorrogation_reservation())
            cout << "If you have any fine to pay, you can always do a prorrogation to extend your delivery date!" << endl;
        else
            cout << "You have " << temp_list->_size() << " Items to deliver!";
    }
    _menu();
}

/**
 * @brief Retorna as configurações para um leitor específico.
 * @param reader Ponteiro para o leitor.
 * @return Ponteiro para as configurações do leitor.
 */
Settings* Library::getReaderSettings(Reader* reader) {
    if (dynamic_cast<Student*>(reader))
        return Library::_settings<Student>();
    else if (dynamic_cast<Teacher*>(reader))
        return Library::_settings<Teacher>();
    else if (dynamic_cast<Common*>(reader))
        return Library::_settings<Common>();
    else if (dynamic_cast<Senior*>(reader))
        return Library::_settings<Senior>();
    else return NULL;
}

/**
 * @brief Retorna as configurações específicas para um tipo de leitor.
 * @tparam T Tipo de leitor (Student, Teacher, Senior, Common).
 * @return Ponteiro para as configurações do leitor.
 */
template<class T>
Settings* Library::_settings() {
    if (is_same<T, Student>::value)
        return s_l->find(new Settings(0), cmpSettingsCod)->_data();
    else if (is_same<T, Teacher>::value)
        return s_l->find(new Settings(1), cmpSettingsCod)->_data();
    else if (is_same<T, Senior>::value)
        return s_l->find(new Settings(2), cmpSettingsCod)->_data();
    else if (is_same<T, Common>::value)
        return s_l->find(new Settings(3), cmpSettingsCod)->_data();
    else if (is_same<T, Educational>::value || is_same<T, Scientific>::value || is_same<T, SciFi>::value)
        return s_l->find(new Settings(4), cmpSettingsCod)->_data();
    else if (is_same<T, Magazine>::value)
        return s_l->find(new Settings(5), cmpSettingsCod)->_data();
    else if (is_same<T, Newspaper>::value)
        return s_l->find(new Settings(6), cmpSettingsCod)->_data();
    return NULL;
}

/**
 * @brief Lê uma string da entrada do utilizador.
 * @param question Pergunta a ser exibida ao utilizador.
 * @return String inserida pelo utilizador.
 */
string Library::str_cin(string question) {
    string answer = "";
    cout << '\n' << question << endl;
    _getline(cin, answer);
    return answer;
}

/**
 * @brief Lê um inteiro da entrada do utilizador.
 * @param question Pergunta a ser exibida ao utilizador.
 * @return Inteiro inserido pelo utilizador.
 */
int Library::int_cin(string question) {
    int answer = 0;
    cout << '\n' << question << endl;
    cin >> answer;
    return answer;
}

/**
 * @brief Exibe o menu principal da biblioteca.
 * @return Opção selecionada pelo utilizador.
 */
int Library::_menu() {
    vector<Library*> items_arr = {
        new Item(),    // Item é derivado de Library
        new Reader(),  // Reader é derivado de Library
        new Loan(),    // Loan é derivado de Library
        new Settings() // Settings é derivado de Library
    };

    vector<function<void()>> func_arr = {
        [items_arr]() { items_arr[0]->_menu(); },
        [items_arr]() { items_arr[1]->_menu(); },
        [items_arr]() { items_arr[2]->_menu(); },
        [items_arr]() { items_arr[3]->_menu(); }
    };

    int opt = menu(func_arr, { "Item Management", "Reader Management", "Loan Management", "Setting Management" }, "Main");

    // Libera a memória alocada para os itens do menu
    for (auto item : items_arr) {
        delete item;
    }
    return opt;
}