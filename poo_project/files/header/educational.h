/**
 * @file educational.h
 * @brief Ficheiro de cabeçalho para a classe Educational.
 *
 * Este ficheiro contém a declaração da classe Educational, que representa um livro
 * educativo numa biblioteca. A classe Educational herda da classe Book e inclui
 * funcionalidades específicas para livros educativos, como o nível de educação.
 *
 * @author Hugo Freitas - PV23018
 * @version 1.0
 */

#ifndef EDUCATIONAL_H
#define EDUCATIONAL_H

#include "./book.h"

 /**
  * @class Educational
  * @brief Classe que representa um livro educativo numa biblioteca.
  *
  * A classe Educational contém informações específicas sobre um livro educativo,
  * como o nível de educação, além das informações herdadas da classe Book (ISBN, título,
  * autor, etc.).
  */
class Educational : public Book
{
private:
    string education_level; ///< Nível de educação do livro educativo.

public:
    /**
     * @brief Construtor da classe Educational com todos os parâmetros.
     *
     * @param _cod Código do livro educativo.
     * @param _title Título do livro educativo.
     * @param _author Autor do livro educativo.
     * @param _pub_date Data de publicação do livro educativo (em formato de string).
     * @param _isbn Número de identificação único do livro educativo (ISBN).
     * @param _education_level Nível de educação do livro educativo.
     */
    Educational(int _cod, string _title, string _author, string _pub_date, int _isbn, string _education_level)
        : Book(_cod, _title, _author, _pub_date, _isbn) {
        education_level = _education_level;
    }

    /**
     * @brief Construtor da classe Educational sem o código.
     *
     * @param _title Título do livro educativo.
     * @param _author Autor do livro educativo.
     * @param _pub_date Data de publicação do livro educativo (em formato de string).
     * @param _isbn Número de identificação único do livro educativo (ISBN).
     * @param _education_level Nível de educação do livro educativo.
     */
    Educational(string _title, string _author, string _pub_date, int _isbn, string _education_level)
        : Book(_title, _author, _pub_date, _isbn) {
        education_level = _education_level;
    }

    /**
     * @brief Construtor da classe Educational apenas com o nível de educação.
     *
     * @param _education_level Nível de educação do livro educativo.
     */
    Educational(string _education_level);

    /**
     * @brief Construtor da classe Educational com código e ISBN.
     *
     * @param _cod Código do livro educativo.
     * @param _isbn Número de identificação único do livro educativo (ISBN).
     */
    Educational(int _cod, int _isbn) : Book(_cod, "", "", "", _isbn) {}

    /**
     * @brief Construtor padrão da classe Educational.
     */
    Educational();

    /**
     * @brief Destrutor da classe Educational.
     */
    ~Educational() {}

    /**
     * @brief Define o nível de educação do livro educativo.
     *
     * @param val O novo nível de educação do livro educativo.
     */
    void _education_level(string val) { education_level = val; }

    /**
     * @brief Retorna o nível de educação do livro educativo.
     *
     * @return O nível de educação do livro educativo.
     */
    string _education_level() { return education_level; }

    /**
     * @brief Retorna os dados do livro educativo em formato de string para armazenamento em ficheiro.
     *
     * @return String com os dados do livro educativo separados por tabulações.
     */
    string file_data() const override {
        return "i_b_e" + Book::file_data() + '\t' + education_level;
    }

    /**
     * @brief Exibe os dados do livro educativo no ecrã.
     *
     * @param data Dados adicionais a serem exibidos (opcional).
     */
    void show_data(string data = "") const override {
        Book::show_data("Education Level: " + education_level + '\n' + data);
    }

    /**
     * @brief Método para exibir o menu de gestão de livros educativos.
     *
     * @return O código da opção selecionada no menu.
     */
    int _menu() override;

    /**
     * @brief Adiciona um novo livro educativo à lista de itens.
     */
    void addItem() override;

    /**
     * @brief Remove um livro educativo da lista de itens.
     */
    void removeItem() override;

    /**
     * @brief Atualiza os dados de um livro educativo existente.
     */
    void updateItem() override;

    /**
     * @brief Lista todos os livros educativos disponíveis.
     */
    void listItem() override;

    /**
     * @brief Pesquisa um livro educativo com base em um atributo específico.
     */
    void searchItem() override;
};

#pragma region CMP
/**
 * @brief Compara o nível de educação de dois livros educativos.
 *
 * @tparam T Tipo dos livros educativos a serem comparados.
 * @param b1 Ponteiro para o primeiro livro educativo.
 * @param b2 Ponteiro para o segundo livro educativo.
 * @return O resultado da comparação dos níveis de educação.
 */
template <class T>
int cmpEBEducationLevel(T* b1, T* b2);

/**
 * @brief Compara o nível de educação de dois livros educativos com base no ISBN.
 *
 * @tparam T Tipo dos livros educativos a serem comparados.
 * @param b1 Ponteiro para o primeiro livro educativo.
 * @param b2 Ponteiro para o segundo livro educativo.
 * @return O resultado da comparação dos níveis de educação com base no ISBN.
 */
template <class T>
int cmpEBEducationLevelbyISBN(T* b1, T* b2);
#pragma endregion

#endif