/**
 * @file gen_list.cpp
 * @brief Implementação das funções e classes definidas em `gen_list.h`.
 * @author Joel Martins (pv28262)
 * @version 1.0
 */

#include "./common.h"
#include "./senior.h"
#include "./student.h"
#include "./teacher.h"
#include "./educational.h"
#include "./scientific.h"
#include "./scifi.h"
#include "./newspaper.h"
#include "./magazine.h"
#include "./reservation.h"
#include <string>
#include "./loan.h"

extern Library* library;

#pragma region NODE

#pragma region Ctor/Dtor

/**
 * @brief Construtor padrão da classe NODE.
 * @tparam T Tipo de dados armazenado no nó.
 */
template<class T>
NODE<T>::NODE() {
    previous = NULL;
    data = NULL;
    next = NULL;
}

/**
 * @brief Construtor da classe NODE com parâmetros.
 * @tparam T Tipo de dados armazenado no nó.
 * @param _previous Ponteiro para o nó anterior.
 * @param X Ponteiro para os dados.
 * @param _next Ponteiro para o próximo nó.
 */
template<class T>
NODE<T>::NODE(NODE<T>* _previous, T* X, NODE<T>* _next) {
    previous = _previous;
    data = X;
    next = _next;
}

/**
 * @brief Destrutor da classe NODE.
 * @tparam T Tipo de dados armazenado no nó.
 */
template<class T>
NODE<T>::~NODE() {
    delete data;
}

#pragma endregion

#pragma region getters/setters

/**
 * @brief Retorna o próximo nó.
 * @tparam T Tipo de dados armazenado no nó.
 * @return Ponteiro para o próximo nó.
 */
template<class T>
NODE<T>* NODE<T>::_next() {
    return next;
}

/**
 * @brief Retorna o nó anterior.
 * @tparam T Tipo de dados armazenado no nó.
 * @return Ponteiro para o nó anterior.
 */
template<class T>
NODE<T>* NODE<T>::_previous() {
    return previous;
}

/**
 * @brief Retorna os dados armazenados no nó.
 * @tparam T Tipo de dados armazenado no nó.
 * @return Ponteiro para os dados.
 */
template<class T>
T* NODE<T>::_data() {
    return data;
}

/**
 * @brief Define o próximo nó.
 * @tparam T Tipo de dados armazenado no nó.
 * @param var Ponteiro para o próximo nó.
 */
template<class T>
void NODE<T>::_next(NODE<T>* var) {
    next = var;
}

/**
 * @brief Define o nó anterior.
 * @tparam T Tipo de dados armazenado no nó.
 * @param var Ponteiro para o nó anterior.
 */
template<class T>
void NODE<T>::_previous(NODE<T>* var) {
    previous = var;
}

/**
 * @brief Define os dados armazenados no nó.
 * @tparam T Tipo de dados armazenado no nó.
 * @param var Ponteiro para os dados.
 */
template<class T>
void NODE<T>::_data(T* var) {
    data = var;
}

#pragma endregion

/**
 * @brief Exibe os dados armazenados no nó.
 * @tparam T Tipo de dados armazenado no nó.
 */
template<class T>
void NODE<T>::show_data() {
    data->show_data();
}

/**
 * @brief Retorna os dados formatados para armazenamento em ficheiro.
 * @tparam T Tipo de dados armazenado no nó.
 * @return String com os dados formatados.
 */
template<class T>
string NODE<T>::file_data() {
    return data->file_data();
}

#pragma endregion

#pragma region G_LIST

#pragma region Ctor/Dtor

/**
 * @brief Construtor padrão da classe G_List.
 * @tparam T Tipo de dados armazenado na lista.
 */
template<class T>
G_List<T>::G_List() {
    start = NULL;
    end = NULL;
    size = 0;
    fetchData();
}

/**
 * @brief Destrutor da classe G_List.
 * @tparam T Tipo de dados armazenado na lista.
 */
template<class T>
G_List<T>::~G_List() {
    storeData();
    while (start) pop_front();
}

#pragma endregion

#pragma region push operations

/**
 * @brief Insere um elemento no início da lista.
 * @tparam T Tipo de dados armazenado na lista.
 * @param var Ponteiro para o elemento a ser inserido.
 */
template<class T>
void G_List<T>::_push_front(T* var) {
    start = new NODE<T>(NULL, var, start);
    if (start->_next()) start->_next()->_previous(start);
    if (!end) end = start;
    size++;
}

/**
 * @brief Insere um elemento no fim da lista.
 * @tparam T Tipo de dados armazenado na lista.
 * @param var Ponteiro para o elemento a ser inserido.
 */
template<class T>
void G_List<T>::_push_back(T* var) {
    end = new NODE<T>(end, var, NULL);
    if (end->_previous()) end->_previous()->_next(end);
    if (!start) start = end;
    size++;
}

/**
 * @brief Insere um elemento de forma ordenada.
 * @tparam T Tipo de dados armazenado na lista.
 * @param var Ponteiro para o elemento a ser inserido.
 * @param _function Função de comparação para ordenação.
 */
template<class T>
void G_List<T>::push_sorted(T* var, int (*_function)(T*, T*)) {
    NODE<T>* new_node = new NODE<T>(NULL, var, NULL);

    if (empty() || _function(start->_data(), var)) {
        _push_front(var);
        return;
    }

    if (!_function(var, end->_data())) {
        _push_back(var);
        return;
    }

    NODE<T>* current = start;
    while (_function(current->_data(), var))
        current = current->_next();

    new_node = new NODE<T>(current->_previous(), var, current);
    if (current->_previous()) current->_previous()->_next(new_node);
    current->_previous(new_node);

    size++;
}

#pragma endregion

#pragma region pop operations

/**
 * @brief Remove o primeiro elemento da lista.
 * @tparam T Tipo de dados armazenado na lista.
 */
template<class T>
void G_List<T>::pop_front() {
    if (empty()) return;
    NODE<T>* aux = start->_next();
    delete start;
    start = aux;
    if (start)
        start->_previous(NULL);
    else
        end = NULL;
    size--;
}

/**
 * @brief Remove o último elemento da lista.
 * @tparam T Tipo de dados armazenado na lista.
 */
template<class T>
void G_List<T>::pop_back() {
    if (empty()) return;
    NODE<T>* aux = end->_previous();
    delete end;
    end = aux;
    end->_next(NULL);
    if (end)
        end->_next(NULL);
    else
        start = NULL;
    size--;
}

#pragma endregion

#pragma region utility functions

/**
 * @brief Retorna o tamanho da lista.
 * @tparam T Tipo de dados armazenado na lista.
 * @return Tamanho da lista.
 */
template<class T>
int G_List<T>::_size() {
    return size;
}

/**
 * @brief Verifica se a lista está vazia.
 * @tparam T Tipo de dados armazenado na lista.
 * @return `true` se a lista estiver vazia, `false` caso contrário.
 */
template<class T>
bool G_List<T>::empty() {
    return !size;
}

/**
 * @brief Retorna o início da lista.
 * @tparam T Tipo de dados armazenado na lista.
 * @return Ponteiro para o início da lista.
 */
template<class T>
NODE<T>* G_List<T>::_start() {
    return start;
}

/**
 * @brief Retorna o fim da lista.
 * @tparam T Tipo de dados armazenado na lista.
 * @return Ponteiro para o fim da lista.
 */
template<class T>
NODE<T>* G_List<T>::_end() {
    return end;
}

/**
 * @brief Retorna o nó na posição especificada.
 * @tparam T Tipo de dados armazenado na lista.
 * @param index Índice do nó.
 * @return Ponteiro para o nó na posição especificada.
 */
template<class T>
NODE<T>* G_List<T>::get(int index) {
    if (index < 0 || index >= size)
        return nullptr;

    NODE<T>* current = start;
    int counter = 0;

    while (current != nullptr && counter < index) {
        current = current->_next();
        counter++;
    }

    return current;
}

#pragma endregion

#pragma region find/remove/count

/**
 * @brief Remove um elemento da lista.
 * @tparam T Tipo de dados armazenado na lista.
 * @param var Ponteiro para o elemento a ser removido.
 * @param _function Função de comparação para encontrar o elemento.
 */
template <class T>
void G_List<T>::remove(T* var, int (*_function)(T*, T*)) {
    remove(find(var, _function));
}

/**
 * @brief Remove um nó específico da lista.
 * @tparam T Tipo de dados armazenado na lista.
 * @param node Ponteiro para o nó a ser removido.
 */
template <class T>
void G_List<T>::remove(NODE<T>* node) {
    if (!node) return;

    if (node == start) {
        start = node->_next();
        if (start) start->_previous(NULL);
    }
    if (node == end) {
        end = node->_previous();
        if (end) end->_next(NULL);
    }
    if (node->_previous())
        node->_previous()->_next(node->_next());

    if (node->_next())
        node->_next()->_previous(node->_previous());

    delete node;

    size--;
}

/**
 * @brief Encontra um nó na lista.
 * @tparam T Tipo de dados armazenado na lista.
 * @param var Ponteiro para o elemento a ser encontrado.
 * @param _function Função de comparação para encontrar o nó.
 * @return Ponteiro para o nó encontrado.
 */
template <class T>
NODE<T>* G_List<T>::find(T* var, int (*_function)(T*, T*)) {
    for (NODE<T>* current = start; current != end; current = current->_next())
        if (!_function(current->_data(), var))
        {
            delete var;
            return current;
        }

    delete var;
    return NULL;
}

/**
 * @brief Conta elementos que satisfazem uma condição.
 * @tparam T Tipo de dados armazenado na lista.
 * @param var Ponteiro para o elemento de comparação.
 * @param _function Função de comparação.
 * @return Ponteiro para uma nova lista com os elementos que satisfazem a condição.
 */
template<class T>
G_List<T>* G_List<T>::count(T* var, int (*_function)(T*, T*)) {
    G_List* aux_l = new G_List<T>();
    for (NODE<T>* current = start; current != end; current = current->_next())
        if (_function(current->_data(), var))
            aux_l->_push_front(current->_data());
    delete var;
    return aux_l;
}

#pragma endregion

#pragma region Data Management

/**
 * @brief Carrega dados de um ficheiro para a lista genérica.
 * @tparam T Tipo de dados armazenado na lista.
 * @param fname Nome do ficheiro. Se vazio, usa o nome do tipo T como nome do ficheiro.
 * @details Esta função lê dados de um ficheiro e insere-os na lista de forma ordenada.
 *          O ficheiro é aberto no modo de leitura e escrita. Se o ficheiro não existir, é criado.
 *          A função utiliza a função `getLineContent` para converter cada linha do ficheiro em um objeto do tipo T.
 *          O último código (último ID) é atualizado após a leitura dos dados.
 */
template<class T>
void G_List<T>::fetchData(string fname) {
    string line;
    fstream file = openRWFile(fname == "" ? string(typeid(T).name()) + ".txt" : fname, ios::in | ios::out);
    if (file) {
        while (_getline(file, line)) {
            // Verifica o tipo de T e insere os dados na lista de forma ordenada
            if (is_same<T, Item>::value)
                push_sorted(getLineContent<T>(_scanline(line)), cmpItemCod);
            else if (is_same<T, Loan>::value)
                push_sorted(getLineContent<T>(_scanline(line)), cmpLByC);
            else if (is_same<T, Reader>::value)
                push_sorted(getLineContent<T>(_scanline(line)), cmpReaderCod);
            else if (is_same<T, Settings>::value)
                push_sorted(getLineContent<T>(_scanline(line)), cmpSettingsCod);
            else if (is_same<T, Reservation>::value)
                push_sorted(getLineContent<T>(_scanline(line)), cmpSettingsCod);
            else
                file.close(); // Fecha o ficheiro se o tipo não for reconhecido
        }
        T::_last_cod(end->_data()->_cod()); // Atualiza o último código (ID)
        file.close();
    }
}

/**
 * @brief Carrega dados de um ficheiro para a lista de itens.
 * @param fname Nome do ficheiro. Se vazio, usa "Item.txt" como nome do ficheiro.
 * @details Esta função lê dados de um ficheiro e insere-os na lista de itens de forma ordenada.
 *          O ficheiro é aberto no modo de leitura e escrita. Se o ficheiro não existir, é criado.
 *          A função utiliza a função `getLineContent` para converter cada linha do ficheiro em um objeto do tipo Item.
 *          O último código (último ID) é atualizado após a leitura dos dados.
 */
void G_List<Item>::fetchData(string fname) {
    string line;
    fstream file = openRWFile(fname == "" ? "Item.txt" : fname, ios::in | ios::out);
    if (file) {
        while (_getline(file, line))
            push_sorted(getLineContent<Item>(_scanline(line)), cmpLByC); // Insere os dados ordenados
        file.close();
        Item::_last_cod(end->_data()->_cod()); // Atualiza o último código (ID)
        file.close();
    }
}

/**
 * @brief Carrega dados de um ficheiro para a lista de empréstimos.
 * @param fname Nome do ficheiro. Se vazio, usa "Loan.txt" como nome do ficheiro.
 * @details Esta função lê dados de um ficheiro e insere-os na lista de empréstimos de forma ordenada.
 *          O ficheiro é aberto no modo de leitura e escrita. Se o ficheiro não existir, é criado.
 *          A função utiliza a função `getLineContent` para converter cada linha do ficheiro em um objeto do tipo Loan.
 *          O último código (último ID) é atualizado após a leitura dos dados.
 */
void G_List<Loan>::fetchData(string fname) {
    string line;
    fstream file = openRWFile(fname == "" ? "Loan.txt" : fname, ios::in | ios::out);
    if (file) {
        while (_getline(file, line))
            push_sorted(getLineContent<Loan>(_scanline(line)), cmpLByC); // Insere os dados ordenados
        file.close();
        Loan::_last_cod(end->_data()->_cod()); // Atualiza o último código (ID)
        file.close();
    }
}

/**
 * @brief Carrega dados de um ficheiro para a lista de leitores.
 * @param fname Nome do ficheiro. Se vazio, usa "Reader.txt" como nome do ficheiro.
 * @details Esta função lê dados de um ficheiro e insere-os na lista de leitores de forma ordenada.
 *          O ficheiro é aberto no modo de leitura e escrita. Se o ficheiro não existir, é criado.
 *          A função utiliza a função `getLineContent` para converter cada linha do ficheiro em um objeto do tipo Reader.
 *          O último código (último ID) é atualizado após a leitura dos dados.
 */
void G_List<Reader>::fetchData(string fname) {
    string line;
    fstream file = openRWFile(fname == "" ? "Reader.txt" : fname, ios::in | ios::out);
    if (file) {
        while (_getline(file, line))
            push_sorted(getLineContent<Reader>(_scanline(line)), cmpLByC); // Insere os dados ordenados
        file.close();
        Reader::_last_cod(end->_data()->_cod()); // Atualiza o último código (ID)
        file.close();
    }
}

/**
 * @brief Carrega dados de um ficheiro para a lista de configurações.
 * @param fname Nome do ficheiro. Se vazio, usa "Settings.txt" como nome do ficheiro.
 * @details Esta função lê dados de um ficheiro e insere-os na lista de configurações de forma ordenada.
 *          O ficheiro é aberto no modo de leitura e escrita. Se o ficheiro não existir, é criado.
 *          A função utiliza a função `getLineContent` para converter cada linha do ficheiro em um objeto do tipo Settings.
 *          O último código (último ID) é atualizado após a leitura dos dados.
 */
void G_List<Settings>::fetchData(string fname) {
    string line;
    fstream file = openRWFile(fname == "" ? "Settings.txt" : fname, ios::in | ios::out);
    if (file) {
        while (_getline(file, line))
            push_sorted(getLineContent<Settings>(_scanline(line)), cmpLByC); // Insere os dados ordenados
        file.close();
        Settings::_last_cod(end->_data()->_cod()); // Atualiza o último código (ID)
        file.close();
    }
}

/**
 * @brief Carrega dados de um ficheiro para a lista de reservas.
 * @param fname Nome do ficheiro. Se vazio, usa "Reservation.txt" como nome do ficheiro.
 * @details Esta função lê dados de um ficheiro e insere-os na lista de reservas de forma ordenada.
 *          O ficheiro é aberto no modo de leitura e escrita. Se o ficheiro não existir, é criado.
 *          A função utiliza a função `getLineContent` para converter cada linha do ficheiro em um objeto do tipo Reservation.
 *          O último código (último ID) é atualizado após a leitura dos dados.
 */
void G_List<Reservation>::fetchData(string fname) {
    string line;
    fstream file = openRWFile(fname == "" ? "Reservation.txt" : fname, ios::in | ios::out);
    if (file) {
        while (_getline(file, line))
            push_sorted(getLineContent<Reservation>(_scanline(line)), cmpLByC); // Insere os dados ordenados
        file.close();
        Reservation::_last_cod(end->_data()->_cod()); // Atualiza o último código (ID)
        file.close();
    }
}

/**
 * @brief Armazena dados em um ficheiro.
 * @tparam T Tipo de dados armazenado na lista.
 * @param fname Nome do ficheiro.
 */
template<class T>
void G_List<T>::storeData(string fname) {
    NODE<T>* aux_node = _start();
    fstream file = openRWFile(fname == "" ? string(typeid(T).name()) + ".txt" : fname, ios::in | ios::out);
    int count = 1;
    if (file) {
        while (aux_node != end) {
            file << aux_node->file_data() << endl;
            aux_node = aux_node->_next();
        }
        file.close();
    }
}

/**
 * @brief Exporta dados para um ficheiro.
 * @tparam T Tipo de dados armazenado na lista.
 */
template<class T>
void G_List<T>::exportData() {
    string aux;
    cout << "File name/type(ex.: file.txt) to export:" << endl;
    _getline(cin, aux);
    storeData(aux);
    cout << "List saved to " + aux + " sucessfully!";
}

/**
 * @brief Importa dados de um ficheiro.
 * @tparam T Tipo de dados armazenado na lista.
 */
template<class T>
void G_List<T>::importData() {
    string aux;
    cout << "File name/type(ex.: file.txt) to import:" << endl;
    _getline(cin, aux);
    fetchData(aux);
    cout << "List saved to " + aux + " sucessfully!";
}

#pragma endregion

#pragma region conversion/display

/**
 * @brief Converte a lista para um vetor.
 * @tparam T Tipo de dados armazenado na lista.
 * @return Vetor contendo os elementos da lista.
 */
template<class T>
vector<T> G_List<T>::to_vector() {
    vector<T> result;
    NODE<T>* current = start;

    while (current != end) {
        result.push_back(*(current->_data()));
        current = current->_next();
    }
    return result;
}

/**
 * @brief Exibe os dados da lista.
 * @tparam T Tipo de dados armazenado na lista.
 */
template<class T>
void G_List<T>::show_data() {
    for (NODE<T>* aux = start; aux != end; aux = aux->_next())
        aux->show_data();  // Exibe os dados do nó atual.
}

#pragma region filtered_list

/**
 * @brief Retorna uma lista filtrada de leitores.
 * @param opt Opção de filtro.
 * @return Ponteiro para a lista filtrada.
 */
G_List<Reader>* G_List<Reader>::filtered_list(int opt) {
    Reader* tmp_reader = NULL;
    if (opt == 99)
        opt = opt_menu({ "Common","Senior","Student","Teacher" }, "Categoria para listar:");
    if (opt == 0)
        tmp_reader = new Common();
    else if (opt == 1)
        tmp_reader = new Senior();
    else if (opt == 2)
        tmp_reader = new Student();
    else if (opt == 3)
        tmp_reader = new Teacher();
    else return NULL;
    return count(tmp_reader, checkType);
}

/**
 * @brief Retorna uma lista filtrada de itens.
 * @param opt Opção de filtro.
 * @return Ponteiro para a lista filtrada.
 */
G_List<Item>* G_List<Item>::filtered_list(int opt) {
    Item* temp_item = NULL;
    if (opt == 99)
        opt = opt_menu({ "Educational","Scientific","Scifi","Newspaper","Magazine" }, "Categoria para listar:");
    if (opt == 0)
        temp_item = new Educational();
    else if (opt == 1)
        temp_item = new Scientific();
    else if (opt == 2)
        temp_item = new SciFi();
    else if (opt == 3)
        temp_item = new Newspaper();
    else if (opt == 4)
        temp_item = new Magazine();
    else return NULL;
    return count(temp_item, checkType);
}

#pragma endregion

#pragma region show filtered data

/**
 * @brief Exibe dados filtrados de leitores.
 * @param opt Opção de filtro.
 */
void G_List<Reader>::show_filtered_data(int opt) {
    Reader* temp_reader = NULL;
    if (opt == 99)
        opt = opt_menu({ "Common","Senior","Student","Teacher" }, "Categoria para listar:");
    if (opt == 0)
        temp_reader = new Common();
    else if (opt == 1)
        temp_reader = new Senior();
    else if (opt == 2)
        temp_reader = new Student();
    else if (opt == 3)
        temp_reader = new Teacher();
    G_List<Reader>* temp_list = count(temp_reader, checkType);
    if (temp_list->_size())
        temp_list->show_data();
}

/**
 * @brief Exibe dados filtrados de empréstimos.
 * @param opt Opção de filtro.
 */
void G_List<Loan>::show_filtered_data(int opt) {
    Loan* temp_loan = NULL;
    vector<string> aux_str_arr = { "Educational","Scientific","Scifi","Newspaper","Magazine" };
    if (opt == 99)
        opt = opt_menu(aux_str_arr, "Categoria para listar:");
    cout << "======" << aux_str_arr[opt] << "'s" << ((opt >= 0 && opt <= 3) ? " Book's" : "") << "======" << endl;
    if (opt == 0)
        temp_loan = new Loan(new Educational(0, "", "", "", 0, ""), NULL);
    else if (opt == 1)
        temp_loan = new Loan(new Scientific(0, "", "", "", 0, ""), NULL);
    else if (opt == 2)
        temp_loan = new Loan(new SciFi(0, "", "", "", 0), NULL);
    else if (opt == 3)
        temp_loan = new Loan(new Newspaper(0, "", "", "", 0), NULL);
    else if (opt == 4)
        temp_loan = new Loan(new Magazine(0, "", "", "", ""), NULL);

    G_List<Loan>* temp_list = count(temp_loan, checkItemLoanType);
    if (temp_list->_size()) {
        STR_INT main_v[4] = {
           { "common",0 },
           { "senior",0},
           { "student",0 },
           { "teacher", 0}
        };
        for (NODE<Loan>* current = temp_list->_start(); current != temp_list->_end(); current = current->_next()) {
            Reader* temp_r = current->_data()->_reader();
            if (dynamic_cast<Common*>(temp_r))
                main_v[0].num++;
            else if (dynamic_cast<Senior*>(temp_r))
                main_v[1].num++;
            else if (dynamic_cast<Student*>(temp_r))
                main_v[2].num++;
            else if (dynamic_cast<Teacher*>(temp_r))
                main_v[3].num++;
        }
        int aux_i = 0;
        for (int i = 0; i < 4; ++i)
            if (main_v[i].num > main_v[aux_i].num)
                aux_i = i;
        cout << "Reader type with the most loans: " << main_v[aux_i].str << endl;
        temp_list->show_data();
    }
    else
        cout << "No item with that type requested!" << endl;
}

/**
 * @brief Exibe dados filtrados de itens.
 * @param opt Opção de filtro.
 */
void G_List<Item>::show_filtered_data(int opt) {
    G_List<Item>* temp_list = NULL;
    if (opt == 99)
        opt = opt_menu({ "Educational","Scientific","Scifi","Newspaper","Magazine","Books" }, "Categoria para listar:");
    if (opt == 0) {
        temp_list = count(new Educational(0, "", "", "", 0, ""), checkType);
    }
    else if (opt == 1) {
        temp_list = count(new Scientific(0, "", "", "", 0, ""), checkType);
    }
    else if (opt == 2) {
        temp_list = count(new SciFi(0, "", "", "", 0), checkType);
    }
    else if (opt == 3) {
        temp_list = count(new Newspaper(0, "", "", "", 0), checkType);
    }
    else if (opt == 4) {
        temp_list = count(new Magazine(0, "", "", "", ""), checkType);
    }
    else if (opt == 5) {
        temp_list = count(new Book(), checkType);
    }

    if (temp_list->_size()) {
        temp_list->show_data();
    }
}

#pragma endregion

#pragma endregion

/**
 * @brief Verifica se dois itens de empréstimo são do mesmo tipo.
 * @tparam T Tipo dos itens.
 * @param v1 Primeiro item.
 * @param v2 Segundo item.
 * @return 1 se os itens forem do mesmo tipo, 0 caso contrário.
 */
template<class T>
int checkItemLoanType(T* v1, T* v2) {
    Loan* l1 = (Loan*)v1;
    Loan* l2 = (Loan*)v2;
    return typeid(l1->_item()) == typeid(l1->_item());
}

/**
 * @brief Converte uma linha de texto em um objeto do tipo T.
 * @tparam T Tipo do objeto.
 * @param vars Vetor de strings contendo os dados.
 * @return Ponteiro para o objeto criado.
 */
template<class T>
T* getLineContent(vector<string> vars) {
    if (vars.empty()) return NULL;
    const string& main_key = vars[0];
    if (main_key == "i_b_e")
        return (T*)new Educational(stoi(vars[1]), vars[2], vars[3], vars[4], stoi(vars[5]), vars[6]);
    if (main_key == "i_b_s")
        return (T*)new Scientific(stoi(vars[1]), vars[2], vars[3], vars[4], stoi(vars[5]), vars[6]);
    if (main_key == "i_b_sf")
        return (T*)new SciFi(stoi(vars[1]), vars[2], vars[3], vars[4], stoi(vars[5]));
    if (main_key == "i_m")
        return (T*)new Magazine(stoi(vars[1]), vars[2], vars[3], vars[4], vars[5]);
    if (main_key == "i_n")
        return (T*)new Newspaper(stoi(vars[1]), vars[2], vars[3], vars[4], vars[5]);
    if (main_key == "r")
        return (T*)new Reservation(
            stoi(vars[1]),
            library->_i_l()->find(new Item(vars[2]), cmpBookIsbn)->_data(),
            library->_r_l()->find(new Reader(vars[3]), cmpReaderCod)->_data()
        );
    if (main_key == "l")
        return (T*)new Loan(
            stoi(vars[1]),
            library->_i_l()->find(new Item(vars[2]), cmpBookIsbn)->_data(),
            library->_r_l()->find(new Reader(stoi(vars[3])), cmpReaderCod)->_data(),
            new Date(vars[4]),
            new Date(vars[5]),
            stob(vars[6])
        );
    if (main_key == "r_s")
        return (T*)new Student(
            stoi(vars[1]),
            vars[2],
            vars[3]
        );
    if (main_key == "r_t")
        return (T*)new Teacher(
            stoi(vars[1]),
            vars[2]
        );
    if (main_key == "r_se")
        return (T*)new Senior(
            stoi(vars[1]),
            vars[2]
        );
    if (main_key == "r_c")
        return (T*)new Common(
            stoi(vars[1]),
            vars[2]
        );
    if (main_key == "s")
        return (T*)new Settings(
            stoi(vars[1]),
            stof(vars[2]),
            stoi(vars[3]),
            stof(vars[4]),
            stob(vars[5])
        );
    return NULL;
}

#pragma endregion