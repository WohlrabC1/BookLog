//
// Created by Carly Wohlrab on 10/8/26.
//

#include "Shelf.h"
#include <iostream>
#include <memory>

using namespace std;

Shelf::Shelf() {
    shelfName = "To Be Read";
}
Shelf::Shelf(string shelfName) {
    this->shelfName = shelfName;
}

// Getters
string Shelf::getShelfName() const {
    return shelfName;
}
const vector<shared_ptr<Book>>& Shelf::getBooks() const {
    return books;
}

//Setters
void Shelf::setShelfName(string shelfName) {
    this->shelfName = shelfName;
}

void Shelf::addBook(shared_ptr<Book> book) {
    books.push_back(move(book));
}
void Shelf::removeBook(string title) {
    for (int i = 0; i < books.size(); i++) {
        if (title == books[i]->get_title()) {
            books.erase(books.begin() + i);
            return;
        }
    }
}

shared_ptr<Book> Shelf::find_book(string title) {
    for (shared_ptr<Book>& b : Shelf::books) {
        if (b->get_title() == title) {
            return b;
        }
    }
    return nullptr;
}
void Shelf::removeBook(int index) {
    if (index >= 0 && index < books.size()) {
        books.erase(books.begin() + index);
    }
}
void Shelf::clearShelf() {
    books.clear();
}
void Shelf::displayShelf() const {
    if (books.empty()) {
        cout << "This shelf is empty!" << endl;
        return;
    }
    for (int i = 0; i < books.size(); i++) {
        cout << books[i]->get_info() << endl;
    }
}

int Shelf::getShelfSize() {
    return books.size();
}