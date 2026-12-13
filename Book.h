#pragma once
#include "NOTE.h"
class Book {
    NOTE** rows=nullptr;
    int count=0;
    int reorder(int index);
public:
    Book();
    explicit Book(const NOTE&);
    Book(const Book&);
    ~Book();
    Book& operator=(const Book&);
    const NOTE& operator[](int index) const;
    int size() const;
    int insert(int index,const NOTE&);
    int replace(int index,const NOTE&);
    void erase(int index);
    void clear();
    void show(std::ostream&,int month=0) const;
};
