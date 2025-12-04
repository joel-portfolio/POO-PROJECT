/**
 * @file teacher.h
 * @brief Ficheiro de cabeçalho para a classe Teacher, que representa um leitor professor na biblioteca.
 * @author Tiago Xu (pvXXXXX)
 * @version 1.0
 */

#ifndef TEACHER_H
#define TEACHER_H

#include "./reader.h"

 /**
  * @brief Classe que representa um leitor professor na biblioteca.
  * @details Esta classe herda da classe Reader e implementa funcionalidades específicas para professores.
  */
class Teacher : public Reader {
public:
    /**
     * @brief Construtor padrão da classe Teacher.
     */
    Teacher();

    /**
     * @brief Construtor da classe Teacher com nome.
     * @param _name Nome do professor.
     */
    Teacher(string _name);

    /**
     * @brief Construtor da classe Teacher com código e nome.
     * @param _cod Código do professor.
     * @param _name Nome do professor.
     */
    Teacher(int _cod, string _name);

    /**
     * @brief Destrutor da classe Teacher.
     */
    ~Teacher() {}

    /**
     * @brief Retorna os dados do professor num formato adequado para ficheiro.
     * @return String com os dados formatados.
     */
    string file_data() const override;

    /**
     * @brief Exibe os dados do professor.
     * @param data Informação adicional a ser exibida.
     */
    void show_data(string data = "") const override;

    /**
     * @brief Exibe o menu de opções para o professor.
     * @return Opção selecionada no menu.
     */
    int _menu() override;

    /**
     * @brief Atualiza as informações de um professor.
     */
    void updateReader() override;

    /**
     * @brief Adiciona um novo professor.
     */
    void addReader() override;

    /**
     * @brief Remove um professor existente.
     */
    void removeReader() override;

    /**
     * @brief Lista todos os professores.
     */
    void listReader() override;

    /**
     * @brief Procura um professor específico.
     */
    void searchReader() override;
};

#endif