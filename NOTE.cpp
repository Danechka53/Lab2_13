#include "NOTE.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <stdexcept>
using namespace std;

NOTE::NOTE() { cout << "NOTE [" << this << "] конструктор без параметров\n"; }
NOTE::NOTE(const string& s,const string& n,const string& p,int d,int m,int y) {
    cout << "NOTE [" << this << "] конструктор с параметрами\n";
    setSurname(s);
    setName(n);
    setPhone(p);
    setBirth(d,m,y);
}
NOTE::NOTE(const NOTE& other) {
    cout << "NOTE [" << this << "] конструктор копирования\n";
    *this=other;
}
NOTE::~NOTE() { cout << "NOTE [" << this << "] деструктор\n"; }
NOTE& NOTE::operator=(const NOTE& other) {
    if (this!=&other) {
        surname=other.surname;
        name=other.name;
        phone=other.phone;
        for (int i=0;i<3;++i) birth[i]=other.birth[i];
    }
    return *this;
}
const string& NOTE::getSurname() const { return surname; }
const string& NOTE::getName() const { return name; }
const string& NOTE::getPhone() const { return phone; }
int NOTE::getDay() const { return birth[0]; }
int NOTE::getMonth() const { return birth[1]; }
int NOTE::getYear() const { return birth[2]; }

// Получаем код буквы из UTF-8. Ё идёт между Е и Ж.
static int letter(const string& s,size_t& pos) {
    unsigned c=(unsigned char)s[pos++];
    if ((c==208 || c==209) && pos<s.size()) {
        unsigned b=(unsigned char)s[pos++];
        if ((b&192)!=128) return -1;
        c=((c&31)<<6)|(b&63);
    }
    if (c>='A' && c<='Z') c+=32;
    if (c>='a' && c<='z') return int(c);
    if (c==0x401 || c==0x451) return 211;
    if (c>=0x410 && c<=0x42F) c+=32;
    if (c>=0x430 && c<=0x44F) return 200+2*int(c-0x430);
    if (c=='-' || c==39 || c==' ') return int(c);
    return -1;
}
static void checkName(const string& s) {
    bool needLetter=true;
    for (size_t i=0;i<s.size();) {
        int key=letter(s,i);
        if (key<0 || (key<97 && needLetter))
            throw invalid_argument("Проверьте буквы и разделители в имени или фамилии.");
        needLetter=key<97;
    }
    if (needLetter) throw invalid_argument("Имя и фамилия должны завершаться буквой.");
}
static int compareNames(const string& a,const string& b) {
    size_t i=0,j=0;
    while (i<a.size() && j<b.size()) {
        int diff=letter(a,i)-letter(b,j);
        if (diff) return diff;
    }
    return (i<a.size())-(j<b.size());
}
bool NOTE::operator<(const NOTE& x) const {
    int diff=compareNames(surname,x.surname);
    return diff ? diff<0 : compareNames(name,x.name)<0;
}
void NOTE::setSurname(const string& s) { checkName(s); surname=s; }
void NOTE::setName(const string& s) { checkName(s); name=s; }
void NOTE::setPhone(const string& s) {
    int digits=0;
    for (size_t i=0;i<s.size();++i) {
        char c=s[i];
        if (c>='0' && c<='9') ++digits;
        else if (!(i==0 && c=='+') && c!=' ' && c!='-' && c!='(' && c!=')')
            throw invalid_argument("Недопустимый символ в телефоне.");
    }
    if (!digits) throw invalid_argument("В телефоне нет цифр.");
    phone=s;
}
void NOTE::setBirth(int d,int m,int y) {
    bool leap=y%400==0 || (y%4==0 && y%100!=0);
    int days=m==2 ? 28+leap : (m==4||m==6||m==9||m==11 ? 30 : 31);
    if (y<1 || y>9999 || m<1 || m>12 || d<1 || d>days)
        throw invalid_argument("Такой календарной даты нет.");
    birth[0]=d; birth[1]=m; birth[2]=y;
}

// Одна запись занимает четыре строки. Дата записывается через пробелы.
istream& operator>>(istream& in,NOTE& note) {
    string s,n,p,date;
    if (!getline(in,s) || !getline(in,n) || !getline(in,p) || !getline(in,date))
        return in;
    istringstream row(date);
    int d,m,y;
    char extra;
    if (!(row>>d>>m>>y) || row>>extra)
        throw invalid_argument("Введите день, месяц и год через пробел.");
    note=NOTE(s,n,p,d,m,y);
    return in;
}
ostream& operator<<(ostream& out,const NOTE& n) {
    char old=out.fill('0');
    out << n.getSurname() << ' ' << n.getName() << " | " << n.getPhone()
        << " | " << setw(2) << n.getDay() << '.' << setw(2) << n.getMonth()
        << '.' << setw(4) << n.getYear();
    out.fill(old);
    return out;
}
