/**
 * @file reservation.cpp
 * @brief Implementação da classe Reservation, que representa uma reserva na biblioteca.
 * @author Joel Martins (pv28262)
 * @version 1.0
 */

#include "./reader.h"
#include "./item.h"
#include "./reservation.h"

int Reservation::last_cod = 0; ///< Inicialização do último código de reserva.

/**
 * @brief Construtor da classe Reservation com código, item e leitor.
 * @param _cod Código da reserva.
 * @param _item Item reservado.
 * @param _reader Leitor que realizou a reserva.
 */
Reservation::Reservation(int _cod, Item* _item, Reader* _reader) {
    cod = _cod;
    item = _item;
    reader = _reader;
}

/**
 * @brief Construtor da classe Reservation com item e leitor.
 * @param _item Item reservado.
 * @param _reader Leitor que realizou a reserva.
 */
Reservation::Reservation(Item* _item, Reader* _reader) {
    cod = genCod();
    item = _item;
    reader = _reader;
    last_cod++;
}

/**
 * @brief Construtor da classe Reservation com item.
 * @param _item Item reservado.
 */
Reservation::Reservation(Item* _item) {
    cod = 0;
    item = _item;
    reader = NULL;
}

/**
 * @brief Construtor da classe Reservation com leitor.
 * @param _reader Leitor que realizou a reserva.
 */
Reservation::Reservation(Reader* _reader) {
    cod = 0;
    item = NULL;
    reader = _reader;
}

/**
 * @brief Destrutor da classe Reservation.
 */
Reservation::~Reservation() {
    cod = 0;
    item = NULL;
    reader = NULL;
}

/**
 * @brief Função de contagem de reservas por leitor.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Resultado da comparação entre os leitores.
 */
template<class T>
inline int countReservReader(T* var1, T* var2) {
    Reservation* res1 = (Reservation*)var1;
    Reservation* res2 = (Reservation*)var2;
    Reader* r1 = (Reader*)res1->_reader();
    Reader* r2 = (Reader*)res2->_reader();
    return r1->_name().compare(r2->_name()) ? 1 : 0;
}