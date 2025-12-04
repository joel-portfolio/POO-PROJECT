/**
 * @file common.h
 * @brief Ficheiro de cabeçalho para a classe Common, que representa um leitor comum na biblioteca.
 * @author Tiago Xu (pvXXXXX)
 * @version 1.0
 */

#ifndef COMMON_H
#define COMMON_H

#include "./reader.h"

 /**
  * @brief Classe que representa um leitor comum na biblioteca.
  * @details Esta classe herda da classe Reader e implementa funcionalidades específicas para leitores comuns.
  */
class Common : public Reader {
public:
    /**
     * @brief Construtor padrão da classe Common.
     */
    Common();

    /**
     * @brief Construtor da classe Common com nome.
     * @param _name Nome do leitor comum.
     */
    Common(string _name);

    /**
     * @brief Construtor da classe Common com código e nome.
     * @param _cod Código do leitor comum.
     * @param _name Nome do leitor comum.
     */
    Common(int _cod, string _name);

    /**
     * @brief Destrutor da classe Common.
     */
    ~Common();

    /**
     * @brief Retorna os dados do leitor comum num formato adequado para ficheiro.
     * @return String com os dados formatados.
     */
    string file_data() const override;

    /**
     * @brief Exibe os dados do leitor comum.
     * @param data Informação adicional a ser exibida.
     */
    void show_data(string data = "") const override;

    /**
     * @brief Exibe o menu de opções para o leitor comum.
     * @return Opção selecionada no menu.
     */
    int _menu() override;

    /**
     * @brief Atualiza as informações de um leitor comum.
     */
    void updateReader() override;

    /**
     * @brief Adiciona um novo leitor comum.
     */
    void addReader() override;

    /**
     * @brief Remove um leitor comum existente.
     */
    void removeReader() override;

    /**
     * @brief Lista todos os leitores comuns.
     */
    void listReader() override;

    /**
     * @brief Procura um leitor comum específico.
     */
    void searchReader() override;
};

#endif