/**
 * @file magazine.cpp
 * @brief Ficheiro de implementação para a classe Magazine.
 *
 * Este ficheiro contém a implementação dos métodos da classe Magazine, que representa
 * uma revista numa biblioteca. Inclui funcionalidades para criar, gerir e manipular
 * revistas, bem como métodos para comparar números de edição e exibir menus específicos.
 *
 * @author Hugo Freitas - PV23018
 * @version 1.0
 */

#include "./magazine.h"
#include "./gen_list.h"
#include "./newspaper.h"

extern G_List<Item>* i_l; ///< Lista global de itens.

/**
 * @brief Construtor padrão da classe Magazine.
 */
Magazine::Magazine() : Item() {}

/**
 * @brief Método para exibir o menu de gestão de revistas.
 *
 * @return O código da opção selecionada no menu.
 */
int Magazine::_menu()
{
    vector<function<void()>> func_arr = {
        [this]() { addItem(); },
        [this]() { removeItem(); },
        [this]() { updateItem(); },
        [this]() { listItem(); },
        [this]() { searchItem(); }
    };
    return menu(func_arr, { "Add Magazine Book", "Remove Magazine Book", "Edit Magazine Book", "List Magazine Book" }, "Magazine");
}

/**
 * @brief Adiciona uma nova revista à lista de itens.
 */
void Magazine::addItem()
{
    cout << "\n[+] Adding an Educational Book";
    string _title = str_cin("Enter title: ");
    string _author = str_cin("Enter author: ");
    string pub_date = str_cin("Enter publication date (YYYY-MM-DD): ");
    string _issue_number = str_cin("Enter Issue Number: ");

    i_l->push_sorted(new Magazine(_title, _author, pub_date, _issue_number), cmpItemTitle);
}

/**
 * @brief Remove uma revista da lista de itens.
 */
void Magazine::removeItem()
{
    string msg = "", svar1;
    G_List<Item>* tmp_list = i_l->filtered_list(4);
    int opt = opt_menu({ "TiTle","Author","pub_date","Issue_Number" }, "Por que atributo deseja remover o livro?");
    if (opt == 4)
    {
        string _issue_number = str_cin(" Magazine Issue Number: ");
        NODE<Item>* temp_node = tmp_list->find(new Magazine(0, "", "", "", _issue_number), cmpBookIssueNumber);
        if (temp_node) {
            i_l->remove(temp_node);
        }
        else
            msg = (_issue_number)+"not found, please try a diffrent one!";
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
        tmp_list->count(new Magazine(svar1), cmpItemPubDate)->show_data();
        int aux = int_cin("Insert the COD from Magazine you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new Magazine(aux, "", "", "", ""), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    else if (opt == 2)
    {
        cout << "Insert Title:" << endl;
        cin >> svar1;
        tmp_list->count(new Magazine(svar1), cmpItemTitle)->show_data();
        int aux = int_cin("Insert the COD from Magazine you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new Magazine(aux, "", "", "", ""), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    else if (opt == 1)
    {
        cout << "Insert Author:" << endl;
        cin >> svar1;
        tmp_list->count(new Magazine(svar1), cmpItemAuthor)->show_data();
        int aux = int_cin("Insert the COD from Magazine you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new Magazine(aux, "", "", "", ""), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    cout << ((msg != "") ? msg : "Educational Book removed successfully!") << endl;
}

/**
 * @brief Atualiza os dados de uma revista existente.
 */
void Magazine::updateItem()
{
    cout << "[+] Updating Magazine" << endl;
    i_l->show_filtered_data(4);
    int _cod = int_cin("What´s the COD of the Magazine you pretend to Update? ");
    NODE<Item>* temp_node = i_l->filtered_list(4)->find(new Magazine(_cod, "", "", "", ""), cmpItemCod);
    if (temp_node) {
        temp_node->_data()->g_editItem<Magazine>();
    }
    else
        cout << "the book(" << _cod << ") that you looking for don´t exist!" << endl;
}

/**
 * @brief Lista todas as revistas disponíveis.
 */
void Magazine::listItem()
{
    cout << "[+] Listing Magazine Books" << endl;
    i_l->show_filtered_data(4);
}

/**
 * @brief Pesquisa uma revista com base em um atributo específico.
 */
void Magazine::searchItem()
{
    cout << "[+] Searching Magazine Book" << endl;
    string msg = "", svar1;
    G_List<Item>* tmp_list = i_l->filtered_list(4);
    int opt = opt_menu({ "TiTle","Author","pub_date","Issue_Number" }, "Por que atributo deseja remover o livro?");
    if (opt == 4)
    {
        string _issue_number = str_cin(" Magazine Issue Number: ");
        NODE<Item>* temp_node = tmp_list->find(new Magazine(0, "", "", "", _issue_number), cmpBookIssueNumber);
        if (temp_node) {
            temp_node->_data()->show_data();
        }
        else
            msg = (_issue_number)+"not found, please try a diffrent one!";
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
        tmp_list->count(new Magazine(svar1), cmpItemPubDate)->show_data();
        int aux = int_cin("Insert the COD from Magazine you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new Magazine(aux, "", "", "", ""), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    else if (opt == 2)
    {
        cout << "Insert Title:" << endl;
        cin >> svar1;
        tmp_list->count(new Magazine(svar1), cmpItemTitle)->show_data();
        int aux = int_cin("Insert the COD from Magazine you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new Magazine(aux, "", "", "", ""), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    else if (opt == 1)
    {
        cout << "Insert Author:" << endl;
        cin >> svar1;
        tmp_list->count(new Magazine(svar1), cmpItemAuthor)->show_data();
        int aux = int_cin("Insert the COD from Magazine you pretend remove:");
        NODE<Item>* tmp_item = tmp_list->find(new Magazine(aux, "", "", "", ""), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with" + to_string(aux) + "and" + svar1 + "does not exist!";
    }
    cout << ((msg != "") ? msg : "Educational Book removed successfully!") << endl;
}

Settings* Magazine::settings = NULL; ///< Inicialização das configurações específicas para revistas.

/**
 * @brief Compara o número da edição de duas revistas.
 *
 * @tparam T Tipo das revistas a serem comparadas.
 * @param var1 Ponteiro para a primeira revista.
 * @param var2 Ponteiro para a segunda revista.
 * @return O resultado da comparação dos números da edição.
 */
template <class T>
int cmpBookIssueNumber(T* var1, T* var2) {
    Magazine* m1 = (Magazine*)var1, * m2 = (Magazine*)var2;
    return m1->_issue_number().compare(m2->_issue_number());
}

/**
 * @brief Construtor da classe Magazine apenas com o número da edição.
 *
 * @param _issue_number Número da edição da revista.
 */
Magazine::Magazine(string _issue_number)
    : Item(0, "", "", "") {
    issue_number = _issue_number;
}