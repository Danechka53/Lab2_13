#include "Book.h"
#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>
using namespace std;

Book::Book() { cout << "Book [" << this << "] конструктор без параметров\n"; }
Book::Book(const NOTE& n) {
    cout << "Book [" << this << "] конструктор с параметром\n";
    insert(0,n);
}
Book::Book(const Book& b) {
    cout << "Book [" << this << "] конструктор копирования\n";
    try {
        for (int i=0;i<b.size();++i) insert(i,b[i]);
    } catch (...) { clear(); throw; }
}
Book::~Book() {
    clear();
    cout << "Book [" << this << "] деструктор\n";
}
Book& Book::operator=(const Book& b) {
    if (this!=&b) {
        Book tmp(b);
        swap(rows,tmp.rows);
        swap(count,tmp.count);
    }
    return *this;
}
int Book::size() const { return count; }
const NOTE& Book::operator[](int i) const {
    if (i<0 || i>=count) throw out_of_range("Нет записи с таким номером.");
    return *rows[i];
}
// Остальные записи уже упорядочены. Перемещаем только изменённую.
int Book::reorder(int i) {
    while (i>0 && *rows[i]<*rows[i-1]) {
        swap(rows[i],rows[i-1]);
        --i;
    }
    while (i+1<count && *rows[i+1]<*rows[i]) {
        swap(rows[i],rows[i+1]);
        ++i;
    }
    return i;
}
int Book::insert(int i,const NOTE& n) {
    if (i<0 || i>count) throw out_of_range("Неверная позиция вставки.");
    auto item=make_unique<NOTE>(n);
    NOTE** next=new NOTE*[count+1];
    for (int j=0;j<i;++j) next[j]=rows[j];
    next[i]=item.release();
    for (int j=i;j<count;++j) next[j+1]=rows[j];
    delete[] rows;
    rows=next;
    ++count;
    return reorder(i);
}
int Book::replace(int i,const NOTE& n) {
    (*this)[i];
    NOTE* item=new NOTE(n);
    delete rows[i];
    rows[i]=item;
    return reorder(i);
}
void Book::erase(int i) {
    (*this)[i];
    delete rows[i];
    --count;
    for (;i<count;++i) rows[i]=rows[i+1];
    rows[count]=nullptr;
}
void Book::clear() {
    for (int i=0;i<count;++i) delete rows[i];
    delete[] rows;
    rows=nullptr;
    count=0;
}
void Book::show(ostream& out,int month) const {
    if (month<0 || month>12) throw out_of_range("Месяц должен быть от 1 до 12.");
    int found=0;
    for (int i=0;i<count;++i) {
        if (!month || rows[i]->getMonth()==month) {
            out << i+1 << ". " << *rows[i] << '\n';
            ++found;
        }
    }
    if (!found) out << (month ? "В этом месяце дней рождения нет.\n" : "Записная книжка пуста.\n");
}
