//
// Created by Carly Wohlrab on 10/8/26.
//

#include <iostream>
#include <string>
#include <vector>
#include "Book.h"
#include <memory>
#include "Audio_book.h"
using namespace std;
#ifndef M2OEP_CWOHLRAB_SHELF_H
#define M2OEP_CWOHLRAB_SHELF_H


class Shelf {
protected:
    string shelfName;
    vector<shared_ptr<Book>> books;

public:
    Shelf();
    Shelf(string shelfName);

    // Getters
    string getShelfName() const;
    const vector<shared_ptr<Book>>& getBooks() const;

    //Setters
    void setShelfName(string shelfName);

    void addBook(shared_ptr<Book> book);
    void removeBook(string title);
    void removeBook(int index);
    shared_ptr<Book> find_book(string title);
    void clearShelf();
    void displayShelf() const;
    int getShelfSize();
};



#endif //M2OEP_CWOHLRAB_SHELF_H