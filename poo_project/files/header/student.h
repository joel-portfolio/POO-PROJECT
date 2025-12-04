/**
 * @file student.h
 * @brief Ficheiro de cabeçalho para a classe Student, que representa um leitor estudante na biblioteca.
 * @author Tiago Xu (pvXXXXX)
 * @version 1.0
 */

#ifndef STUDENT_H
#define STUDENT_H

#include "./reader.h"

 /**
  * @brief Classe que representa um leitor estudante na biblioteca.
  * @details Esta classe herda da classe Reader e adiciona funcionalidades específicas para estudantes, como o departamento.
  */
class Student : public Reader {
private:
    string department; ///< Departamento do estudante.

public:
    /**
     * @brief Construtor padrão da classe Student.
     */
    Student();

    /**
     * @brief Construtor da classe Student com nome e departamento.
     * @param _name Nome do estudante.
     * @param _department Departamento do estudante.
     */
    Student(string _name, string _department);

    /**
     * @brief Construtor da classe Student com código, nome e departamento.
     * @param _cod Código do estudante.
     * @param _name Nome do estudante.
     * @param _department Departamento do estudante.
     */
    Student(int _cod, string _name, string _department);

    /**
     * @brief Destrutor da classe Student.
     */
    ~Student() {}

    /**
     * @brief Retorna o departamento do estudante.
     * @return Departamento do estudante.
     */
    string _department() { return department; }

    /**
     * @brief Define o departamento do estudante.
     * @param val Departamento a ser definido.
     */
    void _department(string val) { department = val; }

    /**
     * @brief Retorna os dados do estudante num formato adequado para ficheiro.
     * @return String com os dados formatados.
     */
    string file_data() const override;

    /**
     * @brief Exibe os dados do estudante.
     * @param data Informação adicional a ser exibida.
     */
    void show_data(string data = "") const override;

    /**
     * @brief Exibe o menu de opções para o estudante.
     * @return Opção selecionada no menu.
     */
    int _menu() override;

    /**
     * @brief Atualiza as informações de um estudante.
     */
    void updateReader() override;

    /**
     * @brief Adiciona um novo estudante.
     */
    void addReader() override;

    /**
     * @brief Remove um estudante existente.
     */
    void removeReader() override;

    /**
     * @brief Lista todos os estudantes.
     */
    void listReader() override;

    /**
     * @brief Procura um estudante específico.
     */
    void searchReader() override;
};

/**
 * @brief Função de comparação para ordenar estudantes por nome e departamento.
 * @tparam T Tipo genérico.
 * @param v1 Primeiro objeto a ser comparado.
 * @param v2 Segundo objeto a ser comparado.
 * @return Resultado da comparação entre os nomes e departamentos dos estudantes.
 */
template <class T>
int cmpStudent(T* v1, T* v2);

#endif