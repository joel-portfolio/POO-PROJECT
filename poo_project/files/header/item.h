/**
 * @file item.h
 * @brief Ficheiro de cabeçalho para a classe Item.
 *
 * Este ficheiro contém a declaração da classe Item, que representa um item genérico
 * numa biblioteca. A classe inclui funcionalidades para gerir itens, como adicionar,
 * remover, listar, pesquisar e atualizar itens.
 *
 * @author Hugo Freitas - PV23018
 */

#ifndef ITEM_H
#define ITEM_H

#include <functional>
#include "./settings.h"
#include "./usefull.h"

using namespace std;

/**
 * @class Item
 * @brief Classe que representa um item numa biblioteca.
 *
 * A classe Item contém informações sobre um item, como código, título, autor,
 * data de publicação e disponibilidade. Também inclui métodos para manipulação
 * desses dados e funcionalidades de gestão de itens.
 */
class Item : public Library
{
private:
	int cod;                ///< Código único do item.
	string title;           ///< Título do item.
	string author;          ///< Autor do item.
	Date* pub_date;         ///< Ponteiro para a data de publicação do item.
	bool available;         ///< Estado de disponibilidade do item.
	static int last_cod;    ///< Último código utilizado para um item.

public:
	/**
	 * @brief Construtor da classe Item com todos os parâmetros.
	 *
	 * @param _cod Código do item.
	 * @param _title Título do item.
	 * @param _author Autor do item.
	 * @param _pub_date Data de publicação do item (em formato de string).
	 */
	Item(int _cod, string _title, string _author, string _pub_date);

	/**
	 * @brief Construtor da classe Item sem o código.
	 *
	 * @param _title Título do item.
	 * @param _author Autor do item.
	 * @param _pub_date Data de publicação do item (em formato de string).
	 */
	Item(string _title, string _author, string _pub_date);

	/**
	 * @brief Construtor da classe Item apenas com a data de publicação.
	 *
	 * @param _pub_date Ponteiro para a data de publicação do item.
	 */
	Item(Date* _pub_date);

	/**
	 * @brief Construtor da classe Item apenas com o código.
	 *
	 * @param _cod Código do item.
	 */
	Item(int _cod);

	/**
	 * @brief Construtor padrão da classe Item.
	 */
	Item();

	/**
	 * @brief Construtor da classe Item apenas com o título.
	 *
	 * @param _title Título do item.
	 */
	Item(string _title);

	/**
	 * @brief Destrutor virtual da classe Item.
	 *
	 * Liberta a memória alocada para a data de publicação.
	 */
	virtual ~Item() {
		delete pub_date;
	}

	/**
	 * @brief Método virtual para obter as configurações do item.
	 *
	 * @return Retorna um ponteiro para as configurações do item. Se não houver configurações, retorna NULL.
	 */
	virtual Settings* _settings() {
		cerr << "No static func available!" << endl;
		return NULL;
	}

	// Getters
	int _cod() const { return cod; }              ///< Retorna o código do item.
	string _title() const { return title; }       ///< Retorna o título do item.
	string _author() const { return author; }     ///< Retorna o autor do item.
	Date* _pub_date() const { return pub_date; }  ///< Retorna a data de publicação do item.
	bool _available() const { return available; } ///< Retorna o estado de disponibilidade do item.
	static int _last_cod() { return last_cod; }   ///< Retorna o último código utilizado.

	// Setters
	void _cod(int val) { cod = val; }             ///< Define o código do item.
	void _title(string val) { title = val; }      ///< Define o título do item.
	void _author(string val) { author = val; }    ///< Define o autor do item.
	void _pub_date(Date* val) { pub_date = val; } ///< Define a data de publicação do item.
	void _available(bool val) { available = val; }///< Define o estado de disponibilidade do item.
	static void _last_cod(int val) { last_cod = val; } ///< Define o último código utilizado.

	/**
	 * @brief Retorna os dados do item em formato de string para armazenamento em ficheiro.
	 *
	 * @return String com os dados do item separados por tabulações.
	 */
	virtual string file_data() const {
		return to_string(cod) + '\t' + title + '\t' + author + '\t' + pub_date->_date() + '\t' + to_string(available);
	}

	/**
	 * @brief Exibe os dados do item no ecrã.
	 *
	 * @param data Dados adicionais a serem exibidos (opcional).
	 */
	virtual void show_data(string data = "") const {
		cout << "Item nº " << cod << '\n'
			<< "Title:" << title << '\n'
			<< "Author:" << author << '\n'
			<< "Publication Date:" << pub_date << '\n'
			<< data
			<< "Available:" << (available ? "Yes" : "No") << endl;
	}

	/**
	 * @brief Método virtual para exibir o menu de gestão de itens.
	 *
	 * @return Retorna o código da opção selecionada no menu.
	 */
	int _menu() override;

	// Métodos virtuais para gestão de itens
	virtual void addItem() {}    ///< Adiciona um item.
	virtual void removeItem() {} ///< Remove um item.
	virtual void listItem() {}   ///< Lista os itens.
	virtual void searchItem() {} ///< Pesquisa um item.
	virtual void updateItem() {} ///< Atualiza um item.

	/**
	 * @brief Método template para editar um item.
	 *
	 * @tparam T Tipo do item a ser editado.
	 */
	template<class T>
	void g_editItem();
};

#pragma region searchFuncs
/**
 * @brief Compara o código de dois itens.
 *
 * @tparam T Tipo dos itens a serem comparados.
 * @param i1 Ponteiro para o primeiro item.
 * @param i2 Ponteiro para o segundo item.
 * @return Retorna 1 se os códigos forem iguais, 0 caso contrário.
 */
template <class T>
int cmpItemCod(T* i1, T* i2);

/**
 * @brief Compara o título de dois itens.
 *
 * @tparam T Tipo dos itens a serem comparados.
 * @param i1 Ponteiro para o primeiro item.
 * @param i2 Ponteiro para o segundo item.
 * @return Retorna 1 se os títulos forem iguais, 0 caso contrário.
 */
template <class T>
int cmpItemTitle(T* i1, T* i2);

/**
 * @brief Compara o autor de dois itens.
 *
 * @tparam T Tipo dos itens a serem comparados.
 * @param i1 Ponteiro para o primeiro item.
 * @param i2 Ponteiro para o segundo item.
 * @return Retorna 1 se os autores forem iguais, 0 caso contrário.
 */
template <class T>
int cmpItemAuthor(T* i1, T* i2);

/**
 * @brief Compara a data de publicação de dois itens.
 *
 * @tparam T Tipo dos itens a serem comparados.
 * @param i1 Ponteiro para o primeiro item.
 * @param i2 Ponteiro para o segundo item.
 * @return Retorna 1 se as datas forem iguais, 0 caso contrário.
 */
template <class T>
int cmpItemPubDate(T* i1, T* i2) { return 1; }

/**
 * @brief Conta os itens de um autor específico.
 *
 * @tparam T Tipo dos itens a serem comparados.
 * @param i1 Ponteiro para o primeiro item.
 * @param i2 Ponteiro para o segundo item.
 * @return Retorna 1 se os autores forem iguais e o item estiver disponível, 0 caso contrário.
 */
template <class T>
int countItembyAuthor(T* i1, T* i2) {
	string author1 = i1->_author();
	string author2 = i2->_author();
	int notAuthor = cmpItemAuthor(author1, author2);
	return notAuthor
		? notAuthor
		: !(i2->_item()->_available());
}

/**
 * @brief Compara a data de publicação de dois itens.
 *
 * @tparam T Tipo dos itens a serem comparados.
 * @param i1 Ponteiro para o primeiro item.
 * @param i2 Ponteiro para o segundo item.
 * @return Retorna 1 se as datas forem iguais, 0 caso contrário.
 */
template <class T>
int cmpPubDate(T* i1, T* i2);

/**
 * @brief Conta os itens com uma data de publicação específica.
 *
 * @tparam T Tipo dos itens a serem comparados.
 * @param var1 Ponteiro para o primeiro item.
 * @param var2 Ponteiro para o segundo item.
 * @return Retorna 1 se as datas forem iguais e o item estiver disponível, 0 caso contrário.
 */
template <class T>
int countItembyPubDate(T* var1, T* var2) {
	Item* i1 = (Item*)var1, * i2 = (Item*)var2;
	int notDate = (int)(i1->_pub_date() - i2->_pub_date());
	return notDate
		? notDate
		: !(i2->_available());
}

/**
 * @brief Compara dois itens.
 *
 * @tparam T Tipo dos itens a serem comparados.
 * @param i1 Ponteiro para o primeiro item.
 * @param i2 Ponteiro para o segundo item.
 * @return Retorna 0 (função a ser desenvolvida).
 */
template <class T>
int compareItens(T* i1, T* i2) {
	return 0;
}
#pragma endregion

#endif