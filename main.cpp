#include "Book.h"
#include "Text.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

string ask(const char* label) {
    cout << label;
    string s;
    if (!getline(cin,s)) throw runtime_error("Ввод завершён.");
    return s;
}
int number(const char* label,int low,int high) {
    istringstream input(ask(label));
    int value;
    char extra;
    if (!(input>>value) || input>>extra || value<low || value>high)
        throw invalid_argument("Введите целое число от "+to_string(low)+" до "+to_string(high)+".");
    return value;
}
int selectRecord(const Book& b) {
    if (!b.size()) throw out_of_range("Записная книжка пуста.");
    b.show(cout);
    return number("Номер записи: ",1,b.size())-1;
}
void add(Book& b) {
    cout << "Доступные позиции: 1–" << b.size()+1 << '\n';
    int i=number("Позиция вставки: ",1,b.size()+1)-1;
    NOTE n;
    ostringstream fields;
    fields << ask("Фамилия: ") << '\n';
    fields << ask("Имя: ") << '\n';
    fields << ask("Телефон: ") << '\n';
    fields << ask("Дата рождения (ДД ММ ГГГГ): ") << '\n';
    istringstream in(fields.str());
    if (!(in>>n)) throw invalid_argument("Неполная запись.");
    int pos=b.insert(i,n);
    cout << "После сортировки № " << pos+1 << ". " << b[pos] << '\n';
}
void edit(Book& b) {
    int i=selectRecord(b);
    NOTE n(b[i]);
    switch (number("1 Фамилия   2 Имя   3 Телефон   4 Дата рождения\nПоле: ",1,4)) {
    case 1: n.setSurname(ask("Новая фамилия: ")); break;
    case 2: n.setName(ask("Новое имя: ")); break;
    case 3: n.setPhone(ask("Новый телефон: ")); break;
    case 4: {
        int d=number("День: ",1,31);
        int m=number("Месяц: ",1,12);
        int y=number("Год: ",1,9999);
        n.setBirth(d,m,y);
        break;
    }
    }
    int pos=b.replace(i,n);
    cout << "После изменения № " << pos+1 << ". " << b[pos] << '\n';
}
int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    cout << "Лабораторная работа 2. Вариант 13. Потоки C++\n";
    Book book;
    while (cin) {
        try {
            cout << "\nЗаписей: " << book.size()
                 << "\n1 Добавить   2 Показать все   3 Найти по месяцу рождения"
                 << "\n4 Изменить   5 Удалить        6 Обработать английский текст"
                 << "\n7 Очистить   0 Выход\n";
            switch (number("Пункт: ",0,7)) {
            case 0: return 0;
            case 1: add(book); break;
            case 2: book.show(cout); break;
            case 3: book.show(cout,number("Месяц (1–12): ",1,12)); break;
            case 4: edit(book); break;
            case 5: book.erase(selectRecord(book)); cout << "Запись удалена.\n"; break;
            case 6: processFile(ask("Имя файла: "),cout); break;
            case 7:
                if (number("Очистить книжку? 1 Да, 0 Нет: ",0,1)) book.clear();
                break;
            }
        } catch (const exception& e) { cout << "Ошибка: " << e.what() << '\n'; }
    }
}
