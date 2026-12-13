#pragma once
#include <iosfwd>
#include <string>

class NOTE {
    std::string surname, name, phone;
    int birth[3]{};
public:
    NOTE();
    NOTE(const std::string&, const std::string&, const std::string&, int, int, int);
    NOTE(const NOTE&);
    ~NOTE();
    NOTE& operator=(const NOTE&);
    bool operator<(const NOTE&) const;
    const std::string& getSurname() const;
    const std::string& getName() const;
    const std::string& getPhone() const;
    int getDay() const;
    int getMonth() const;
    int getYear() const;
    void setSurname(const std::string&);
    void setName(const std::string&);
    void setPhone(const std::string&);
    void setBirth(int day,int month,int year);
};
std::istream& operator>>(std::istream&, NOTE&);
std::ostream& operator<<(std::ostream&, const NOTE&);
