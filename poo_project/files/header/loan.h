/**
 * @file loan.h
 * @brief Ficheiro de cabeçalho para a classe Loan, que representa um empréstimo na biblioteca.
 * @author Joel Martins (pv28262)
 * @version 1.0
 */

#ifndef LOAN_H
#define LOAN_H

class Item;
class Reader;
class Date;

#include <stdio.h>
#include <stdlib.h>
#include <ctime>
#include "./current_reader.h"

#define GEN_FINE_VAL_P_DAY 0.5f ///< Valor da multa por dia de atraso (em euros).

using namespace std;

/**
 * @brief Classe que representa um empréstimo na biblioteca.
 * @details Esta classe armazena informações sobre o empréstimo de um item a um leitor, incluindo datas de início e fim, e o estado de entrega.
 */
class Loan : public Library {
private:
    int cod; ///< Código único do empréstimo.
    Item* item; ///< Item emprestado.
    Reader* reader; ///< Leitor que realizou o empréstimo.
    Date* s_date; ///< Data de início do empréstimo.
    Date* f_date; ///< Data de fim do empréstimo.
    bool delivered; ///< Estado de entrega do item (true se entregue, false caso contrário).
    static int last_cod; ///< Último código utilizado para gerar novos códigos de empréstimo.

public:
    /**
     * @brief Construtor da classe Loan com item.
     * @param _i Item a ser emprestado.
     */
    Loan(Item* _i);

    /**
     * @brief Construtor da classe Loan com item e leitor.
     * @param _item Item a ser emprestado.
     * @param _p Leitor que realizou o empréstimo.
     */
    Loan(Item* _item = NULL, Reader* _p = NULL);

    /**
     * @brief Construtor da classe Loan com leitor.
     * @param _p Leitor que realizou o empréstimo.
     */
    Loan(Reader* _p);

    /**
     * @brief Construtor da classe Loan com código, item, leitor, datas de início e fim.
     * @param l_cod Código do empréstimo.
     * @param _item Item a ser emprestado.
     * @param _reader Leitor que realizou o empréstimo.
     * @param _s_date Data de início do empréstimo.
     * @param _f_date Data de fim do empréstimo.
     */
    Loan(int l_cod, Item* _item, Reader* _reader, Date* _s_date, Date* _f_date);

    /**
     * @brief Construtor da classe Loan com código, item, leitor, datas de início e fim, e estado de entrega.
     * @param l_cod Código do empréstimo.
     * @param _item Item a ser emprestado.
     * @param _reader Leitor que realizou o empréstimo.
     * @param _s_date Data de início do empréstimo.
     * @param _f_date Data de fim do empréstimo.
     * @param _delivered Estado de entrega do item.
     */
    Loan(int l_cod, Item* _item, Reader* _reader, Date* _s_date, Date* _f_date, bool _delivered);

    /**
     * @brief Construtor da classe Loan com estado de entrega.
     * @param _delivered Estado de entrega do item.
     */
    Loan(bool _delivered);

    /**
     * @brief Destrutor da classe Loan.
     */
    ~Loan() {
        delete s_date;
        delete f_date;
    }

    // Métodos Getters
    int _cod() const { return cod; } ///< Retorna o código do empréstimo.
    float fine(); ///< Calcula a multa do empréstimo.
    int genCod() { return last_cod + 1; } ///< Gera um novo código de empréstimo.
    Item* _item() { return item; } ///< Retorna o item emprestado.
    Reader* _reader() { return reader; } ///< Retorna o leitor que realizou o empréstimo.
    Date* _s_date() { return s_date; } ///< Retorna a data de início do empréstimo.
    Date* _f_date() { return f_date; } ///< Retorna a data de fim do empréstimo.
    bool _delivered() const { return delivered; } ///< Retorna o estado de entrega do item.
    static int _last_cod() { return last_cod; } ///< Retorna o último código utilizado.

    // Métodos Setters
    void _f_date(Date* var) { f_date = var; } ///< Define a data de fim do empréstimo.
    void _delivered(bool val) { delivered = val; } ///< Define o estado de entrega do item.
    static void _last_cod(int val) { last_cod = val; } ///< Define o último código utilizado.

    /**
     * @brief Retorna os dados do empréstimo num formato adequado para ficheiro.
     * @return String com os dados formatados.
     */
    string file_data() const;

    /**
     * @brief Exibe os dados do empréstimo.
     */
    void show_data();

    /**
     * @brief Exibe o menu de opções para o empréstimo.
     * @return Opção selecionada no menu.
     */
    int _menu() override;

    /**
     * @brief Regista um novo empréstimo.
     * @return 1 se o empréstimo foi registado com sucesso, 0 caso contrário.
     */
    int registerLoan();

    /**
     * @brief Processa a devolução de um item.
     */
    void processItemReturn();

    /**
     * @brief Procura um empréstimo específico.
     */
    void searchLoan();
};

#pragma region searchFuncs
/**
 * @brief Função de comparação para ordenar empréstimos por código.
 * @tparam T Tipo genérico.
 * @param l1 Primeiro objeto a ser comparado.
 * @param l2 Segundo objeto a ser comparado.
 * @return Diferença entre os códigos dos empréstimos.
 */
template <class T>
int cmpLByC(T* l1, T* l2);

/**
 * @brief Função de comparação para ordenar empréstimos por título do item.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Resultado da comparação entre os títulos dos itens.
 */
template <class T>
int cmpLByIT(T* var1, T* var2);

/**
 * @brief Função de comparação para ordenar empréstimos por autor do item.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Resultado da comparação entre os autores dos itens.
 */
template <class T>
int cmpLByIA(T* var1, T* var2);

/**
 * @brief Função de comparação para ordenar empréstimos por data de publicação do item.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Diferença entre as datas de publicação dos itens.
 */
template <class T>
int cmpLByIPd(T* var1, T* var2);

/**
 * @brief Função de comparação para ordenar empréstimos por nome do leitor.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Resultado da comparação entre os nomes dos leitores.
 */
template <class T>
int cmpLByRN(T* var1, T* var2);

/**
 * @brief Função de comparação para ordenar empréstimos por data de início.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Diferença entre as datas de início dos empréstimos.
 */
template <class T>
int cmpLBySD(T* var1, T* var2);

/**
 * @brief Função de comparação para ordenar empréstimos por data de fim.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Diferença entre as datas de fim dos empréstimos.
 */
template <class T>
int cmpLByFD(T* var1, T* var2);

/**
 * @brief Função de comparação para ordenar empréstimos por estado de entrega.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Diferença entre os estados de entrega dos empréstimos.
 */
template <class T>
int cmpLByD(T* var1, T* var2);

/**
 * @brief Função de comparação para ordenar empréstimos por valor da multa.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Diferença entre os valores das multas dos empréstimos.
 */
template <class T>
int cmpLByF(T* var1, T* var2);

/**
 * @brief Função de contagem de empréstimos por nome do leitor.
 * @tparam T Tipo genérico.
 * @param v1 Primeiro objeto a ser comparado.
 * @param v2 Segundo objeto a ser comparado.
 * @return Resultado da comparação entre os nomes dos leitores.
 */
template <class T>
int countLoanByReaderName(T* v1, T* v2);

/**
 * @brief Função de contagem de empréstimos por leitor.
 * @tparam T Tipo genérico.
 * @param l1 Primeiro objeto a ser comparado.
 * @param l2 Segundo objeto a ser comparado.
 * @return Resultado da comparação entre os leitores.
 */
template <class T>
int countReaderLoan(T* l1, T* l2);
#pragma endregion

#endif // LOAN_H