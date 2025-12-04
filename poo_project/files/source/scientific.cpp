/**
 * @file scientific.cpp
 * @brief Ficheiro de implementação para a classe Scientific.
 *
 * Este ficheiro contém a implementação dos métodos da classe Scientific, que representa
 * um livro científico numa biblioteca. Inclui funcionalidades para criar, gerir e manipular
 * livros científicos, bem como métodos para comparar campos de estudo e exibir menus específicos.
 *
 * @author Hugo Freitas - PV23018
 * @version 1.0
 */

#include "./scientific.h"
#include "./gen_list.h"
#include "./educational.h"
#include "./scifi.h"

extern G_List<Item>* i_l; ///< Lista global de itens.

/**
 * @brief Compara o campo de estudo de dois livros científicos.
 *
 * @tparam T Tipo dos livros científicos a serem comparados.
 * @param s1 Ponteiro para o primeiro livro científico.
 * @param s2 Ponteiro para o segundo livro científico.
 * @return O resultado da comparação dos campos de estudo.
 */
template<class T>
int cmpSBFieldStudy(T* s1, T* s2) {
    Scientific* c1 = (Scientific*)s1;
    Scientific* c2 = (Scientific*)s2;
    return c1->_field_of_study().compare(c2->_field_of_study());
}

/**
 * @brief Compara o campo de estudo de dois livros científicos com base no ISBN.
 *
 * @tparam T Tipo dos livros científicos a serem comparados.
 * @param s1 Ponteiro para o primeiro livro científico.
 * @param s2 Ponteiro para o segundo livro científico.
 * @return O resultado da comparação dos campos de estudo com base no ISBN.
 */
template<class T>
int cmpSBFieldStudybyISBN(T* s1, T* s2)
{
    if (!s1 || !s2) return 0; // Evita ponteiros nulos

    Scientific* sc1 = (Scientific*)s1;
    Scientific* sc2 = (Scientific*)s2;

    if (!sc1 || !sc2) return 0; // Garante que os objetos são da classe correta

    // Comparação primária pelo campo de estudo
    int cmp = sc1->_field_of_study().compare(sc2->_field_of_study());
    if (cmp != 0) return cmp; // Se forem diferentes, retorna o resultado

    // Se os campos de estudo forem iguais, compara pelo ISBN
    return (sc1->_isbn() < sc2->_isbn()) ? -1 : (sc1->_isbn() > sc2->_isbn() ? 1 : 0);
}

/**
 * @brief Construtor da classe Scientific apenas com o campo de estudo.
 *
 * @param _field_of_study Campo de estudo do livro científico.
 */
Scientific::Scientific(string _field_of_study)
    : Book(0, "", "", "", 0) {
    field_of_study = _field_of_study;
}

/**
 * @brief Construtor padrão da classe Scientific.
 */
Scientific::Scientific() : Book() {}

/**
 * @brief Método para exibir o menu de gestão de livros científicos.
 *
 * @return O código da opção selecionada no menu.
 */
int Scientific::_menu()
{
    vector<function<void()>> func_arr = {
        [this]() { addItem(); },
        [this]() { removeItem(); },
        [this]() { updateItem(); },
        [this]() { listItem(); },
        [this]() { searchItem(); }
    };
    return menu(func_arr, { "Add Scientific Book", "Remove Scientific Book", "Edit Scientific Book", "List Scientific Book" }, "Scientific");
}

/**
 * @brief Adiciona um novo livro científico à lista de itens.
 */
void Scientific::addItem()
{
    cout << "\n[+] Adding a Scientific Book";
    string _title = str_cin("Enter title: ");
    string _author = str_cin("Enter author: ");
    string _pub_date = str_cin("Enter publication date (YYYY-MM-DD): ");
    int _isbn = int_cin("Enter ISBN: ");
    if (!(i_l->filtered_list(1)->find(new Scientific(0, "", "", "", _isbn, ""), cmpBookIsbn)))
        i_l->push_sorted(new Educational(_title, _author, _pub_date, _isbn, str_cin("Enter Field of Study: ")), cmpItemTitle);
    else
        cout << _isbn << " already used by other book! Please try a different one." << endl;
}

/**
 * @brief Remove um livro científico da lista de itens.
 */
void Scientific::removeItem()
{
    string msg = "", svar1;
    G_List<Item>* tmp_list = i_l->filtered_list(1);
    int opt = opt_menu({ "Author","Title","pub_date","ISBN","Field of Study" }, "Por que atributo deseja remover o livro?");
    if (opt == 5)
    {
        svar1 = str_cin("Insert Field of Study: ");
        tmp_list->count(new Scientific(svar1), cmpSBFieldStudy)->show_data();
        int aux = int_cin("Insert the COD from Scientific Book you pretend remove: ");
        NODE<Item>* tmp_item = tmp_list->find(new Scientific(aux, "", "", "", 0, ""), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with " + to_string(aux) + " and " + svar1 + " does not exist!";
    }
    else if (opt == 4)
    {
        int _isbn = int_cin("Scientific book ISBN: ");
        NODE<Item>* temp_node = tmp_list->find(new Scientific(0, "", "", "", _isbn, ""), cmpBookIsbn);
        if (temp_node) {
            i_l->remove(temp_node);
        }
        else
            msg = to_string(_isbn) + " not found, please try a different one!";
    }
    else if (opt == 3)
    {
        cout << "Insert Pub Date (DD-MM-YYYY):" << endl;
        cin >> svar1;
        if (!Date(svar1).valid())
        {
            cout << "Formato de data incorreto! Tente novamente." << endl;
            return;
        }
        tmp_list->count(new Scientific(svar1), cmpItemPubDate)->show_data();
        int aux = int_cin("Insert the COD from Scientific Book you pretend remove: ");
        NODE<Item>* tmp_item = tmp_list->find(new Scientific(aux, "", "", "", 0, ""), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with " + to_string(aux) + " and " + svar1 + " does not exist!";
    }
    else if (opt == 2)
    {
        cout << "Insert Title:" << endl;
        cin >> svar1;
        tmp_list->count(new Scientific(svar1), cmpItemTitle)->show_data();
        int aux = int_cin("Insert the COD from Scientific Book you pretend remove: ");
        NODE<Item>* tmp_item = tmp_list->find(new Scientific(aux, "", "", "", 0, ""), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with " + to_string(aux) + " and " + svar1 + " does not exist!";
    }
    else if (opt == 1)
    {
        cout << "Insert Author:" << endl;
        cin >> svar1;
        tmp_list->count(new Scientific(svar1), cmpItemAuthor)->show_data();
        int aux = int_cin("Insert the COD from Scientific Book you pretend remove: ");
        NODE<Item>* tmp_item = tmp_list->find(new Scientific(aux, "", "", "", 0, ""), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with " + to_string(aux) + " and " + svar1 + " does not exist!";
    }
    cout << ((msg != "") ? msg : "Scientific Book removed successfully!") << endl;
}

/**
 * @brief Atualiza os dados de um livro científico existente.
 */
void Scientific::updateItem()
{
    cout << "[+] Updating Scientific Book" << endl;
    i_l->show_filtered_data(1);
    int _cod = int_cin("What´s the COD of the book you pretend to Update? ");
    NODE<Item>* temp_node = i_l->filtered_list(1)->find(new Scientific(_cod, "", "", "", 0, ""), cmpBookIsbn);
    if (temp_node) {
        temp_node->_data()->g_editItem<Scientific>();
    }
    else
        cout << "the book(" << _cod << ") that you looking for don´t exist!" << endl;
}

/**
 * @brief Lista todos os livros científicos disponíveis.
 */
void Scientific::listItem()
{
    cout << "[+] Listing Scientific Books" << endl;
    i_l->show_filtered_data(1);
}

/**
 * @brief Pesquisa um livro científico com base em um atributo específico.
 */
void Scientific::searchItem()
{
    cout << "[+] Searching Scientific Book" << endl;
    string msg = "", svar1;
    G_List<Item>* tmp_list = i_l->filtered_list(1);
    int opt = opt_menu({ "Author","Title","pub_date","ISBN","Field of Study" }, "Por que atributo deseja remover o livro?");
    if (opt == 5)
    {
        svar1 = str_cin("Insert Field of Study: ");
        tmp_list->count(new Scientific(svar1), cmpSBFieldStudy)->show_data();
        int aux = int_cin("Insert the COD from Scientific Book you pretend remove: ");
        NODE<Item>* tmp_item = tmp_list->find(new Scientific(aux, "", "", "", 0, ""), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with " + to_string(aux) + " and " + svar1 + " does not exist!";
    }
    else if (opt == 4)
    {
        int _isbn = int_cin("Scientific book ISBN: ");
        NODE<Item>* temp_node = tmp_list->find(new Scientific(0, "", "", "", _isbn, ""), cmpBookIsbn);
        if (temp_node) {
            temp_node->_data()->show_data();
        }
        else
            msg = to_string(_isbn) + " not found, please try a different one!";
    }
    else if (opt == 3)
    {
        cout << "Insert Pub Date (DD-MM-YYYY):" << endl;
        cin >> svar1;
        if (!Date(svar1).valid())
        {
            cout << "Formato de data incorreto! Tente novamente." << endl;
            return;
        }
        tmp_list->count(new Scientific(svar1), cmpItemPubDate)->show_data();
        int aux = int_cin("Insert the COD from Scientific Book you pretend remove: ");
        NODE<Item>* tmp_item = tmp_list->find(new Scientific(aux, "", "", "", 0, ""), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with " + to_string(aux) + " and " + svar1 + " does not exist!";
    }
    else if (opt == 2)
    {
        cout << "Insert Title:" << endl;
        cin >> svar1;
        tmp_list->count(new Scientific(svar1), cmpItemTitle)->show_data();
        int aux = int_cin("Insert the COD from Scientific Book you pretend remove: ");
        NODE<Item>* tmp_item = tmp_list->find(new Scientific(aux, "", "", "", 0, ""), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with " + to_string(aux) + " and " + svar1 + " does not exist!";
    }
    else if (opt == 1)
    {
        cout << "Insert Author:" << endl;
        cin >> svar1;
        tmp_list->count(new Scientific(svar1), cmpItemAuthor)->show_data();
        int aux = int_cin("Insert the COD from Scientific Book you pretend remove: ");
        NODE<Item>* tmp_item = tmp_list->find(new Scientific(aux, "", "", "", 0, ""), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with " + to_string(aux) + " and " + svar1 + " does not exist!";
    }
    cout << ((msg != "") ? msg : "Scientific Book removed successfully!") << endl;
}