/**
 * @file item.cpp
 * @brief Ficheiro de implementação para a classe Item.
 *
 * Este ficheiro contém a implementação dos métodos da classe Item, que representa
 * um item genérico numa biblioteca. Inclui funcionalidades para criar, gerir e
 * manipular itens.
 *
 * @author Hugo Freitas - PV23018
 */

#include "./educational.h"
#include "./scifi.h"
#include "./scientific.h"
#include "./magazine.h"
#include "./newspaper.h"
#include "./library.h"

int Item::last_cod = 0; ///< Inicialização do último código utilizado.

#pragma region CONST/DEST
/**
 * @brief Construtor da classe Item com todos os parâmetros.
 *
 * @param _cod Código do item.
 * @param _title Título do item.
 * @param _author Autor do item.
 * @param _pub_date Data de publicação do item (em formato de string).
 */
Item::Item(int _cod, string _title, string _author, string _pub_date)
{
	cod = _cod;
	title = _title;
	author = _author;
	pub_date = new Date(_pub_date);
	available = true;
}

/**
 * @brief Construtor da classe Item sem o código.
 *
 * @param _title Título do item.
 * @param _author Autor do item.
 * @param _pub_date Data de publicação do item (em formato de string).
 */
Item::Item(string _title, string _author, string _pub_date)
{
	cod = last_cod++;
	title = _title;
	author = _author;
	pub_date = new Date(_pub_date);
	available = true;
}

/**
 * @brief Construtor da classe Item apenas com a data de publicação.
 *
 * @param _pub_date Ponteiro para a data de publicação do item.
 */
Item::Item(Date* _pub_date)
{
	cod = 0;
	title = "";
	author = "";
	pub_date = _pub_date;
	available = false;
}

/**
 * @brief Construtor da classe Item apenas com o código.
 *
 * @param _cod Código do item.
 */
Item::Item(int _cod) {
	cod = _cod;
	title = "";
	author = "";
	pub_date = NULL;
	available = false;
}

/**
 * @brief Construtor padrão da classe Item.
 */
Item::Item()
{
	cod = 0;
	title = "";
	author = "";
	pub_date = NULL;
	available = false;
}

/**
 * @brief Construtor da classe Item apenas com o título.
 *
 * @param _title Título do item.
 */
Item::Item(string _title) {
	cod = 0;
	title = _title;
	author = "";
	pub_date = NULL;
	available = false;
}
#pragma endregion

/**
 * @brief Método para exibir o menu de gestão de itens.
 *
 * @return Retorna o código da opção selecionada no menu.
 */
int Item::_menu() {
	vector<Item*> items_arr = {
		new Book(),
		new Magazine(),
		new Newspaper()
	};
	vector<function<void()>> func_arr = {
		[items_arr]() { items_arr[0]->_menu(); },
		[items_arr]() { items_arr[1]->_menu(); },
		[items_arr]() { items_arr[2]->_menu(); },
		[this]() {i_l->show_data(); },
		[this]() {i_l->exportData(); },
		[this]() {i_l->importData(); }
	};
	int opt = menu(func_arr, { "Book Menu", "Magazine Menu", "Newspaper Menu", "List Item's","Export Item's", "Import Item's" }, "Item's");
	for (auto item : items_arr)
		delete item;
	return opt;
}

/**
 * @brief Compara o código de dois itens.
 *
 * @tparam T Tipo dos itens a serem comparados.
 * @param i1 Ponteiro para o primeiro item.
 * @param i2 Ponteiro para o segundo item.
 * @return Retorna a diferença entre os códigos dos itens.
 */
template <class T>
int cmpItemCod(T* i1, T* i2) {
	Item* v1 = (Item*)i1, * v2 = (Item*)i2;
	return v1->_cod() - v2->_cod();
}

/**
 * @brief Compara o título de dois itens.
 *
 * @tparam T Tipo dos itens a serem comparados.
 * @param i1 Ponteiro para o primeiro item.
 * @param i2 Ponteiro para o segundo item.
 * @return Retorna o resultado da comparação dos títulos.
 */
template<class T>
int cmpItemTitle(T* i1, T* i2)
{
	Item* v1 = (Item*)i1, * v2 = (Item*)i2;
	return v1->_title().compare(v2->_title());
}

/**
 * @brief Compara o autor de dois itens.
 *
 * @tparam T Tipo dos itens a serem comparados.
 * @param i1 Ponteiro para o primeiro item.
 * @param i2 Ponteiro para o segundo item.
 * @return Retorna o resultado da comparação dos autores.
 */
template<class T>
int cmpItemAuthor(T* i1, T* i2)
{
	Item* v1 = (Item*)i1, * v2 = (Item*)i2;
	return v1->_author().compare(v2->_author());
}

/**
 * @brief Compara a data de publicação de dois itens.
 *
 * @tparam T Tipo dos itens a serem comparados.
 * @param i1 Ponteiro para o primeiro item.
 * @param i2 Ponteiro para o segundo item.
 * @return Retorna a diferença entre as datas de publicação.
 */
template<class T>
int cmpPubDate(T* i1, T* i2)
{
	Item* v1 = (Item*)i1, * v2 = (Item*)i2;
	return v1->_pub_date() - v2->_pub_date();
}

/**
 * @brief Método template para editar um item.
 *
 * @tparam T Tipo do item a ser editado.
 */
template<class T>
void Item::g_editItem()
{
	bool isEducational, isScientific, isSciFi, isNewspaper, isMagazine, isBook;
	isEducational = isScientific = isSciFi = isNewspaper = isMagazine = isBook = false;
	vector <string> str_v = { "Category", "Title", "Author", "Publication Date" };
	isEducational = is_same<T, Educational>::value;
	isScientific = is_same<T, Scientific>::value;
	isSciFi = is_same<T, SciFi>::value;
	isNewspaper = is_same<T, Newspaper>::value;
	isMagazine = is_same<T, Magazine>::value;
	isBook = isEducational || isScientific || isSciFi;
	this = (T*)this;
	if (is_same<T, Book>::value) {
		str_v.push_back("ISBN");
		if (isEducational)
			str_v.push_back("Educational Level");
		if (isScientific)
			str_v.push_back("Field of Study");
	}
	else if (isMagazine)
		str_v.push_back("Issue Number");
	else if (isNewspaper)
		str_v.push_back("ISSN");
	int opt = opt_menu(str_v, "Item");
	int ivar1;
	string svar1;

	if (opt == 0) {
		Item* temp_i = NULL;
		str_v = { "Educational", "Scientific", "SciFi", "Newspaper", "Magazine" };
		if (isBook || isMagazine)
			str_v.pop_back();
		if (isBook || isNewspaper)
			str_v.erase(str_v.begin() + 3);
		if (isSciFi || !isBook)
			str_v.erase(str_v.begin() + 2);
		if (isScientific || !isBook)
			str_v.erase(str_v.begin() + 1);
		if (isEducational || !isBook)
			str_v.erase(str_v.begin());
		opt = opt_menu(str_v, "Select New Category");
		if (str_v[opt] == "Educational")
			temp_i = new Educational(_cod(), _title(), _author(), _pub_date()->_date(), Book::_isbn(), str_cin("New Education Level:"));
		else if (str_v[opt] == "Scientific")
			temp_i = new Scientific(_cod(), _title(), _author(), _pub_date()->_date(), Book::_isbn(), str_cin("New Field of Study:"));
		else if (str_v[opt] == "SciFi")
			temp_i = new SciFi(_cod(), _title(), _author(), _pub_date()->_date(), Book::_isbn());
		else if (str_v[opt] == "Newspaper")
			temp_i = new Newspaper(_cod(), _title(), _author(), _pub_date()->_date(), str_cin("New ISSN:"));
		else if (str_v[opt] == "Magazine")
			temp_i = new Magazine(_cod(), _title(), _author(), _pub_date()->_date(), str_cin("New Issue Number:"));
		i_l->remove(this, cmpItemCod);
		i_l->push_sorted(temp_i, cmpItemCod);
	}
	else if (opt == 1) _title(str_cin("Enter new title: "));
	else if (opt == 2) _author(str_cin("Enter new author: "));
	else if (opt == 3)
	{
		Date* temp_d = new Date(str_cin("Enter new publication date (DD-MM-YYYY): "));
		if (temp_d->valid())
			_pub_date(temp_d);
		else {
			delete temp_d;
			cout << "Invalid date format. Try again!" << endl;
		}
	}
	else if (opt == 4) {
		if (str_v[opt] == "ISBN") {
			int int_t = int_cin("New ISBN:");
			NODE <Item>* temp_i = i_l->filtered_list(5)->find(new Item(int_t), cmpBookIsbn);
			if (!temp_i) {
				Book::_isbn(int_t);
				cout << "ISBN changed successfully!" << endl;
			}
			else
				cout << "Already exist a book with that ISBN! Try another one!" << endl;
		}
		else if (str_v[opt] == "Issue Number") {
			int int_m = int_cin("New Issue Number:");
			NODE <Item>* temp_i = i_l->filtered_list(4)->find(new Item(int_m), cmpBookIssueNumber);
			if (!temp_i) {
				Magazine::_issue_number(int_m);
				cout << "Issue Number changed successfully!" << endl;
			}
			else
				cout << "Already exist a book with that Issue Number! Try another one!" << endl;
		}
		else if (str_v[opt] == "ISSN") {
			int int_m = int_cin("New ISSN:");
			NODE <Item>* temp_i = i_l->filtered_list(3)->find(new Item(int_m), cmpBookIssn);
			if (!temp_i) {
				Newspaper::_issn(int_m);
				cout << "ISSN changed successfully!" << endl;
			}
			else
				cout << "Already exist a book with that ISSN! Try another one!" << endl;
		}

	}
	else if (opt == 5)
		if (str_v[opt] == "Educational Level") {
			string str_t = str_cin("New Educational Level:");
			NODE <Item>* temp_i = i_l->filtered_list(0)->find(new Educational(0, "", "", "", Book::_isbn(), str_t), cmpEBEducationLevelbyISBN);
			if (!temp_i) {
				Educational::_education_level(str_t);
				cout << "Education Level changed successfully!" << endl;
			}
			else
				cout << """Already exist at least two books with that ISBN and Education Level! Try another one!" << endl;
		}
		else if (str_v[opt] == "Field of Study") {
			string str_t = str_cin("New Field of Study:");
			NODE <Item>* temp_i = i_l->filtered_list(1)->find(new Scientific(0, "", "", "", Book::_isbn(), str_t), cmpSBFieldStudybyISBN);
			if (!temp_i) {
				Scientific::_field_of_study(str_t);
				cout << "Field of Study changed successfully!" << endl;
			}
			else
				cout << """Already exist at least two books with that ISBN and Field of Study! Try another one!" << endl;
		}
}