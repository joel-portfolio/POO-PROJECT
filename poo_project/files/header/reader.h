/**
 * @file reader.h
 * @brief Ficheiro de cabeçalho para a classe Reader, que representa um leitor na biblioteca.
 * @author Tiago Xu (pvXXXXX)
 * @version 1.0
 */

#ifndef READER_H
#define READER_H

#include "./library.h"
#include <string>

using namespace std;

/**
 * @brief Classe que representa um leitor na biblioteca.
 * @details Esta classe armazena informações como código e nome do leitor.
 */
class Reader : public Library {
private:
    int cod; ///< Código único do leitor.
    string name; ///< Nome do leitor.
    static int last_cod; ///< Último código utilizado para gerar novos códigos de leitor.

public:
    /**
     * @brief Construtor padrão da classe Reader.
     * @details Inicializa o código com 0 e o nome como uma string vazia.
     */
    Reader();

    /**
     * @brief Construtor da classe Reader com código.
     * @param _cod Código do leitor.
     */
    Reader(int _cod);

    /**
     * @brief Construtor da classe Reader com nome.
     * @param _name Nome do leitor.
     */
    Reader(string _name);

    /**
     * @brief Construtor da classe Reader com código e nome.
     * @param _cod Código do leitor.
     * @param _name Nome do leitor.
     */
    Reader(int _cod, string _name);

    /**
     * @brief Destrutor virtual da classe Reader.
     */
    virtual ~Reader() {}

    // Métodos Getters
    int _cod() const { return cod; } ///< Retorna o código do leitor.
    string _name() const { return name; } ///< Retorna o nome do leitor.
    static int _last_cod() { return last_cod; } ///< Retorna o último código utilizado.

    // Métodos Setters
    void _cod(int val) { cod = val; } ///< Define o código do leitor.
    void _name(string val) { name = val; } ///< Define o nome do leitor.
    static void _last_cod(int val) { last_cod = val; } ///< Define o último código utilizado.

    /**
     * @brief Retorna os dados do leitor num formato adequado para ficheiro.
     * @return String com os dados formatados.
     */
    virtual string file_data() const;

    /**
     * @brief Exibe os dados do leitor.
     * @param data Informação adicional a ser exibida.
     */
    virtual void show_data(string data = "") const;

    /**
     * @brief Exibe o menu de opções para o leitor.
     * @return Opção selecionada no menu.
     */
    int _menu() override;

    // Métodos virtuais para operações específicas
    virtual void updateReader() {} ///< Atualiza as informações do leitor.
    virtual void addReader() {} ///< Adiciona um novo leitor.
    virtual void removeReader() {} ///< Remove um leitor existente.
    virtual void listReader() {} ///< Lista todos os leitores.
    virtual void searchReader() {} ///< Procura um leitor específico.
};

/**
 * @brief Função de comparação para ordenar leitores por código.
 * @tparam T Tipo genérico.
 * @param aux1 Primeiro objeto a ser comparado.
 * @param aux2 Segundo objeto a ser comparado.
 * @return Diferença entre os códigos dos leitores.
 */
template <class T>
int cmpReaderCod(T* aux1, T* aux2);

/**
 * @brief Função de comparação para ordenar leitores por nome.
 * @tparam T Tipo genérico.
 * @param aux1 Primeiro objeto a ser comparado.
 * @param aux2 Segundo objeto a ser comparado.
 * @return Resultado da comparação entre os nomes dos leitores.
 */
template <class T>
int cmpReaderName(T* aux1, T* aux2);

#endif