/**
 * @file newspaper.cpp
 * @brief Ficheiro de implementação para a classe Newspaper.
 *
 * Este ficheiro contém a implementação dos métodos da classe Newspaper, que representa
 * um jornal numa biblioteca. Inclui funcionalidades para criar, gerir e manipular
 * jornais, bem como métodos para comparar ISSNs e exibir menus específicos.
 *
 * @author Hugo Freitas - PV23018
 * @version 1.0
 */

#include "./newspaper.h"
#include "./usefull.h"
#include "./gen_list.h"
#include "./magazine.h"

extern G_List<Item>* i_l; ///< Lista global de itens.

Settings* Newspaper::settings = NULL; ///< Inicialização das configurações específicas para jornais.

/**
 * @brief Compara o ISSN de dois jornais.
 *
 * @tparam T Tipo dos jornais a serem comparados.
 * @param var1 Ponteiro para o primeiro jornal.
 * @param var2 Ponteiro para o segundo jornal.
 * @return O resultado da comparação dos ISSNs.
 */
template <class T>
int cmpBookIssn(T* var1, T* var2) {
    Newspaper* n1 = (Newspaper*)var1, * n2 = (Newspaper*)var2;
    return n1->_issn().compare(n2->_issn());
}

/**
 * @brief Construtor da classe Newspaper apenas com o ISSN.
 *
 * @param _issn Número de identificação único do jornal (ISSN).
 */
Newspaper::Newspaper(string _issn)
    : Item(0, "", "", "") {
    issn = _issn;
}

/**
 * @brief Construtor padrão da classe Newspaper.
 */
Newspaper::Newspaper() : Item() {}

/**
 * @brief Método para exibir o menu de gestão de jornais.
 *
 * @return O código da opção selecionada no menu.
 */
int Newspaper::_menu()
{
    vector<function<void()>> func_arr = {
        [this]() { addItem(); },
        [this]() { removeItem(); },
        [this]() { updateItem(); },
        [this]() { listItem(); },
        [this]() { searchItem(); }
    };
    return menu(func_arr, { "Add Newspaper Book", "Remove Newspaper Book", "Edit Newspaper Book", "List Newspaper Book" }, "Newspaper");
}

/**
 * @brief Adiciona um novo jornal à lista de itens.
 */
void Newspaper::addItem()
{
    cout << "\n[+] Adding an Educational Book";
    string _title = str_cin("Enter title: ");
    string _author = str_cin("Enter author: ");
    string _pub_date = str_cin("Enter publication date (YYYY-MM-DD): ");
    string _issn = str_cin("Enter ISSN: ");

    i_l->push_sorted(new Newspaper(_title, _author, _pub_date, _issn), cmpItemTitle);
}

/**
 * @brief Remove um jornal da lista de itens.
 */
void Newspaper::removeItem()
{
    string msg = "", svar1;
    G_List<Item>* tmp_list = i_l->filtered_list(3);
    int opt = opt_menu({ "Title","Author","pub_date","ISSN" }, "Por que atributo deseja remover o livro?");
    if (opt == 4)
    {
        string _issn = str_cin(" Newspaper ISSN: ");
        NODE<Item>* temp_node = tmp_list->find(new Newspaper(0, "", "", "", _issn), cmpBookIssueNumber);
        if (temp_node) {
            i_l->remove(temp_node);
        }
        else
            msg = (_issn)+"not found, please try a diffrent one!";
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
        tmp_list->count(new Newspaper(0, "", "", svar1, ""), cmpItemPubDate)->show_data();
        int aux = int_cin("Insert the COD from Newspaper you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new Newspaper(aux, "", "", "", ""), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    else if (opt == 2)
    {
        cout << "Insert Title:" << endl;
        cin >> svar1;
        tmp_list->count(new Newspaper(0, svar1, "", "", ""), cmpItemTitle)->show_data();
        int aux = int_cin("Insert the COD from Newspaper you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new Newspaper(aux, "", "", "", ""), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    else if (opt == 1)
    {
        cout << "Insert Author:" << endl;
        cin >> svar1;
        tmp_list->count(new Newspaper(0, "", svar1, "", ""), cmpItemAuthor)->show_data();
        int aux = int_cin("Insert the COD from Newspaper you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new Newspaper(aux, "", "", "", ""), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    cout << ((msg != "") ? msg : "Educational Book removed successfully!") << endl;
}

/**
 * @brief Atualiza os dados de um jornal existente.
 */
void Newspaper::updateItem()
{
    cout << "[+] Updating Newspaper" << endl;
    i_l->show_filtered_data(3);
    int _cod = int_cin("What´s the COD of the Newspaper you pretend to Update? ");
    NODE<Item>* temp_node = i_l->filtered_list(3)->find(new Newspaper(_cod, "", "", "", ""), cmpItemCod);
    if (temp_node) {
        temp_node->_data()->g_editItem<Newspaper>();
    }
    else
        cout << "the book(" << _cod << ") that you looking for don´t exist!" << endl;
}

/**
 * @brief Lista todos os jornais disponíveis.
 */
void Newspaper::listItem()
{
    cout << "[+] Listing Newspaper Books" << endl;
    i_l->show_filtered_data(3);
}

/**
 * @brief Pesquisa um jornal com base em um atributo específico.
 */
void Newspaper::searchItem()
{
    cout << "[+] Searching Newspaper Book" << endl;
    string msg = "", svar1;
    G_List<Item>* tmp_list = i_l->filtered_list(3);
    int opt = opt_menu({ "Title","Author","pub_date","ISSN" }, "Por que atributo deseja remover o livro?");
    if (opt == 4)
    {
        string _issn = str_cin(" Newspaper ISSN: ");
        NODE<Item>* temp_node = tmp_list->find(new Newspaper(0, "", "", "", _issn), cmpBookIssueNumber);
        if (temp_node) {
            temp_node->_data()->show_data();
        }
        else
            msg = (_issn)+"not found, please try a diffrent one!";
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
        tmp_list->count(new Newspaper(0, "", "", svar1, ""), cmpItemPubDate)->show_data();
        int aux = int_cin("Insert the COD from Newspaper you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new Newspaper(aux, "", "", "", ""), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    else if (opt == 2)
    {
        cout << "Insert Title:" << endl;
        cin >> svar1;
        tmp_list->count(new Newspaper(0, svar1, "", "", ""), cmpItemTitle)->show_data();
        int aux = int_cin("Insert the COD from Newspaper you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new Newspaper(aux, "", "", "", ""), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    else if (opt == 1)
    {
        cout << "Insert Author:" << endl;
        cin >> svar1;
        tmp_list->count(new Newspaper(0, "", svar1, "", ""), cmpItemAuthor)->show_data();
        int aux = int_cin("Insert the COD from Newspaper you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new Newspaper(aux, "", "", "", ""), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    cout << ((msg != "") ? msg : "Educational Book removed successfully!") << endl;
}