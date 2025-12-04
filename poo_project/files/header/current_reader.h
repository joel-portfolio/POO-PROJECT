/**
 * @file current_reader.h
 * @brief Ficheiro de cabeçalho para a variável global `curr_reader`, que armazena o leitor atualmente autenticado.
 * @author Joel Martins (pv28262)
 * @version 1.0
 */

#ifndef CURRENT_READER_H
#define CURRENT_READER_H

class Reader;

#include "./reader.h"

using namespace std;

/**
 * @brief Variável global que armazena o leitor atualmente autenticado.
 * @details Esta variável é utilizada para manter o estado do leitor que está atualmente a utilizar o sistema.
 */
extern Reader* curr_reader;

#endif // CURRENT_READER_H