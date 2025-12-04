/**
 * @file usefull.h
 * @brief Ficheiro de cabeçalho que contém funções e classes utilitárias para o projeto.
 * @author Joel Martins (pv28262)
 * @version 1.0
 */

#ifndef USEFULL_H
#define USEFULL_H

#include <iostream>
#include <conio.h>
#include <windows.h>    // Para setTextColor
#include <vector>
#include <algorithm>    // Para count_if
#include <functional>   // Para function
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <fstream>
#include <sstream>
#include <time.h>

using namespace std;

#define error(msg) cout << "ERROR: " << msg << endl; ///< Macro para exibir mensagens de erro.
#define ENTER 13      ///< Código da tecla ENTER.
#define LEFT_ARR 75   ///< Código da seta para a esquerda.
#define RIGHT_ARR 77  ///< Código da seta para a direita.
#define UP_ARR 72     ///< Código da seta para cima.
#define DOWN_ARR 80   ///< Código da seta para baixo.
#define EX_KEY -32    ///< Código da tecla de extensão (para teclas de navegação).

/**
 * @class Date
 * @brief Classe para manipulação de datas.
 * @details Esta classe permite criar, manipular e validar datas.
 */
class Date {
private:
    char* day;   ///< Dia da data.
    char* month; ///< Mês da data.
    char* year;  ///< Ano da data.

    /**
     * @brief Verifica se o ano é bissexto.
     * @return `true` se o ano for bissexto, `false` caso contrário.
     */
    bool is_leap_year() {
        int aux = atoi(year);
        return (aux % 4 == 0 && (aux % 100 != 0 || aux % 400 == 0));
    }

public:
    Date(); ///< Construtor padrão que inicializa a data atual.
    Date(string); ///< Construtor que inicializa a data a partir de uma string no formato "dd-mm-aaaa".
    Date(Date&); ///< Construtor de cópia.
    Date(float); ///< Construtor que inicializa a data com base em um número de dias.
    ~Date(); ///< Destrutor.

    /**
     * @brief Retorna o dia, mês ou ano da data.
     * @param opt Caractere que indica o que retornar: 'd' para dia, 'm' para mês, 'y' para ano.
     * @return O valor correspondente ao caractere fornecido.
     */
    int _date(char opt);

    /**
     * @brief Retorna a data no formato "dd-mm-aaaa".
     * @return A data formatada como string.
     */
    string _date();

    /**
     * @brief Verifica se a data é válida.
     * @return `true` se a data for válida, `false` caso contrário.
     */
    bool valid();

    /**
     * @brief Calcula o número de dias desde o início do calendário (01-01-0000).
     * @return O número de dias desde o início do calendário.
     */
    int days_since_start();

    /**
     * @brief Sobrecarga do operador de subtração para calcular a diferença entre duas datas.
     * @param other Outra data para comparar.
     * @return A diferença em dias entre as duas datas.
     */
    int operator-(Date& other);
};

/**
 * @brief Define a cor do texto no console.
 * @param color Código da cor a ser aplicada.
 */
void setTextColor(int color);

/**
 * @brief Exibe um menu interativo.
 * @param func_arr Vetor de funções a serem executadas para cada opção do menu.
 * @param menu_opt Vetor de strings com as opções do menu.
 * @param menu_name Nome do menu.
 * @return O índice da opção selecionada.
 */
int menu(vector<function<void()>> func_arr, vector<string> menu_opt, string menu_name);

/**
 * @brief Exibe um menu de opções.
 * @param menu_opt Vetor de strings com as opções do menu.
 * @param title Título do menu.
 * @return O índice da opção selecionada.
 */
int opt_menu(vector<string> menu_opt, string title);

/**
 * @brief Abre um ficheiro para leitura/escrita.
 * @param file_name Nome do ficheiro.
 * @param mode Modo de abertura do ficheiro.
 * @return O ficheiro aberto.
 */
fstream openRWFile(const string& file_name, ios_base::openmode mode);

/**
 * @brief Lê uma linha de um input até um delimitador.
 * @tparam T Tipo do input (pode ser `istream` ou `string`).
 * @param input Input de onde a linha será lida.
 * @param str String onde o conteúdo será armazenado.
 * @param delim Delimitador (padrão: '\n').
 * @return `true` se algo foi lido, `false` caso contrário.
 */
template <typename T>
bool _getline(T& input, string& str, char delim = '\n');

/**
 * @brief Divide uma linha em substrings com base em um delimitador.
 * @param line Linha a ser dividida.
 * @param delim Delimitador (padrão: '\t').
 * @return Vetor de substrings.
 */
vector<string> _scanline(string& line, char delim = '\t');

/**
 * @brief Converte uma string para booleano.
 * @param str String a ser convertida.
 * @return `true` se a string for "true" ou "TRUE", `false` caso contrário.
 */
bool stob(string& str);

#endif