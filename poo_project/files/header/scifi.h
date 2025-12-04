/**
 * @file scifi.h
 * @brief Ficheiro de cabeçalho para a classe SciFi.
 *
 * Este ficheiro contém a declaração da classe SciFi, que representa um livro
 * de ficção científica numa biblioteca. A classe SciFi herda da classe Book
 * e inclui funcionalidades específicas para livros de ficção científica.
 *
 * @author Hugo Freitas - PV23018
 * @version 1.0
 */

#ifndef SCIFI_H
#define SCIFI_H

#include "./book.h"

 /**
  * @class SciFi
  * @brief Classe que representa um livro de ficção científica numa biblioteca.
  *
  * A classe SciFi contém informações específicas sobre um livro de ficção científica,
  * além das informações herdadas da classe Book (ISBN, título, autor, etc.).
  */
class SciFi : public Book
{
public:
    /**
     * @brief Construtor da classe SciFi com todos os parâmetros.
     *
     * @param _cod Código do livro de ficção científica.
     * @param _title Título do livro de ficção científica.
     * @param _author Autor do livro de ficção científica.
     * @param _pub_date Data de publicação do livro de ficção científica (em formato de string).
     * @param _isbn Número de identificação único do livro de ficção científica (ISBN).
     */
    SciFi(int _cod, string _title, string _author, string _pub_date, int _isbn)
        : Book(_cod, _title, _author, _pub_date, _isbn) {
    }

    /**
     * @brief Construtor da classe SciFi sem o código.
     *
     * @param _title Título do livro de ficção científica.
     * @param _author Autor do livro de ficção científica.
     * @param _pub_date Data de publicação do livro de ficção científica (em formato de string).
     * @param _isbn Número de identificação único do livro de ficção científica (ISBN).
     */
    SciFi(string _title, string _author, string _pub_date, int _isbn)
        : Book(_title, _author, _pub_date, _isbn) {
    }

    /**
     * @brief Construtor padrão da classe SciFi.
     */
    SciFi();

    /**
     * @brief Destrutor da classe SciFi.
     */
    ~SciFi() {}

    /**
     * @brief Retorna os dados do livro de ficção científica em formato de string para armazenamento em ficheiro.
     *
     * @return String com os dados do livro de ficção científica separados por tabulações.
     */
    string file_data() const override {
        return "i_b_sf" + Book::file_data();
    }

    /**
     * @brief Exibe os dados do livro de ficção científica no ecrã.
     *
     * @param data Dados adicionais a serem exibidos (opcional).
     */
    void show_data(string data = "") const override {
        Book::show_data(data);
    }

    /**
     * @brief Método para exibir o menu de gestão de livros de ficção científica.
     *
     * @return O código da opção selecionada no menu.
     */
    int _menu() override;

    /**
     * @brief Adiciona um novo livro de ficção científica à lista de itens.
     */
    void addItem() override;

    /**
     * @brief Remove um livro de ficção científica da lista de itens.
     */
    void removeItem() override;

    /**
     * @brief Atualiza os dados de um livro de ficção científica existente.
     */
    void updateItem() override;

    /**
     * @brief Lista todos os livros de ficção científica disponíveis.
     */
    void listItem() override;

    /**
     * @brief Pesquisa um livro de ficção científica com base em um atributo específico.
     */
    void searchItem() override;
};

#endif