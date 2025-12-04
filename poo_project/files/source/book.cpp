/**
 * @file book.cpp
 * @brief Ficheiro de implementação para a classe Book.
 *
 * Este ficheiro contém a implementação dos métodos da classe Book, que representa
 * um livro numa biblioteca. Inclui funcionalidades para criar, gerir e manipular
 * livros, bem como métodos para comparar ISBNs e exibir menus específicos.
 *
 * @author Hugo Freitas - PV23018
 */

#include "./book.h"
#include "./educational.h"
#include "./scientific.h"
#include "./scifi.h"
#include "./gen_list.h"

extern G_List<Item>* i_l; ///< Lista global de itens.

using namespace std;

Settings* Book::settings = NULL; ///< Inicialização das configurações específicas para livros.

/**
 * @brief Construtor da classe Book com todos os parâmetros.
 *
 * @param _cod Código do livro.
 * @param _title Título do livro.
 * @param _author Autor do livro.
 * @param _pub_date Data de publicação do livro (em formato de string).
 * @param _isbn Número de identificação único do livro (ISBN).
 */
Book::Book(int _cod, string _title, string _author, string _pub_date, int _isbn)
	: Item(_cod, _title, _author, _pub_date) {
	isbn = _isbn;
}

/**
 * @brief Construtor da classe Book sem o código.
 *
 * @param _title Título do livro.
 * @param _author Autor do livro.
 * @param _pub_date Data de publicação do livro (em formato de string).
 * @param _isbn Número de identificação único do livro (ISBN).
 */
Book::Book(string _title, string _author, string _pub_date, int _isbn)
	: Item(_title, _author, _pub_date) {
	isbn = _isbn;
}

/**
 * @brief Construtor da classe Book apenas com o ISBN.
 *
 * @param _isbn Número de identificação único do livro (ISBN).
 */
Book::Book(int _isbn)
	: Item(0, "", "", "") {
	isbn = _isbn;
}

/**
 * @brief Construtor padrão da classe Book.
 */
Book::Book() : Item() {}

/**
 * @brief Compara o ISBN de dois livros.
 *
 * @tparam T Tipo dos livros a serem comparados.
 * @param b1 Ponteiro para o primeiro livro.
 * @param b2 Ponteiro para o segundo livro.
 * @return Retorna a diferença entre os ISBNs dos livros.
 */
template<class T>
inline int cmpBookIsbn(T* b1, T* b2)
{
	Book* v1 = (Book*)b1, * v2 = (Book*)b2;
	return v1->_isbn() - v2->_isbn();
}

/**
 * @brief Método para exibir o menu de gestão de livros.
 *
 * @return Retorna o código da opção selecionada no menu.
 */
int Book::_menu()
{
	vector<Book*> items_arr = {
		new Educational(),
		new Scientific(),
		new SciFi()
	};
	vector<function<void()>> func_arr = {
		[items_arr]() { items_arr[0]->_menu(); },
		[items_arr]() { items_arr[1]->_menu(); },
		[items_arr]() { items_arr[2]->_menu(); },
		[this]() { i_l->show_filtered_data(5); }
	};
	int opt = menu(func_arr, { "Educational Menu","Scientific Menu","SciFi Menu", "List Book's" }, "Readers");

	for (auto item : items_arr)
		delete item;

	return opt;
}