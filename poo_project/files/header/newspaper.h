/**
 * @file newspaper.h
 * @brief Ficheiro de cabeçalho para a classe Newspaper.
 *
 * Este ficheiro contém a declaração da classe Newspaper, que representa um jornal
 * numa biblioteca. A classe Newspaper herda da classe Item e inclui funcionalidades
 * específicas para jornais, como o ISSN.
 *
 * @author Hugo Freitas - PV23018
 */

#ifndef NEWSPAPER_H
#define NEWSPAPER_H

#include "./item.h"

 /**
  * @class Newspaper
  * @brief Classe que representa um jornal numa biblioteca.
  *
  * A classe Newspaper contém informações específicas sobre um jornal, como o ISSN,
  * além das informações herdadas da classe Item (código, título, autor, etc.).
  */
class Newspaper : public Item
{
private:
	string issn; ///< Número de identificação único do jornal (ISSN). Formato XXXX-XXXX (X= int || char).
	static Settings* settings; ///< Configurações específicas para jornais.

public:
	/**
	 * @brief Construtor da classe Newspaper com todos os parâmetros.
	 *
	 * @param _cod Código do jornal.
	 * @param _title Título do jornal.
	 * @param _author Autor do jornal.
	 * @param _pub_date Data de publicação do jornal (em formato de string).
	 * @param _issn Número de identificação único do jornal (ISSN).
	 */
	Newspaper(int _cod, string _title, string _author, string _pub_date, string _issn)
		: Item(_cod, _title, _author, _pub_date) {
		issn = _issn;
	}

	/**
	 * @brief Construtor da classe Newspaper sem o código.
	 *
	 * @param _title Título do jornal.
	 * @param _author Autor do jornal.
	 * @param _pub_date Data de publicação do jornal (em formato de string).
	 * @param _issn Número de identificação único do jornal (ISSN).
	 */
	Newspaper(string _title, string _author, string _pub_date, string _issn)
		: Item(_title, _author, _pub_date) {
		issn = _issn;
	}

	/**
	 * @brief Construtor da classe Newspaper apenas com o ISSN.
	 *
	 * @param _issn Número de identificação único do jornal (ISSN).
	 */
	Newspaper(string _issn);

	/**
	 * @brief Construtor padrão da classe Newspaper.
	 */
	Newspaper();

	/**
	 * @brief Destrutor da classe Newspaper.
	 */
	~Newspaper() {}

	// Getters e Setters
	string _issn() const { return issn; } ///< Retorna o ISSN do jornal.
	void _issn(string val) { issn = val; } ///< Define o ISSN do jornal.

	/**
	 * @brief Retorna as configurações específicas para jornais.
	 *
	 * @return Retorna um ponteiro para as configurações.
	 */
	static Settings* _settings() { return settings; }

	/**
	 * @brief Define as configurações específicas para jornais.
	 *
	 * @param val Ponteiro para as configurações.
	 */
	static void _settings(Settings* val) { settings = val; }

	/**
	 * @brief Retorna os dados do jornal em formato de string para armazenamento em ficheiro.
	 *
	 * @return String com os dados do jornal separados por tabulações.
	 */
	string file_data() const override {
		return "i_n" + Item::file_data() + '\t' + issn;
	}

	/**
	 * @brief Exibe os dados do jornal no ecrã.
	 *
	 * @param data Dados adicionais a serem exibidos (opcional).
	 */
	void show_data(string data = "") const override {
		Item::show_data("ISSN: " + issn + '\n' + data);
	}

	/**
	 * @brief Método para exibir o menu de gestão de jornais.
	 *
	 * @return Retorna o código da opção selecionada no menu.
	 */
	int _menu() override;

	// Métodos virtuais para gestão de jornais
	void addItem() override;    ///< Adiciona um jornal.
	void removeItem() override; ///< Remove um jornal.
	void updateItem() override; ///< Atualiza um jornal.
	void listItem() override;   ///< Lista os jornais.
	void searchItem() override; ///< Pesquisa um jornal.
};

/**
 * @brief Compara o ISSN de dois jornais.
 *
 * @tparam T Tipo dos jornais a serem comparados.
 * @param var1 Ponteiro para o primeiro jornal.
 * @param var2 Ponteiro para o segundo jornal.
 * @return Retorna o resultado da comparação dos ISSNs.
 */
template <class T>
int cmpBookIssn(T* var1, T* var2);

#endif