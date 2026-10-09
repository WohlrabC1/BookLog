//
// Created by Carly Wohlrab on 10/8/26.
//

#include "Shelf.h"
#include <iostream>

using namespace std;

Shelf::Shelf() {
    string shelfName = "To Be Read";
    vector<Book> tbr;
}
Shelf::Shelf(string shelfName) {
    this->shelfName = shelfName;
    vector<Book> books;
}

// Getters
string Shelf::getSHelfName() const {
    return shelfName;
}

//Setters
void Shelf::setShelfName(string shelfName) {
    this->shelfName = shelfName;
}

void Shelf::addBook(Book book) {
    books.push_back(book);
}
void Shelf::removeBook(string title) {
    for (int i = 0; i < books.size(); i++) {
        if (title == books[i].get_title()) {
            books.erase(books.begin() + i);
        }
    }
}
void Shelf::removeBook(int index) {
    books.erase(books.begin() + index);
}
void Shelf::clearShelf() {
    books.clear();
}
void Shelf::displayShelf() const {
    for (int i = 0; i < books.size(); i++) {
        cout << books[i] << endl;
    }
}