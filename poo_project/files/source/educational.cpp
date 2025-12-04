/**
 * @file educational.cpp
 * @brief Ficheiro de implementação para a classe Educational.
 *
 * Este ficheiro contém a implementação dos métodos da classe Educational, que representa
 * um livro educativo numa biblioteca. Inclui funcionalidades para criar, gerir e manipular
 * livros educativos, bem como métodos para comparar níveis de educação e exibir menus específicos.
 *
 * @author Hugo Freitas - PV23018
 * @version 1.0
 */

#include "./educational.h"
#include "./gen_list.h"
#include "./scientific.h"
#include "./scifi.h"

 /**
  * @brief Construtor da classe Educational apenas com o nível de educação.
  *
  * @param _education_level Nível de educação do livro educativo.
  */
Educational::Educational(string _education_level)
    : Book() {
    education_level = _education_level;
}

/**
 * @brief Construtor padrão da classe Educational.
 */
Educational::Educational() : Book() {}

/**
 * @brief Compara o nível de educação de dois livros educativos.
 *
 * @tparam T Tipo dos livros educativos a serem comparados.
 * @param b1 Ponteiro para o primeiro livro educativo.
 * @param b2 Ponteiro para o segundo livro educativo.
 * @return O resultado da comparação dos níveis de educação.
 */
template <class T>
int cmpEBEducationLevel(T* b1, T* b2) {
    Educational* e1 = (Educational*)b1;
    Educational* e2 = (Educational*)b2;

    return e1->_education_level().compare(e2->_education_level());
}

/**
 * @brief Compara o nível de educação de dois livros educativos com base no ISBN.
 *
 * @tparam T Tipo dos livros educativos a serem comparados.
 * @param b1 Ponteiro para o primeiro livro educativo.
 * @param b2 Ponteiro para o segundo livro educativo.
 * @return O resultado da comparação dos níveis de educação com base no ISBN.
 */
template<class T>
int cmpEBEducationLevelbyISBN(T* b1, T* b2)
{
    if (!b1 || !b2) return 0; // Evita ponteiros nulos

    Educational* e1 = (Educational*)b1;
    Educational* e2 = (Educational*)b2;

    if (!e1 || !e2) return 0; // Garante que são objetos da classe correta

    // Comparação primária pelo nível educacional
    int cmp = e1->_education_level().compare(e2->_education_level());
    if (cmp != 0) return cmp; // Se forem diferentes, retorna o resultado

    // Se os níveis forem iguais, compara pelo ISBN
    return (e1->_isbn() < e2->_isbn()) ? -1 : (e1->_isbn() > e2->_isbn() ? 1 : 0);
}

/**
 * @brief Método para exibir o menu de gestão de livros educativos.
 *
 * @return O código da opção selecionada no menu.
 */
int Educational::_menu() {
    vector<function<void()>> func_arr = {
        [this]() { addItem(); },
        [this]() { removeItem(); },
        [this]() { updateItem(); },
        [this]() { listItem(); },
        [this]() { searchItem(); }
    };
    return menu(func_arr, { "Add Educational Book", "Remove Educational Book", "Edit Educational Book", "List Educational Book" }, "Educational");
}

/**
 * @brief Adiciona um novo livro educativo à lista de itens.
 */
void Educational::addItem()
{
    cout << "\n[+] Adding an Educational Book";
    string _title = str_cin("Title: ");
    string _author = str_cin("Author: ");
    string _pub_date = str_cin("Enter publication date (DD-MM-YYYY): ");
    int _isbn = int_cin("Enter ISBN: ");
    if (!(i_l->filtered_list(0)->find(new Educational(0, _isbn), cmpBookIsbn)))
    {
        i_l->push_sorted(new Educational(_title, _author, _pub_date, _isbn, str_cin("Enter Educational Level: ")), cmpItemTitle);
        cout << _title << " added successfully!" << endl;
    }
    else
        cout << _isbn << " already used by other book! Please try a different one." << endl;
}

/**
 * @brief Remove um livro educativo da lista de itens.
 */
void Educational::removeItem()
{
    string msg = "", svar1;
    G_List<Item>* tmp_list = i_l->filtered_list(0);
    int opt = opt_menu({ "Author","Title","pub_date","ISBN","Education Level" }, "Por que atributo deseja remover o livro?");
    if (opt == 5)
    {
        svar1 = str_cin("Insert Education Level: ");
        tmp_list->count(new Educational(svar1), cmpEBEducationLevel)->show_data();
        int aux = int_cin("Insert the COD from Educational Book you pretend remove: ");
        NODE<Item>* tmp_item = tmp_list->find(new Educational(aux, 0), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with " + to_string(aux) + " and " + svar1 + " does not exist!";
    }
    else if (opt == 4)
    {
        int _isbn = int_cin("Educational book ISBN: ");
        NODE<Item>* temp_node = tmp_list->find(new Educational(0, _isbn), cmpBookIsbn);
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
        tmp_list->count(new Educational(svar1), cmpItemPubDate)->show_data();
        int aux = int_cin("Insert the COD from Educational Book you pretend remove: ");
        NODE<Item>* tmp_item = tmp_list->find(new Educational(aux, 0), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with " + to_string(aux) + " and " + svar1 + " does not exist!";
    }
    else if (opt == 2)
    {
        cout << "Insert Title:" << endl;
        cin >> svar1;
        tmp_list->count(new Educational(svar1), cmpItemTitle)->show_data();
        int aux = int_cin("Insert the COD from Educational Book you pretend remove: ");
        NODE<Item>* tmp_item = tmp_list->find(new Educational(aux, 0), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with " + to_string(aux) + " and " + svar1 + " does not exist!";
    }
    else if (opt == 1)
    {
        cout << "Insert Author:" << endl;
        cin >> svar1;
        tmp_list->count(new Educational(svar1), cmpItemAuthor)->show_data();
        int aux = int_cin("Insert the COD from Educational Book you pretend remove: ");
        NODE<Item>* tmp_item = tmp_list->find(new Educational(aux, 0), cmpItemCod);
        if (tmp_item)
            i_l->remove(tmp_item);
        else
            msg = "book with " + to_string(aux) + " and " + svar1 + " does not exist!";
    }
    cout << ((msg != "") ? msg : "Educational Book removed successfully!") << endl;
}

/**
 * @brief Atualiza os dados de um livro educativo existente.
 */
void Educational::updateItem()
{
    cout << "[+] Updating Educational Book" << endl;
    i_l->show_filtered_data(0);
    int _cod = int_cin("What´s the COD of the book you pretend to Update? ");
    NODE<Item>* temp_node = i_l->filtered_list(0)->find(new Educational(_cod, 0), cmpBookIsbn);
    if (temp_node) {
        temp_node->_data()->g_editItem<Educational>();
    }
    else
        cout << "the book(" << _cod << ") that you looking for don´t exist!" << endl;
}

/**
 * @brief Lista todos os livros educativos disponíveis.
 */
void Educational::listItem()
{
    cout << "[+] Listing Educational Books" << endl;
    i_l->show_filtered_data(0);
}

/**
 * @brief Pesquisa um livro educativo com base em um atributo específico.
 */
void Educational::searchItem()
{
    cout << "[+] Searching Educational Book" << endl;
    string msg = "", svar1;
    G_List<Item>* tmp_list = i_l->filtered_list(0);
    int opt = opt_menu({ "Author","Title","pub_date","ISBN","Education Level" }, "By which attribute do you want to search?");
    if (opt == 5)
    {
        svar1 = str_cin("Insert Education Level: ");
        tmp_list->count(new Educational(svar1), cmpEBEducationLevel)->show_data();
        int aux = int_cin("Insert the COD from Educational Book you pretend search: ");
        NODE<Item>* tmp_item = tmp_list->find(new Educational(aux, 0), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with " + to_string(aux) + " and " + svar1 + " does not exist!";
    }
    else if (opt == 4)
    {
        int _isbn = int_cin("Educational book ISBN: ");
        NODE<Item>* temp_node = tmp_list->find(new Educational(0, _isbn), cmpBookIsbn);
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
        tmp_list->count(new Educational(svar1), cmpItemPubDate)->show_data();
        int aux = int_cin("Insert the COD from Educational Book you pretend remove: ");
        NODE<Item>* tmp_item = tmp_list->find(new Educational(aux, 0), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with " + to_string(aux) + " and " + svar1 + " does not exist!";
    }
    else if (opt == 2)
    {
        cout << "Insert Title:" << endl;
        cin >> svar1;
        tmp_list->count(new Educational(svar1), cmpItemTitle)->show_data();
        int aux = int_cin("Insert the COD from Educational Book you pretend remove: ");
        NODE<Item>* tmp_item = tmp_list->find(new Educational(aux, 0), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with " + to_string(aux) + " and " + svar1 + " does not exist!";
    }
    else if (opt == 1)
    {
        cout << "Insert Author:" << endl;
        cin >> svar1;
        tmp_list->count(new Educational(svar1), cmpItemAuthor)->show_data();
        int aux = int_cin("Insert the COD from Educational Book you pretend remove: ");
        NODE<Item>* tmp_item = tmp_list->find(new Educational(aux, 0), cmpItemCod);
        if (tmp_item)
            tmp_item->show_data();
        else
            msg = "book with " + to_string(aux) + " and " + svar1 + " does not exist!";
    }
    cout << ((msg != "") ? msg : "Educational Book removed successfully!") << endl;
}