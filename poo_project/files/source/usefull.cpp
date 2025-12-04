/**
 * @file usefull.cpp
 * @brief Implementação das funções e classes definidas em `usefull.h`.
 * @author Joel Martins (pv28262)
 * @version 1.0
 */

#include "./usefull.h"

 /**
  * @brief Converte uma string para booleano.
  * @param str String a ser convertida.
  * @return `true` se a string for "true" ou "TRUE", `false` caso contrário.
  */
bool stob(string& str) {
    return str == "true" || str == "TRUE" || !str.empty();
}

#pragma region file manager
/**
 * @brief Abre um ficheiro para leitura/escrita.
 * @param file_name Nome do ficheiro.
 * @param mode Modo de abertura do ficheiro.
 * @return O ficheiro aberto.
 * @throws runtime_error Se o ficheiro não puder ser aberto.
 */
fstream openRWFile(const string& file_name, ios_base::openmode mode) {
    fstream file(file_name, mode);
    if (!file) throw runtime_error("Error: Could not open file " + file_name);
    return file;
}

/**
 * @brief Lê uma linha de um input até um delimitador.
 * @tparam T Tipo do input (pode ser `istream` ou `string`).
 * @param input Input de onde a linha será lida.
 * @param str String onde o conteúdo será armazenado.
 * @param delim Delimitador (padrão: '\n').
 * @return `true` se algo foi lido, `false` caso contrário.
 */
template <typename T>
bool _getline(T& input, string& str, char delim) {
    str.clear();
    char ch;

    if constexpr (is_same<T, string>::value) { // Handle std::string as input
        istringstream stream(input);           // Convert string to stream
        while (stream.get(ch) && ch != delim)  // Read until delimiter
            str += ch;
    }
    else {  // Handle std::istream and derived types (e.g., ifstream)
        static_assert(is_base_of<istream, T>::value, "Input must be an istream or string");
        while (input.get(ch) && ch != delim)   // Read from stream until delimiter
            str += ch;

        if (str.empty() && input.fail())        // Set failbit if no data was read
            input.setstate(ios::failbit);
    }

    return !str.empty();  // Return true if something was read, false otherwise
}

/**
 * @brief Divide uma linha em substrings com base em um delimitador.
 * @param line Linha a ser dividida.
 * @param delim Delimitador (padrão: '\t').
 * @return Vetor de substrings.
 */
vector<string> _scanline(string& line, char delim) {
    vector<string> arr = {};
    string aux;
    while (_getline(line, aux, delim))
        if (!aux.empty())
            arr.push_back(aux);
    return arr;
}
#pragma endregion

#pragma region menu
/**
 * @brief Define a cor do texto no console.
 * @param color Código da cor a ser aplicada.
 */
void setTextColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

/**
 * @brief Exibe um menu interativo.
 * @param func_arr Vetor de funções a serem executadas para cada opção do menu.
 * @param menu_opt Vetor de strings com as opções do menu.
 * @param menu_name Nome do menu.
 * @return O índice da opção selecionada.
 */
int menu(vector<function<void()>> func_arr, vector<string> menu_opt, string menu_name) {
    bool isMain = menu_name == "Main";

    if (!isMain) menu_opt.insert(menu_opt.begin(), "Back");
    menu_opt.push_back("Exit");
    func_arr.push_back([]() { exit(0); });

    do {
        int selectedIndex = 0;
        char key;

        while (true) {
            system("cls");
            setTextColor(11);
            string style(count_if(menu_name.begin(), menu_name.end(), [](char ch) { return ch != ' '; }), '=');
            cout << "#==" << style << "========#\n| " << menu_name << "'s Menu  |\n#==" << style << "========#\n";
            setTextColor(15);
            cout << "Use <UP> & <DOWN> para navegar, <ENTER> para selecionar.\n";

            for (size_t i = 0; i < menu_opt.size(); ++i) { // Print menu options
                setTextColor(i == selectedIndex ? 10 : 15);
                cout << (i == selectedIndex ? "> " : "  ") << menu_opt[i] << endl;
            }

            key = _getch();
            if (key == EX_KEY) { // Se for tecla de navegação (arrow key)
                key = _getch();
                if (key == UP_ARR)
                    selectedIndex = (selectedIndex > 0) ? selectedIndex - 1 : ((int)menu_opt.size()) - 1;
                else if (key == DOWN_ARR)
                    selectedIndex = (selectedIndex < ((int)menu_opt.size()) - 1) ? selectedIndex + 1 : 0;
            }
            else if (key == ENTER) // Se for ENTER, sair do loop
                break;
        }

        if (!isMain && !selectedIndex) return 0;
        else {
            system("cls");
            func_arr[selectedIndex - (isMain ? 0 : 1)]();
            if (selectedIndex) _getch();
        }
    } while (true);
}

/**
 * @brief Exibe um menu de opções.
 * @param menu_opt Vetor de strings com as opções do menu.
 * @param title Título do menu.
 * @return O índice da opção selecionada.
 */
int opt_menu(vector<string> menu_opt, string title) {
    int selectedIndex = 0;
    char key;

    while (true) {
        system("cls");
        setTextColor(11);
        cout << "===== " << title << " =====" << endl;
        setTextColor(15);
        cout << "Use <LEFT> & <RIGHT> to navigate, <ENTER> to select.\n\n";

        for (size_t i = 0; i < menu_opt.size(); ++i) {
            setTextColor(i == selectedIndex ? 10 : 15);
            cout << (i == selectedIndex ? " [" : "  ") << menu_opt[i] << (i == selectedIndex ? "] " : "  ");
            if ((i + 1) % 4 == 0) // opt number per line [4]
                cout << endl;
        }

        key = _getch();
        if (key == EX_KEY) { // Se for tecla de navegação (arrow key)
            key = _getch();
            if (key == LEFT_ARR)
                selectedIndex = (selectedIndex > 0) ? selectedIndex - 1 : ((int)menu_opt.size()) - 1;
            else if (key == RIGHT_ARR)
                selectedIndex = (selectedIndex < ((int)menu_opt.size()) - 1) ? selectedIndex + 1 : 0;
        }
        else if (key == ENTER) // Se for ENTER, sair do loop
            break;
    }
    return selectedIndex;
}
#pragma endregion

#pragma region DATE
#define _CRT_SECURE_NO_WARNINGS
/**
 * @brief Construtor padrão da classe Date.
 * @details Inicializa a data com o dia, mês e ano atuais.
 */
Date::Date() {
    time_t t = time(NULL);
    tm* localTime = localtime(&t);

    day = (char*)malloc(sizeof(char) * 3);
    month = (char*)malloc(sizeof(char) * 3);
    year = (char*)malloc(sizeof(char) * 5);

    snprintf(day, 3, "%02d", localTime->tm_mday);
    snprintf(month, 3, "%02d", localTime->tm_mon + 1);
    snprintf(year, 5, "%04d", localTime->tm_year + 1900);
}

/**
 * @brief Construtor da classe Date a partir de uma string.
 * @param str_date String no formato "dd-mm-aaaa".
 */
Date::Date(string str_date) {
    string aux;
    stringstream ss(str_date);

    getline(ss, aux, '-');
    day = (char*)malloc(aux.length() + 1);
    if (day) strcpy(day, aux.c_str());

    getline(ss, aux, '-');
    month = (char*)malloc(aux.length() + 1);
    if (month) strcpy(month, aux.c_str());

    getline(ss, aux);
    year = (char*)malloc(aux.length() + 1);
    if (year) strcpy(year, aux.c_str());
}

/**
 * @brief Construtor de cópia da classe Date.
 * @param s_date Objeto Date a ser copiado.
 */
Date::Date(Date& s_date) {
    if (!s_date.valid()) {
        cerr << "Invalid Date!" << endl;
        return;
    }
    day = (char*)malloc(sizeof(char) * 3);
    month = (char*)malloc(sizeof(char) * 3);
    year = (char*)malloc(sizeof(char) * 5);

    snprintf(day, 3, "%s", s_date.day);
    snprintf(month, 3, "%s", s_date.month);
    snprintf(year, 5, "%s", s_date.year);
}

/**
 * @brief Construtor da classe Date a partir de um número de dias.
 * @param dead_line Número de dias a partir da data atual.
 */
Date::Date(float dead_line) {
    time_t t = time(NULL);
    tm* localTime = localtime(&t);

    int daysToAdd = static_cast<int>(dead_line);

    localTime->tm_mday += daysToAdd + (dead_line - daysToAdd >= 0.5f);

    mktime(localTime);

    day = (char*)malloc(sizeof(char) * 3);
    month = (char*)malloc(sizeof(char) * 3);
    year = (char*)malloc(sizeof(char) * 5);

    snprintf(day, 3, "%2d", localTime->tm_mday);
    snprintf(month, 3, "%2d", localTime->tm_mon + 1);
    snprintf(year, 5, "%4d", localTime->tm_year + 1900);
}

/**
 * @brief Destrutor da classe Date.
 */
Date::~Date() {
    free(day);
    free(month);
    free(year);
}

/**
 * @brief Retorna o dia, mês ou ano da data.
 * @param opt Caractere que indica o que retornar: 'd' para dia, 'm' para mês, 'y' para ano.
 * @return O valor correspondente ao caractere fornecido.
 */
int Date::_date(char opt) {
    switch (opt) {
    case 'd': return atoi(day);
    case 'm': return atoi(month);
    case 'y': return atoi(year);
    default: return NULL;
    }
}

/**
 * @brief Retorna a data no formato "dd-mm-aaaa".
 * @return A data formatada como string.
 */
string Date::_date() {
    return string(day) + "-" + string(month) + "-" + string(year) + "\0";
}

/**
 * @brief Verifica se a data é válida.
 * @return `true` se a data for válida, `false` caso contrário.
 */
bool Date::valid() {
    bool validD = false;
    int _y = atoi(year), _m = atoi(month), _d = atoi(day);
    if (_m == 2)
        validD = (_d >= 1 && _d <= (is_leap_year() ? 29 : 28));
    else if (_m == 1 || _m == 3 || _m == 5 || _m == 7 || _m == 8 || _m == 10 || _m == 12)
        validD = (_d >= 1 && _d <= 31);
    else if (_m == 4 || _m == 6 || _m == 9 || _m == 11)
        validD = (_d >= 1 && _d <= 30);

    return !(_m < 1 || _m > 12) && validD;
}

/**
 * @brief Calcula o número de dias desde o início do calendário (01-01-0000).
 * @return O número de dias desde o início do calendário.
 */
int Date::days_since_start() {
    int days_in_month[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int aux = atoi(day);

    for (int i = 0; i < atoi(month) - 1; ++i)
        aux += (i == 1 && is_leap_year()) ? 29 : days_in_month[i];

    for (int i = 0; i < atoi(year); ++i)
        aux += (is_leap_year() ? 366 : 365);

    return aux;
}

/**
 * @brief Sobrecarga do operador de subtração para calcular a diferença entre duas datas.
 * @param other Outra data para comparar.
 * @return A diferença em dias entre as duas datas.
 */
int Date::operator-(Date& other) {
    return abs(this->days_since_start() - other.days_since_start());
}
#pragma endregion