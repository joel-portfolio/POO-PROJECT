/**
 * @file reservation.h
 * @brief Ficheiro de cabeçalho para a classe Reservation, que representa uma reserva na biblioteca.
 * @author Joel Martins (pv28262)
 * @version 1.0
 */

#ifndef RESERVATION_H
#define RESERVATION_H

#include <string>
#include <iostream>

using namespace std;

/**
 * @brief Classe que representa uma reserva na biblioteca.
 * @details Esta classe armazena informações sobre a reserva de um item por um leitor.
 */
class Reservation : public Library {
private:
    int cod; ///< Código único da reserva.
    Item* item; ///< Item reservado.
    Reader* reader; ///< Leitor que realizou a reserva.
    static int last_cod; ///< Último código utilizado para gerar novos códigos de reserva.

public:
    /**
     * @brief Construtor da classe Reservation com código, item e leitor.
     * @param _cod Código da reserva.
     * @param _item Item reservado.
     * @param _reader Leitor que realizou a reserva.
     */
    Reservation(int, Item*, Reader*);

    /**
     * @brief Construtor da classe Reservation com item e leitor.
     * @param _item Item reservado.
     * @param _reader Leitor que realizou a reserva.
     */
    Reservation(Item*, Reader*);

    /**
     * @brief Construtor da classe Reservation com item.
     * @param _item Item reservado.
     */
    Reservation(Item*);

    /**
     * @brief Construtor da classe Reservation com leitor.
     * @param _reader Leitor que realizou a reserva.
     */
    Reservation(Reader*);

    /**
     * @brief Destrutor da classe Reservation.
     */
    ~Reservation();

    // Métodos Setters
    /**
     * @brief Gera um novo código de reserva.
     * @return Novo código de reserva.
     */
    int genCod() { return last_cod + 1; }

    /**
     * @brief Define o código da reserva.
     * @param val Código a ser definido.
     */
    void _cod(int val) { cod = val; }

    /**
     * @brief Define o leitor da reserva.
     * @param val Leitor a ser definido.
     */
    void _reader(Reader* val) { reader = val; }

    /**
     * @brief Define o item da reserva.
     * @param val Item a ser definido.
     */
    void _item(Item* val) { item = val; }

    /**
     * @brief Define o último código utilizado.
     * @param val Último código a ser definido.
     */
    static void _last_cod(int val) { last_cod = val; }

    // Métodos Getters
    /**
     * @brief Retorna o código da reserva.
     * @return Código da reserva.
     */
    int _cod() const { return cod; }

    /**
     * @brief Retorna o leitor da reserva.
     * @return Leitor da reserva.
     */
    Reader* _reader() { return reader; }

    /**
     * @brief Retorna o item da reserva.
     * @return Item da reserva.
     */
    Item* _item() { return item; }

    /**
     * @brief Retorna o último código utilizado.
     * @return Último código utilizado.
     */
    static int _last_cod() { return last_cod; }

    /**
     * @brief Retorna os dados da reserva num formato adequado para ficheiro.
     * @return String com os dados formatados.
     */
    virtual string file_data() const {
        return "r" + to_string(cod) + '\t' + to_string(item->_cod()) + '\t' + to_string(reader->_cod());
    }

    /**
     * @brief Exibe os dados da reserva.
     * @param onlySettings Se verdadeiro, exibe apenas o código da reserva.
     */
    void show_data(bool onlySettings = false) const {
        cout << (onlySettings ? "Cod: " + to_string(cod) + "\n" : "") << endl;
    }
};

/**
 * @brief Função de contagem de reservas por leitor.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Resultado da comparação entre os leitores.
 */
template <class T>
int countReservReader(T*, T*);

#endif // RESERVATION_H