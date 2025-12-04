/**
 * @file book.h
 * @brief Ficheiro de cabeçalho para a classe Book.
 *
 * Este ficheiro contém a declaração da classe Book, que representa um livro
 * numa biblioteca. A classe Book herda da classe Item e inclui funcionalidades
 * específicas para livros, como o ISBN.
 *
 * @author Hugo Freitas - PV23018
 */

#ifndef BOOK_H
#define BOOK_H

#include "./item.h"

using namespace std;

/**
 * @class Book
 * @brief Classe que representa um livro numa biblioteca.
 *
 * A classe Book contém informações específicas sobre um livro, como o ISBN,
 * além das informações herdadas da classe Item (código, título, autor, etc.).
 */
class Book : public Item {
private:
	int isbn;               ///< Número de identificação único do livro (ISBN).
	static Settings* settings; ///< Configurações específicas para livros.

public:
	/**
	 * @brief Construtor da classe Book com todos os parâmetros.
	 *
	 * @param _cod Código do livro.
	 * @param _title Título do livro.
	 * @param _author Autor do livro.
	 * @param _pub_date Data de publicação do livro (em formato de string).
	 * @param _isbn Número de identificação único do livro (ISBN).
	 */
	Book(int _cod, string _title, string _author, string _pub_date, int _isbn);

	/**
	 * @brief Construtor da classe Book sem o código.
	 *
	 * @param _title Título do livro.
	 * @param _author Autor do livro.
	 * @param _pub_date Data de publicação do livro (em formato de string).
	 * @param _isbn Número de identificação único do livro (ISBN).
	 */
	Book(string _title, string _author, string _pub_date, int _isbn);

	/**
	 * @brief Construtor da classe Book apenas com o ISBN.
	 *
	 * @param _isbn Número de identificação único do livro (ISBN).
	 */
	Book(int _isbn);

	/**
	 * @brief Construtor padrão da classe Book.
	 */
	Book();

	/**
	 * @brief Destrutor da classe Book.
	 */
	~Book() {}

	// Getters e Setters
	int _isbn() const { return isbn; } ///< Retorna o ISBN do livro.
	void _isbn(int val) { isbn = val; } ///< Define o ISBN do livro.

	/**
	 * @brief Retorna as configurações específicas para livros.
	 *
	 * @return Retorna um ponteiro para as configurações.
	 */
	static Settings* _settings() { return settings; }

	/**
	 * @brief Define as configurações específicas para livros.
	 *
	 * @param val Ponteiro para as configurações.
	 */
	static void _settings(Settings* val) { settings = val; }

	/**
	 * @brief Retorna os dados do livro em formato de string para armazenamento em ficheiro.
	 *
	 * @return String com os dados do livro separados por tabulações.
	 */
	string file_data() const override {
		return Item::file_data() + '\t' + to_string(isbn);
	}

	/**
	 * @brief Exibe os dados do livro no ecrã.
	 *
	 * @param data Dados adicionais a serem exibidos (opcional).
	 */
	void show_data(string data = "") const override {
		Item::show_data("ISBN: " + to_string(isbn) + '\n' + data);
	}

	/**
	 * @brief Método para exibir o menu de gestão de livros.
	 *
	 * @return Retorna o código da opção selecionada no menu.
	 */
	int _menu() override;

	// Métodos virtuais para gestão de livros
	void addItem() override {}    ///< Adiciona um livro.
	void removeItem() override {} ///< Remove um livro.
	void listItem() override {}   ///< Lista os livros.
	void searchItem() override {} ///< Pesquisa um livro.
	void updateItem() override {} ///< Atualiza um livro.
};

/**
 * @brief Compara o ISBN de dois livros.
 *
 * @tparam T Tipo dos livros a serem comparados.
 * @param b1 Ponteiro para o primeiro livro.
 * @param b2 Ponteiro para o segundo livro.
 * @return Retorna a diferença entre os ISBNs dos livros.
 */
template <class T>
int cmpBookIsbn(T* b1, T* b2);

#endif