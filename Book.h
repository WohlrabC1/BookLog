//
// Created by Lisa Dion on 1/17/22.
//

#ifndef POLYMORPHISM_BOOK_H
#define POLYMORPHISM_BOOK_H

#include <ostream>
#include <string>
#include <vector>
using std::string, std::vector, std::endl;

class Book {
protected:
    // Book title (and subtitle, if any)
    string title;
    // Author(s) of the book
    vector<string> author;
    string genre;
    // ISBN number as string (may contain X and dashes)
    string ISBN;
    // Retail price in USD
    double retail_price;
    // Number of pages in the book
    int length;

public:
    // Constructors
    Book();
    Book(string title, string author, string genre, string ISBN, double price, int length);
    Book(string title, vector<string> authors, string genre, string ISBN, double price, int length);

    virtual ~Book() = default;
    // Getters
    string get_title() const;
    // If multiple authors, returns the first
    string get_author() const;
    vector<string> get_authors() const;
    string get_genre() const;
    string get_ISBN() const;
    double get_retail_price() const;
    int get_length() const;
    virtual string get_length_with_unit() const;

    // Setters
    void set_title(string title);
    void set_author(string author);
    void set_authors(vector<string> authors);
    void set_genre(string genre);
    void set_ISBN(string ISBN);
    void set_retail_price(double price);
    void set_length(int length);

    // Get book's information
    virtual string get_info() const;

    friend std::ostream& operator<<(std::ostream&os, const Book& book) {
        os << " " <<  book.get_title() << " " <<  book.get_author() << " " << book.get_genre() << " " << book.get_ISBN() << " " <<
            book.get_retail_price() << " " << book.get_length_with_unit() <<  endl;
        return os;
    }

};


#endif //POLYMORPHISM_BOOK_H
