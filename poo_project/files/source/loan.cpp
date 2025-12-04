/**
 * @file loan.cpp
 * @brief Implementação da classe Loan, que representa um empréstimo na biblioteca.
 * @author Joel Martins (pv28262)
 * @version 1.0
 */

#include "./item.h"
#include "./educational.h"
#include "./student.h"
#include "./common.h"
#include "./senior.h"
#include "./teacher.h"
#include "./reservation.h"
#include "./loan.h"

extern Reader* curr_reader; ///< Leitor atual.

int Loan::last_cod = 0; ///< Inicialização do último código de empréstimo.

#pragma region CLASS
#pragma region CONSTRUCTORS

/**
 * @brief Construtor da classe Loan com item.
 * @param _i Item a ser emprestado.
 */
Loan::Loan(Item* _i) {
    cod = 0;
    item = _i;
    reader = NULL;
    s_date = NULL;
    f_date = NULL;
    delivered = false;
}

/**
 * @brief Construtor da classe Loan com item e leitor.
 * @param _item Item a ser emprestado.
 * @param _reader Leitor que realizou o empréstimo.
 */
Loan::Loan(Item* _item, Reader* _reader) {
    cod = genCod();
    item = _item;
    reader = _reader;
    s_date = new Date();
    f_date = new Date(Library::_settings<Loan>()->_loan_days() * _item->_settings()->_loan_days());
    delivered = false;
}

/**
 * @brief Construtor da classe Loan com leitor.
 * @param _p Leitor que realizou o empréstimo.
 */
Loan::Loan(Reader* _p) {
    cod = 0;
    item = NULL;
    reader = _p;
    s_date = NULL;
    f_date = NULL;
    delivered = false;
}

/**
 * @brief Construtor da classe Loan com código, item, leitor, datas de início e fim.
 * @param l_cod Código do empréstimo.
 * @param _item Item a ser emprestado.
 * @param _reader Leitor que realizou o empréstimo.
 * @param _s_date Data de início do empréstimo.
 * @param _f_date Data de fim do empréstimo.
 */
Loan::Loan(int l_cod, Item* _item, Reader* _reader, Date* _s_date, Date* _f_date) {
    cod = l_cod;
    item = _item;
    reader = _reader;
    s_date = _s_date;
    f_date = _f_date;
    delivered = false;
}

/**
 * @brief Construtor da classe Loan com código, item, leitor, datas de início e fim, e estado de entrega.
 * @param l_cod Código do empréstimo.
 * @param _item Item a ser emprestado.
 * @param _reader Leitor que realizou o empréstimo.
 * @param _s_date Data de início do empréstimo.
 * @param _f_date Data de fim do empréstimo.
 * @param _delivered Estado de entrega do item.
 */
Loan::Loan(int l_cod, Item* _item, Reader* _reader, Date* _s_date, Date* _f_date, bool _delivered) {
    cod = l_cod;
    item = _item;
    reader = _reader;
    s_date = _s_date;
    f_date = _f_date;
    delivered = _delivered;
}

/**
 * @brief Construtor da classe Loan com estado de entrega.
 * @param _delivered Estado de entrega do item.
 */
Loan::Loan(bool _delivered) {
    cod = 0;
    item = NULL;
    reader = NULL;
    s_date = NULL;
    f_date = NULL;
    delivered = _delivered;
}

#pragma endregion

/**
 * @brief Calcula a multa do empréstimo.
 * @return Valor da multa em euros.
 */
float Loan::fine() {
    Date actual_date;
    return Library::getReaderSettings(reader)->_discount() * ((actual_date - *f_date) * GEN_FINE_VAL_P_DAY);
}

/**
 * @brief Retorna os dados do empréstimo num formato adequado para ficheiro.
 * @return String com os dados formatados.
 */
string Loan::file_data() const {
    return "l" + to_string(cod) + "\t"
        + to_string(item->_cod()) + "\t"
        + to_string(reader->_cod()) + "\t"
        + s_date->_date() + "\t"
        + f_date->_date() + "\n";
}

/**
 * @brief Exibe os dados do empréstimo.
 */
void Loan::show_data() {
    cout << "Cod: " << cod << '\n';
    item->show_data();
    reader->show_data();
    cout << "First day: " << s_date->_date() << '\n'
        << "Dead-line: " << f_date->_date() << '\n'
        << "Fine: " << fine() << '\n'
        << "Status: [" << (delivered ? "Delivered" : "Not Delivered") << ']' << endl;
}

/**
 * @brief Exibe o menu de opções para o empréstimo.
 * @return Opção selecionada no menu.
 */
int Loan::_menu() {
    Loan* temp_l = new Loan();
    vector<function<void()>> func_arr = {
        [temp_l]() { temp_l->registerLoan(); },
        [temp_l]() { temp_l->processItemReturn(); },
        [this]() { l_l->show_data(); },
        [this]() { l_l->count(new Loan(), cmpLByF)->show_data(); },
        [this]() { l_l->count(new Loan(curr_reader), countLoanByReaderName)->show_data(); },
        [this]() { l_l->show_filtered_data(); },
        [temp_l]() { temp_l->searchLoan(); },
        [this]() { l_l->exportData(); },
        [this]() { l_l->importData(); }
    };
    return menu(func_arr, { "Add Loan", "Return Loan", "List Loan", "List Loan By Pending Fines", "List Loan By Reader", "List Loan By Book", "Search Loan", "Export Loans", "Import Data" }, "Loan");
}

/**
 * @brief Regista um novo empréstimo.
 * @return 1 se o empréstimo foi registado com sucesso, 0 caso contrário.
 */
int Loan::registerLoan() {
    Settings* curr_set = Library::getReaderSettings(curr_reader);
    string var1;
    bool val = false;
    if (l_l->count(new Loan(curr_reader), countReaderLoan)->_size() < curr_set->_max_books()) {
        cout << "ADD LOAN\n\tItem's Title:\n\t\t |" << endl;
        _getline(cin, var1);
        G_List<Item>* temp_i_list = i_l->count(new Educational(var1, "", "", 0, ""), cmpItemTitle);
        Item* temp_i = NULL;
        for (NODE<Item>* node = temp_i_list->_start(); node != temp_i_list->_end(); node = node->_next()) {
            if (((Item*)node->_data())->_available()) {
                temp_i = (Item*)node->_data();
                break;
            }
        }
        if (temp_i) {
            Loan* aux_loan = new Loan(temp_i, curr_reader);
            l_l->_push_front(aux_loan);
            cout << "\nDelivery date:" << aux_loan->_f_date()->_date() << endl;
        }
        else if (curr_set->_can_prorrogation_reservation()) {
            G_List<Reservation>* temp_r_l = reservation_l->count(new Reservation(curr_reader), countReservReader);
            if (temp_r_l->_size() < (curr_set->_max_books() - 2)) {
                reservation_l->_push_back(new Reservation(temp_i_list->get(0)->_data(), curr_reader));
                val = true;
            }
            else {
                cout << "Wait until at least one item is available to make a new reservation!" << endl;
            }
        }
        else {
            cout << "The selected item is unavailable or does not exist." << endl;
        }
    }
    else {
        cout << "Return at least one borrowed item before creating a new loan!" << endl;
    }
    return val;
}

/**
 * @brief Processa a devolução de um item.
 */
void Loan::processItemReturn() {
    G_List<Loan>* tmp_list = l_l->count(new Loan(curr_reader), countReaderLoan);
    vector<string> str_vct;
    NODE<Loan>* aux = tmp_list->_start();
    while (aux) {
        Loan* data = aux->_data();
        if (!data->_delivered()) {
            str_vct.push_back(data->_item()->_title() + "(" + data->_s_date()->_date() + " -> " + data->_f_date()->_date() + ")");
        }
        aux = aux->_next();
    }

    Loan* l_n = l_l->get(opt_menu(str_vct, "Which item to return:") - 1)->_data();
    int prorr_days = 0;
    Date* curr_date = new Date();
    if (l_n) {
        int days_past_dead_line = curr_date - l_n->_f_date();
        if (Library::getReaderSettings(curr_reader)->_can_prorrogation_reservation()) {
            cout << "How many days you would like to prorrogue ur delivery?" << endl;
            cin >> prorr_days;
            cout << "The delivery will be prorroged " << days_past_dead_line + prorr_days << "days(" << days_past_dead_line << " + " << prorr_days << ")!" << endl;
            delete curr_date;
            curr_date = l_n->_f_date() + (days_past_dead_line + prorr_days);
            l_n->_f_date(curr_date);
        }
        else {
            int opt = 99;
            while (opt) opt = opt_menu({ "CONFIRM", "CANCEL" }, "Pay " + to_string(l_n->fine()) + " euros for " + to_string(days_past_dead_line) + " days of late delivery!");
            l_n->_delivered(true);
        }
    }
    else {
        cout << "Invalid selection!" << endl;
    }
}

/**
 * @brief Procura um empréstimo específico.
 */
void Loan::searchLoan() {
    int opt = opt_menu({ "Item", "Reader Name", "Start Date", "Dead-Line", "Delivered" }, "Search Loan by:") * 10;
    if (opt == 0) {
        opt += opt_menu({ "Title", "Author", "Publication Date" }, "Select one option:");
    }
    l_l->searchClassFunc(opt)->show_data();
}

#pragma endregion
#pragma region HELPERS

/**
 * @brief Função de contagem de empréstimos por leitor.
 * @tparam T Tipo genérico.
 * @param l1 Primeiro objeto a ser comparado.
 * @param l2 Segundo objeto a ser comparado.
 * @return Resultado da comparação entre os leitores.
 */
template<class T>
int countReaderLoan(T* l1, T* l2) {
    Loan* v1 = (Loan*)l1;
    Loan* v2 = (Loan*)l2;
    Reader* r1 = v1->_reader();
    Reader* r2 = v2->_reader();
    int notReader = cmpReaderName(r1, r2);
    return notReader ? notReader : !(v2->_item()->_available());
}

/**
 * @brief Função de contagem de empréstimos por nome do leitor.
 * @tparam T Tipo genérico.
 * @param v1 Primeiro objeto a ser comparado.
 * @param v2 Segundo objeto a ser comparado.
 * @return Resultado da comparação entre os nomes dos leitores.
 */
template<class T>
int countLoanByReaderName(T* v1, T* v2) {
    Loan* l1 = (Loan*)v1;
    Loan* l2 = (Loan*)v2;
    return cmpReaderName(l1->_reader(), l2->_reader());
}

#pragma region searchFuncs

/**
 * @brief Função de comparação para ordenar empréstimos por código.
 * @tparam T Tipo genérico.
 * @param l1 Primeiro objeto a ser comparado.
 * @param l2 Segundo objeto a ser comparado.
 * @return Diferença entre os códigos dos empréstimos.
 */
template<class T>
int cmpLByC(T* l1, T* l2) {
    Loan* v1 = (Loan*)l1;
    Loan* v2 = (Loan*)l2;
    return v1->_cod() - v2->_cod();
}

/**
 * @brief Função de comparação para ordenar empréstimos por título do item.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Resultado da comparação entre os títulos dos itens.
 */
template<class T>
int cmpLByIT(T* var1, T* var2) {
    Loan* l1 = (Loan*)var1, * l2 = (Loan*)var2;
    return l1->_item()->_title().compare(l2->_item()->_title());
}

/**
 * @brief Função de comparação para ordenar empréstimos por autor do item.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Resultado da comparação entre os autores dos itens.
 */
template<class T>
int cmpLByIA(T* var1, T* var2) {
    Loan* l1 = (Loan*)var1, * l2 = (Loan*)var2;
    return l2->_item()->_author().compare(l1->_item()->_author());
}

/**
 * @brief Função de comparação para ordenar empréstimos por data de publicação do item.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Diferença entre as datas de publicação dos itens.
 */
template<class T>
int cmpLByIPd(T* var1, T* var2) {
    Loan* l1 = (Loan*)var1, * l2 = (Loan*)var2;
    return l1->_item()->_pub_date() - l2->_item()->_pub_date();
}

/**
 * @brief Função de comparação para ordenar empréstimos por nome do leitor.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Resultado da comparação entre os nomes dos leitores.
 */
template<class T>
int cmpLByRN(T* var1, T* var2) {
    Loan* l1 = (Loan*)var1, * l2 = (Loan*)var2;
    return l1->_reader()->_name().compare(l2->_reader()->_name());
}

/**
 * @brief Função de comparação para ordenar empréstimos por data de início.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Diferença entre as datas de início dos empréstimos.
 */
template<class T>
int cmpLBySD(T* var1, T* var2) {
    Loan* l1 = (Loan*)var1, * l2 = (Loan*)var2;
    return l2->_s_date() - l1->_s_date();
}

/**
 * @brief Função de comparação para ordenar empréstimos por data de fim.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Diferença entre as datas de fim dos empréstimos.
 */
template<class T>
int cmpLByFD(T* var1, T* var2) {
    Loan* l1 = (Loan*)var1, * l2 = (Loan*)var2;
    return l2->_f_date() - l1->_f_date();
}

/**
 * @brief Função de comparação para ordenar empréstimos por estado de entrega.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Diferença entre os estados de entrega dos empréstimos.
 */
template<class T>
int cmpLByD(T* var1, T* var2) {
    Loan* l1 = (Loan*)var1, * l2 = (Loan*)var2;
    return l1->_delivered() != l2->_delivered();
}

/**
 * @brief Função de comparação para ordenar empréstimos por valor da multa.
 * @tparam T Tipo genérico.
 * @param var1 Primeiro objeto a ser comparado.
 * @param var2 Segundo objeto a ser comparado.
 * @return Diferença entre os valores das multas dos empréstimos.
 */
template<class T>
int cmpLByF(T* var1, T* var2) {
    Loan* l_1 = (Loan*)var2;
    return l_1->fine() && !l_1->_delivered();
}

#pragma endregion

#pragma endregion