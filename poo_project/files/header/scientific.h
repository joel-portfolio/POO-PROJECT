/**
 * @file scientific.h
 * @brief Ficheiro de cabeçalho para a classe Scientific.
 *
 * Este ficheiro contém a declaração da classe Scientific, que representa um livro
 * científico numa biblioteca. A classe Scientific herda da classe Book e inclui
 * funcionalidades específicas para livros científicos, como o campo de estudo.
 *
 * @author Hugo Freitas - PV23018
 * @version 1.0
 */

#ifndef SCIENTIFIC_H
#define SCIENTIFIC_H

#include "./book.h"

 /**
  * @class Scientific
  * @brief Classe que representa um livro científico numa biblioteca.
  *
  * A classe Scientific contém informações específicas sobre um livro científico,
  * como o campo de estudo, além das informações herdadas da classe Book (ISBN, título,
  * autor, etc.).
  */
class Scientific : public Book
{
private:
    string field_of_study; ///< Campo de estudo do livro científico.

public:
    /**
     * @brief Construtor da classe Scientific com todos os parâmetros.
     *
     * @param _cod Código do livro científico.
     * @param _title Título do livro científico.
     * @param _author Autor do livro científico.
     * @param _pub_date Data de publicação do livro científico (em formato de string).
     * @param _isbn Número de identificação único do livro científico (ISBN).
     * @param _field_of_study Campo de estudo do livro científico.
     */
    Scientific(int _cod, string _title, string _author, string _pub_date, int _isbn, string _field_of_study)
        : Book(_cod, _title, _author, _pub_date, _isbn) {
        field_of_study = _field_of_study;
    }

    /**
     * @brief Construtor da classe Scientific sem o código.
     *
     * @param _title Título do livro científico.
     * @param _author Autor do livro científico.
     * @param _pub_date Data de publicação do livro científico (em formato de string).
     * @param _isbn Número de identificação único do livro científico (ISBN).
     * @param _field_of_study Campo de estudo do livro científico.
     */
    Scientific(string _title, string _author, string _pub_date, int _isbn, string _field_of_study)
        : Book(_title, _author, _pub_date, _isbn) {
        field_of_study = _field_of_study;
    }

    /**
     * @brief Construtor da classe Scientific apenas com o campo de estudo.
     *
     * @param _field_of_study Campo de estudo do livro científico.
     */
    Scientific(string _field_of_study);

    /**
     * @brief Construtor padrão da classe Scientific.
     */
    Scientific();

    /**
     * @brief Destrutor da classe Scientific.
     */
    ~Scientific() {}

    /**
     * @brief Retorna o campo de estudo do livro científico.
     *
     * @return O campo de estudo do livro científico.
     */
    string _field_of_study() const { return field_of_study; }

    /**
     * @brief Define o campo de estudo do livro científico.
     *
     * @param val O novo campo de estudo do livro científico.
     */
    void _field_of_study(string val) { field_of_study = val; }

    /**
     * @brief Retorna os dados do livro científico em formato de string para armazenamento em ficheiro.
     *
     * @return String com os dados do livro científico separados por tabulações.
     */
    string file_data() const override {
        return "i_b_s" + Book::file_data() + '\t' + field_of_study;
    }

    /**
     * @brief Exibe os dados do livro científico no ecrã.
     *
     * @param data Dados adicionais a serem exibidos (opcional).
     */
    void show_data(string data = "") const override {
        Book::show_data("Field of Study: " + field_of_study + '\n' + data);
    }

    /**
     * @brief Método para exibir o menu de gestão de livros científicos.
     *
     * @return O código da opção selecionada no menu.
     */
    int _menu() override;

    /**
     * @brief Adiciona um novo livro científico à lista de itens.
     */
    void addItem() override;

    /**
     * @brief Remove um livro científico da lista de itens.
     */
    void removeItem() override;

    /**
     * @brief Atualiza os dados de um livro científico existente.
     */
    void updateItem() override;

    /**
     * @brief Lista todos os livros científicos disponíveis.
     */
    void listItem() override;

    /**
     * @brief Pesquisa um livro científico com base em um atributo específico.
     */
    void searchItem() override;
};

/**
 * @brief Compara o campo de estudo de dois livros científicos.
 *
 * @tparam T Tipo dos livros científicos a serem comparados.
 * @param s1 Ponteiro para o primeiro livro científico.
 * @param s2 Ponteiro para o segundo livro científico.
 * @return O resultado da comparação dos campos de estudo.
 */
template <class T>
int cmpSBFieldStudy(T* s1, T* s2);

/**
 * @brief Compara o campo de estudo de dois livros científicos com base no ISBN.
 *
 * @tparam T Tipo dos livros científicos a serem comparados.
 * @param s1 Ponteiro para o primeiro livro científico.
 * @param s2 Ponteiro para o segundo livro científico.
 * @return O resultado da comparação dos campos de estudo com base no ISBN.
 */
template <class T>
int cmpSBFieldStudybyISBN(T* s1, T* s2);

#endif