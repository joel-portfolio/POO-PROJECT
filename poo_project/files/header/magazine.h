/**
 * @file magazine.h
 * @brief Ficheiro de cabeçalho para a classe Magazine.
 *
 * Este ficheiro contém a declaração da classe Magazine, que representa uma revista
 * numa biblioteca. A classe Magazine herda da classe Item e inclui funcionalidades
 * específicas para revistas, como o número da edição.
 *
 * @author Hugo Freitas - PV23018
 * @version 1.0
 */

#ifndef MAGAZINE_H
#define MAGAZINE_H

#include "./item.h"

 /**
  * @class Magazine
  * @brief Classe que representa uma revista numa biblioteca.
  *
  * A classe Magazine contém informações específicas sobre uma revista, como o número
  * da edição, além das informações herdadas da classe Item (código, título, autor, etc.).
  */
class Magazine : public Item
{
private:
    string issue_number; ///< Número da edição da revista.
    static Settings* settings; ///< Configurações específicas para revistas.

public:
    /**
     * @brief Construtor da classe Magazine com todos os parâmetros.
     *
     * @param _cod Código da revista.
     * @param _title Título da revista.
     * @param _author Autor da revista.
     * @param _pub_date Data de publicação da revista (em formato de string).
     * @param _issue_number Número da edição da revista.
     */
    Magazine(int _cod, string _title, string _author, string _pub_date, string _issue_number)
        : Item(_cod, _title, _author, _pub_date) {
        issue_number = _issue_number;
    }

    /**
     * @brief Construtor da classe Magazine sem o código.
     *
     * @param _title Título da revista.
     * @param _author Autor da revista.
     * @param _pub_date Data de publicação da revista (em formato de string).
     * @param _issue_number Número da edição da revista.
     */
    Magazine(string _title, string _author, string _pub_date, string _issue_number)
        : Item(_title, _author, _pub_date) {
        issue_number = _issue_number;
    }

    /**
     * @brief Construtor da classe Magazine apenas com o número da edição.
     *
     * @param _issue_number Número da edição da revista.
     */
    Magazine(string _issue_number);

    /**
     * @brief Construtor padrão da classe Magazine.
     */
    Magazine();

    /**
     * @brief Destrutor da classe Magazine.
     */
    ~Magazine() {}

    /**
     * @brief Retorna o número da edição da revista.
     *
     * @return O número da edição da revista.
     */
    string _issue_number() const { return issue_number; }

    /**
     * @brief Define o número da edição da revista.
     *
     * @param val O novo número da edição da revista.
     */
    void _issue_number(string val) { issue_number = val; }

    /**
     * @brief Retorna as configurações específicas para revistas.
     *
     * @return Um ponteiro para as configurações.
     */
    static Settings* _settings() { return settings; }

    /**
     * @brief Define as configurações específicas para revistas.
     *
     * @param val Ponteiro para as configurações.
     */
    static void _settings(Settings* val) { settings = val; }

    /**
     * @brief Retorna os dados da revista em formato de string para armazenamento em ficheiro.
     *
     * @return String com os dados da revista separados por tabulações.
     */
    string file_data() const override {
        return "i_m" + Item::file_data() + '\t' + issue_number;
    }

    /**
     * @brief Exibe os dados da revista no ecrã.
     *
     * @param data Dados adicionais a serem exibidos (opcional).
     */
    void show_data(string data = "") const override {
        Item::show_data("Issue Number: " + issue_number + '\n' + data);
    }

    /**
     * @brief Método para exibir o menu de gestão de revistas.
     *
     * @return O código da opção selecionada no menu.
     */
    int _menu() override;

    /**
     * @brief Adiciona uma nova revista à lista de itens.
     */
    void addItem() override;

    /**
     * @brief Remove uma revista da lista de itens.
     */
    void removeItem() override;

    /**
     * @brief Atualiza os dados de uma revista existente.
     */
    void updateItem() override;

    /**
     * @brief Lista todas as revistas disponíveis.
     */
    void listItem() override;

    /**
     * @brief Pesquisa uma revista com base em um atributo específico.
     */
    void searchItem() override;
};

/**
 * @brief Compara o número da edição de duas revistas.
 *
 * @tparam T Tipo das revistas a serem comparadas.
 * @param var1 Ponteiro para a primeira revista.
 * @param var2 Ponteiro para a segunda revista.
 * @return O resultado da comparação dos números da edição.
 */
template <class T>
int cmpBookIssueNumber(T* var1, T* var2);

#endif