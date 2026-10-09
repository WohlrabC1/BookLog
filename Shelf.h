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

    //Setters
    void setShelfName(string shelfName);

    void addBook(Book book);
    void removeBook(string title);
    void removeBook(int index);
    void clearShelf();
    void displayShelf() const;
};


#endif //M2OEP_CWOHLRAB_SHELF_H