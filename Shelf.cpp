//
// Created by Carly Wohlrab on 10/8/26.
//

#include "Shelf.h"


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