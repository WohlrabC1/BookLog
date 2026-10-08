//
// Created by Carly Wohlrab on 10/8/26.
//

#include <iostream>
#include <string>
#include <vector>
#include "Book.h"
#include "Audio_book.h"

#ifndef M2OEP_CWOHLRAB_SHELF_H
#define M2OEP_CWOHLRAB_SHELF_H


class Shelf {
protected:
    string shelfName;
    vector<Book> books;

public:
    Shelf();
    Shelf(string shelfName);

    // Getters
    string getSHelfName() const;
    vector<Book> getShelf() const;

    //Setters
    void setShelfName(string shelfName);

    void addBook(Book book) const;
    void rmeoveBook(Book book) const;
    void removeBook(int index) const;
    void clearShelf() const;

};


#endif //M2OEP_CWOHLRAB_SHELF_H