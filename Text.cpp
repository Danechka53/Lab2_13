#include "Text.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cstring>

static bool english(char c) {
    return (c>='a' && c<='z') || (c>='A' && c<='Z');
}
void processFile(const std::string& path,std::ostream& out) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Не удалось открыть файл.");
    std::string line;
    bool empty=true;
    while (std::getline(file,line)) {
        empty=false;
        std::istringstream input(line);
        bool start=true;
        char c;
        while (input.get(c)) {
            if (start && english(c) && std::strchr("aeiou",c))
                c=char(c-'a'+'A');
            out.put(c);
            // Апостроф между буквами остаётся частью слова.
            if (english(c)) start=false;
            else if (!(c==39 && !start && english(char(input.peek())))) start=true;
        }
        out << '\n';
    }
    if (file.bad()) throw std::runtime_error("Ошибка чтения файла.");
    if (empty) out << "Файл пуст.\n";
}
