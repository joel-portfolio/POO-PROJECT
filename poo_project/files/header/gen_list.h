/**
 * @file gen_list.h
 * @brief Ficheiro de cabeçalho para a implementação de uma lista genérica.
 * @author Joel Martins (pv28262)
 * @version 1.0
 */

#ifndef GEN_LIST_H
#define GEN_LIST_H

#include <typeinfo>
#include <fstream>
#include <vector>
#include "./usefull.h"

class Item;
class Reader;
class Loan;

using namespace std;

/**
 * @class NODE
 * @brief Classe que representa um nó de uma lista genérica.
 * @tparam T Tipo de dados armazenado no nó.
 */
template <class T>
class NODE {
private:
    T* data;          ///< Ponteiro para os dados armazenados no nó.
    NODE<T>* next;    ///< Ponteiro para o próximo nó.
    NODE<T>* previous;///< Ponteiro para o nó anterior.

public:
    NODE(); ///< Construtor padrão.
    NODE(NODE<T>*, T*, NODE<T>*); ///< Construtor com parâmetros.
    ~NODE(); ///< Destrutor.

    NODE<T>* _next(); ///< Retorna o próximo nó.
    NODE<T>* _previous(); ///< Retorna o nó anterior.
    T* _data(); ///< Retorna os dados armazenados no nó.

    void _next(NODE<T>* var); ///< Define o próximo nó.
    void _previous(NODE<T>* var); ///< Define o nó anterior.
    void _data(T* var); ///< Define os dados armazenados no nó.

    void show_data(); ///< Exibe os dados armazenados no nó.
    string file_data(); ///< Retorna os dados formatados para armazenamento em ficheiro.
};

/**
 * @class G_List
 * @brief Classe que representa uma lista genérica.
 * @tparam T Tipo de dados armazenado na lista.
 */
template <class T>
class G_List {
private:
    NODE<T>* start; ///< Ponteiro para o início da lista.
    NODE<T>* end;   ///< Ponteiro para o fim da lista.
    int size;       ///< Tamanho da lista.

public:
    G_List(); ///< Construtor padrão.
    ~G_List(); ///< Destrutor.

    void _push_front(T*); ///< Insere um elemento no início da lista.
    void _push_back(T*); ///< Insere um elemento no fim da lista.
    void push_sorted(T*, int (*_function)(T*, T*)); ///< Insere um elemento de forma ordenada.
    void pop_front(); ///< Remove o primeiro elemento da lista.
    void pop_back(); ///< Remove o último elemento da lista.
    int _size(); ///< Retorna o tamanho da lista.
    bool empty(); ///< Verifica se a lista está vazia.
    NODE<T>* _start(); ///< Retorna o início da lista.
    NODE<T>* _end(); ///< Retorna o fim da lista.
    void remove(T*, int (*_function)(T*, T*)); ///< Remove um elemento da lista.
    void remove(NODE<T>*); ///< Remove um nó específico da lista.
    NODE<T>* find(T*, int (*_function)(T*, T*)); ///< Encontra um nó na lista.
    NODE<T>* get(int); ///< Retorna o nó na posição especificada.
    G_List<T>* count(T*, int (*_function)(T*, T*)); ///< Conta elementos que satisfazem uma condição.
    void fetchData(string fname = ""); ///< Carrega dados de um ficheiro.
    void storeData(string fname = ""); ///< Armazena dados em um ficheiro.
    void exportData(); ///< Exporta dados para um ficheiro.
    void importData(); ///< Importa dados de um ficheiro.
    void show_data(); ///< Exibe os dados da lista.
    void show_filtered_data(int opt = 99); ///< Exibe dados filtrados.
    G_List<T>* filtered_list(int opt = 99); ///< Retorna uma lista filtrada.
    vector<T> to_vector(); ///< Converte a lista para um vetor.
    G_List<T>* searchClassFunc(int); ///< Procura elementos com base em uma função.
};

// Declarações explícitas para tipos específicos
G_List<Item>* G_List<Item>::filtered_list(int opt);
G_List<Reader>* G_List<Reader>::filtered_list(int opt);
void G_List<Reader>::show_filtered_data(int opt);
void G_List<Loan>::show_filtered_data(int opt);
void G_List<Item>::show_filtered_data(int opt);

/**
 * @brief Verifica se dois objetos são do mesmo tipo.
 * @tparam T Tipo dos objetos.
 * @param v1 Primeiro objeto.
 * @param v2 Segundo objeto.
 * @return 1 se os objetos forem do mesmo tipo, 0 caso contrário.
 */
template <class T>
int checkType(T* v1, T* v2) {
    return typeid(v1) == typeid(v2);
}

/**
 * @brief Verifica se dois itens de empréstimo são do mesmo tipo.
 * @tparam T Tipo dos itens.
 * @param v1 Primeiro item.
 * @param v2 Segundo item.
 * @return 1 se os itens forem do mesmo tipo, 0 caso contrário.
 */
template <class T>
int checkItemLoanType(T*, T*);

/**
 * @brief Converte uma linha de texto em um objeto do tipo T.
 * @tparam T Tipo do objeto.
 * @param vars Vetor de strings contendo os dados.
 * @return Ponteiro para o objeto criado.
 */
template <class T>
T* getLineContent(vector<string>);

#endif // GEN_LIST_H