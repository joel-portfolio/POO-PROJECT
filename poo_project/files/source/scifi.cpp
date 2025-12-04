/**
 * @file scifi.cpp
 * @brief Ficheiro de implementação para a classe SciFi.
 *
 * Este ficheiro contém a implementação dos métodos da classe SciFi, que representa
 * um livro de ficção científica numa biblioteca. Inclui funcionalidades para criar,
 * gerir e manipular livros de ficção científica, bem como métodos para comparar ISBNs
 * e exibir menus específicos.
 *
 * @author Hugo Freitas - PV23018
 * @version 1.0
 */

#include "./scifi.h"
#include "./gen_list.h"
#include "./educational.h"
#include "./scientific.h"

extern G_List<Item>* i_l; ///< Lista global de itens.

/**
 * @brief Construtor padrão da classe SciFi.
 */
SciFi::SciFi() : Book() {}

/**
 * @brief Método para exibir o menu de gestão de livros de ficção científica.
 *
 * @return O código da opção selecionada no menu.
 */
int SciFi::_menu()
{
    vector<function<void()>> func_arr = {
        [this]() { addItem(); },
        [this]() { removeItem(); },
        [this]() { updateItem(); },
        [this]() { listItem(); },
        [this]() { searchItem(); }
    };
    return menu(func_arr, { "Add SciFi Book", "Remove SciFi Book", "Edit SciFi Book", "List SciFi Book" }, "SciFi");
}

/**
 * @brief Adiciona um novo livro de ficção científica à lista de itens.
 */
void SciFi::addItem()
{
    cout << "\n[+] Adding an SciFi Book";
    string _title = str_cin("Enter title: ");
    string _author = str_cin("Enter author: ");
    string _pub_date = str_cin("Enter publication date (YYYY-MM-DD): ");
    int _isbn = int_cin("Enter ISBN: ");
    if (!(i_l->filtered_list(1)->find(new SciFi(0, "", "", "", _isbn), cmpBookIsbn)))
        i_l->push_sorted(new SciFi(_title, _author, _pub_date, _isbn), cmpItemTitle);
    else
        cout << _isbn << "already used by other book! Please try a different one." << endl;
}

/**
 * @brief Remove um livro de ficção científica da lista de itens.
 */
void SciFi::removeItem()
{
    string msg = "", svar1;
    G_List<Item>* tmp_list = i_l->filtered_list(2);
    int opt = opt_menu({ "Author","Title","pub_date","ISBN" }, "Por que atributo deseja remover o livro?");
    if (opt == 4)
    {
        int _isbn = int_cin("SciFi book ISBN: ");
        NODE<Item>* temp_node = tmp_list->find(new SciFi(0, "", "", "", _isbn), cmpBookIsbn);
        if (temp_node) {
            i_l->remove(temp_node);
        }
        else
            msg = to_string(_isbn) + "not found, please try a diffrent one!";
    }
    else if (opt == 3)
    {
        cout << "Insert Pub Date(DD-MM-YYYY):" << endl;
        cin >> svar1;
        if (!Date(svar1).valid())
        {
            cout << "Formato de data incorreto! Tente novamente." << endl;
            return;
        }
        tmp_list->count(new SciFi(0, "", "", svar1, 0), cmpItemPubDate)->show_data();
        int aux = int_cin("Insert the COD from SciFi Book you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new SciFi(aux, "", "", "", 0), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    else if (opt == 2)
    {
        cout << "Insert Title:" << endl;
        cin >> svar1;
        tmp_list->count(new SciFi(0, svar1, "", "", 0), cmpItemTitle)->show_data();
        int aux = int_cin("Insert the COD from SciFi Book you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new SciFi(aux, "", "", "", 0), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    else if (opt == 1)
    {
        cout << "Insert Author:" << endl;
        cin >> svar1;
        tmp_list->count(new SciFi(0, "", svar1, "", 0), cmpItemAuthor)->show_data();
        int aux = int_cin("Insert the COD from SciFi Book you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new SciFi(aux, "", "", "", 0), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    cout << ((msg != "") ? msg : "SciFi Book removed successfully!") << endl;
}

/**
 * @brief Atualiza os dados de um livro de ficção científica existente.
 */
void SciFi::updateItem()
{
    cout << "[+] Updating SciFi Book" << endl;
    i_l->show_filtered_data(2);
    int _cod = int_cin("What´s the COD of the book you pretend to Update? ");
    NODE<Item>* temp_node = i_l->filtered_list(2)->find(new SciFi(_cod, "", "", "", 0), cmpBookIsbn);
    if (temp_node) {
        temp_node->_data()->g_editItem<SciFi>();
    }
    else
        cout << "the book(" << _cod << ") that you looking for don´t exist!" << endl;
}

/**
 * @brief Lista todos os livros de ficção científica disponíveis.
 */
void SciFi::listItem()
{
    cout << "[+] Listing SciFi Books" << endl;
    i_l->show_filtered_data(2);
}

/**
 * @brief Pesquisa um livro de ficção científica com base em um atributo específico.
 */
void SciFi::searchItem()
{
    cout << "[+] Searching SciFi Book" << endl;
    string msg = "", svar1;
    G_List<Item>* tmp_list = i_l->filtered_list(2);
    int opt = opt_menu({ "Author","Title","pub_date","ISBN" }, "Por que atributo deseja remover o livro?");
    if (opt == 4)
    {
        int _isbn = int_cin("SciFi book ISBN: ");
        NODE<Item>* temp_node = tmp_list->find(new SciFi(0, "", "", "", _isbn), cmpBookIsbn);
        if (temp_node) {
            temp_node->_data()->show_data();
        }
        else
            msg = to_string(_isbn) + "not found, please try a diffrent one!";
    }
    else if (opt == 3)
    {
        cout << "Insert Pub Date(DD-MM-YYYY):" << endl;
        cin >> svar1;
        if (!Date(svar1).valid())
        {
            cout << "Formato de data incorreto! Tente novamente." << endl;
            return;
        }
        tmp_list->count(new SciFi(0, "", "", svar1, 0), cmpItemPubDate)->show_data();
        int aux = int_cin("Insert the COD from SciFi Book you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new SciFi(aux, "", "", "", 0), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    else if (opt == 2)
    {
        cout << "Insert Title:" << endl;
        cin >> svar1;
        tmp_list->count(new SciFi(0, svar1, "", "", 0), cmpItemTitle)->show_data();
        int aux = int_cin("Insert the COD from SciFi Book you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new SciFi(aux, "", "", "", 0), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    else if (opt == 1)
    {
        cout << "Insert Author:" << endl;
        cin >> svar1;
        tmp_list->count(new SciFi(0, "", svar1, "", 0), cmpItemAuthor)->show_data();
        int aux = int_cin("Insert the COD from SciFi Book you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new SciFi(aux, "", "", "", 0), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    cout << ((msg != "") ? msg : "SciFi Book removed successfully!") << endl;
}