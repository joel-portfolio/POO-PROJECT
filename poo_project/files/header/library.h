/**
 * @file library.h
 * @brief Ficheiro de cabeçalho para a classe Library.
 * @author Joel Martins (pv28262)
 * @version 1.0
 */

#ifndef LIBRARY_H
#define LIBRARY_H

#include <type_traits>
#include "./gen_list.h"

using namespace std;

// Declarações antecipadas das classes
class Settings;
class Loan;
class Item;
class Reader;
class Reservation;

/**
 * @class Library
 * @brief Classe que representa uma biblioteca.
 * @details Esta classe gerencia listas de configurações, empréstimos, itens, leitores e reservas.
 */
class Library {
protected:
    G_List<Settings>* s_l;          ///< Lista de configurações.
    G_List<Loan>* l_l;              ///< Lista de empréstimos.
    G_List<Item>* i_l;              ///< Lista de itens.
    G_List<Reader>* r_l;            ///< Lista de leitores.
    G_List<Reservation>* reservation_l; ///< Lista de reservas.

public:
    /**
     * @brief Construtor padrão da classe Library.
     */
    Library();

    /**
     * @brief Destrutor virtual da classe Library.
     */
    virtual ~Library();

    /**
     * @brief Retorna a lista de configurações.
     * @return Ponteiro para a lista de configurações.
     */
    G_List<Settings>* _s_l() { return s_l; }

    /**
     * @brief Retorna a lista de empréstimos.
     * @return Ponteiro para a lista de empréstimos.
     */
    G_List<Loan>* _l_l() { return l_l; }

    /**
     * @brief Retorna a lista de itens.
     * @return Ponteiro para a lista de itens.
     */
    G_List<Item>* _i_l() { return i_l; }

    /**
     * @brief Retorna a lista de leitores.
     * @return Ponteiro para a lista de leitores.
     */
    G_List<Reader>* _r_l() { return r_l; }

    /**
     * @brief Retorna as configurações específicas para um tipo de leitor.
     * @tparam T Tipo de leitor (Student, Teacher, Senior, Common).
     * @return Ponteiro para as configurações do leitor.
     */
    template<class T>
    Settings* _settings();

    /**
     * @brief Retorna as configurações para um leitor específico.
     * @param reader Ponteiro para o leitor.
     * @return Ponteiro para as configurações do leitor.
     */
    Settings* getReaderSettings(Reader* reader);

    /**
     * @brief Realiza o login de um leitor na biblioteca.
     */
    void login();

    /**
     * @brief Lê uma string da entrada do utilizador.
     * @param question Pergunta a ser exibida ao utilizador.
     * @return String inserida pelo utilizador.
     */
    string str_cin(string question);

    /**
     * @brief Lê um inteiro da entrada do utilizador.
     * @param question Pergunta a ser exibida ao utilizador.
     * @return Inteiro inserido pelo utilizador.
     */
    int int_cin(string question);

    /**
     * @brief Exibe o menu principal da biblioteca.
     * @return Opção selecionada pelo utilizador.
     */
    virtual int _menu();
};

#endif // LIBRARY_H