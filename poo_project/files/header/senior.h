/**
 * @file senior.h
 * @brief Ficheiro de cabeçalho para a classe Senior, que representa um leitor sénior na biblioteca.
 * @author Tiago Xu (pvXXXXX)
 * @version 1.0
 */

#ifndef SENIOR_H
#define SENIOR_H

#include "./reader.h"

 /**
  * @brief Classe que representa um leitor sénior na biblioteca.
  * @details Esta classe herda da classe Reader e implementa funcionalidades específicas para leitores seniores.
  */
class Senior : public Reader {
public:
    /**
     * @brief Construtor padrão da classe Senior.
     */
    Senior();

    /**
     * @brief Construtor da classe Senior com nome.
     * @param _name Nome do leitor sénior.
     */
    Senior(string _name);

    /**
     * @brief Construtor da classe Senior com código e nome.
     * @param _cod Código do leitor sénior.
     * @param _name Nome do leitor sénior.
     */
    Senior(int _cod, string _name);

    /**
     * @brief Destrutor da classe Senior.
     */
    ~Senior();

    /**
     * @brief Retorna os dados do leitor sénior num formato adequado para ficheiro.
     * @return String com os dados formatados.
     */
    string file_data() const override;

    /**
     * @brief Exibe os dados do leitor sénior.
     * @param data Informação adicional a ser exibida.
     */
    void show_data(string data = "") const override;

    /**
     * @brief Exibe o menu de opções para o leitor sénior.
     * @return Opção selecionada no menu.
     */
    int _menu() override;

    /**
     * @brief Atualiza as informações de um leitor sénior.
     */
    void updateReader() override;

    /**
     * @brief Adiciona um novo leitor sénior.
     */
    void addReader() override;

    /**
     * @brief Remove um leitor sénior existente.
     */
    void removeReader() override;

    /**
     * @brief Lista todos os leitores seniores.
     */
    void listReader() override;

    /**
     * @brief Procura um leitor sénior específico.
     */
    void searchReader() override;
};

#endif