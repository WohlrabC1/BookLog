//
// Created by Carly Wohlrab on 10/5/26.
//

#include "Audio_book.h"
#include "Book.h"
#include "Shelf.h"
#include <iostream>
#include <sstream>
#include <memory>
#include <fstream>

using namespace std;
void loadShelves(const string& filename);
vector<Shelf> shelves;
int menu();
bool add_book_to_shelf(string shelf_name, Book book);
int validate_numbers( const string& prompt);
string validate_strings(const string& prompt);
double validate_double(const string& prompt);
unique_ptr<Book> create_book();
string lower(string word);
int find_or_create_shelf(vector<Shelf>& shelves, const string& shelf_name);
void saveShelves(vector<Shelf>& shelves, string filename);

int main() {
    loadShelves("../data/BookLog.txt");

    int choice = menu();

    while (choice != 5) {
        switch (choice)
        {
            case 1: {
                shared_ptr<Book> new_book = create_book();
                string shelf_name = validate_strings("Enter Shelf Name:");
                int shelfIndex = find_or_create_shelf(shelves, shelf_name);
                shelves[shelfIndex].addBook(move(new_book));
                break;
            }
            case 2: {
                string shelf_name = validate_strings("Which shelf would you like to remove a book from?");
                int shelfIndex = find_or_create_shelf(shelves, shelf_name);
                shelves[shelfIndex].displayShelf();

                string removed_book = validate_strings("which book would you like to remove?");
                shelves[shelfIndex].removeBook(removed_book);
                break;
            }
                case 3: {
                cout << "current shelves: ";
                for (int i = 0; i < shelves.size(); i++) {
                    if (i == shelves.size() - 1) {
                        cout << shelves[i].getShelfName() << endl;
                    }
                    else {
                        cout << shelves[i].getShelfName() << ",";
                    }
                }
                string shelf_name = validate_strings("Which shelf would you like to see?");
                int shelfIndex = find_or_create_shelf(shelves, shelf_name);
                shelves[shelfIndex].displayShelf();
                break;
            }
            case 4: {
                string shelf_name = validate_strings("Which shelf would you like to update a book on?");
                int shelfIndex = find_or_create_shelf(shelves, shelf_name);
                shelves[shelfIndex].displayShelf();

                string book_to_update = validate_strings("Which book would you like to update?");
                string audio = lower(validate_strings("is it an audio book? (yes/no)"));
                shared_ptr<Book> update_book = nullptr;
                if (audio == "yes") {
                    update_book = shelves[shelfIndex].find_book(book_to_update);
                }
                else if (audio == "no") {
                    update_book = shelves[shelfIndex].find_book(book_to_update);
                }
                else {
                    cout << "Invalid choice. Please enter yes or no.\n";
                }

                string field_to_update = validate_strings("Which field of the book would you like to update?");

                if (lower(field_to_update) == "title") {
                    string title = validate_strings("New title: ");
                    update_book->set_title(title);
                }

                else if (lower(field_to_update) == "author") {
                    string author = validate_strings("New author: ");
                    update_book->set_author(author);
                }

                else if (lower(field_to_update) == "genre") {
                    string genre = validate_strings("New genre: ");
                    update_book->set_genre(genre);
                }

                else if (lower(field_to_update) == "isbn") {
                    string isbn = validate_strings("New ISBN: ");
                    update_book->set_ISBN(isbn);
                }

                else if (lower(field_to_update) == "price") {
                    double price = validate_double("New price: ");
                    update_book->set_retail_price(price);
                }

                else if (lower(field_to_update) == "length") {
                    if (audio == "yes") {
                        int length = validate_numbers("Enter Length in Minutes (numbers only!): ");
                        update_book->set_length(length);
                    }
                    else if (audio == "no") {
                        int length = validate_numbers("Enter Length in Pages (numbers only!): ");
                        update_book->set_length(length);
                    }
                }

                else if (lower(field_to_update) == "narrator") {
                    shared_ptr<Audio_Book> audio_book = dynamic_pointer_cast<Audio_Book>(update_book);
                    string narrator = validate_strings("New narrator: ");
                    audio_book->set_narrator(narrator);
                }

                update_book->get_info();
                break;
            }

        }choice = menu();
    }

    if (choice == 5) {
        cout << "Goodbye!" << endl;
        saveShelves(shelves, "../data/BookLog.txt");
    }

}


void loadShelves(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Unable to open file" << endl;
    }
    string header;
    getline(file, header);
    string line;
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string shelf_name, title, author1, genre, ISBN, price, length, narrator;
        getline(ss, shelf_name, ',');
        getline(ss, title, ',');
        getline(ss, author1, ',');

        string author2 = author1.substr(1, author1.size() - 2);
        stringstream s2(author2);
        string name_of_author;
        vector<string> author_names;
        author_names.clear();
        while (getline(s2, name_of_author, '/')) {
            author_names.push_back(name_of_author);
        }

        getline(ss, genre, ',');
        getline(ss, ISBN, ',');
        getline(ss, price, ',');
        double price1 = stod(price); // https://www.geeksforgeeks.org/cpp/cpp-program-for-string-to-double-conversion/
        getline(ss, length, ',');
        int length1 = stoi(length); // https://www.geeksforgeeks.org/cpp/convert-string-to-int-in-cpp/
        getline(ss, narrator, ',');

        int index = find_or_create_shelf(shelves, shelf_name);
        if (narrator == "none") {
            shared_ptr<Book> new_book = make_unique<Book>(title, author_names, genre, ISBN, price1, length1);
            shelves[index].addBook(new_book);
        }

        else {
            shared_ptr<Book> new_book = make_unique<Audio_Book>(title, author_names, genre, ISBN, price1, length1,narrator);
            shelves[index].addBook(new_book);
        }
    }
}

/** function that takes no parameters and displays a list of choices
 * to the user. When the user makes their choice, the choice is returned
 * as an int. */
int menu() {
    int choice;
    bool right = false;
    cout << "1. Add Book to Shelf" << endl;
    cout << "2. Delete Book from Shelf" << endl;
    cout << "3. View Shelf" << endl;
    cout << "4. Update Book on Shelf" << endl;
    cout << "5. Exit" << endl;
    while (right == false) {
        choice = validate_numbers("Enter Choice: ");
        if (choice > 5 || choice < 1) {
            cout << "Number must be from given choices!" << endl;
        }
        else if (choice < 6 && choice > 0) {
            right = true;
            return choice;
        }
    }

}
int find_or_create_shelf(vector<Shelf>& shelves,const string& shelf_name) {
    for (int i = 0; i < shelves.size(); i++) {
        if (lower(shelves[i].getShelfName()) == lower(shelf_name)) {
            return i;
        }
    }

        Shelf new_shelf(shelf_name);
        shelves.push_back(new_shelf);
        return shelves.size()-1;
}

string lower(string word) {

    transform(word.begin(), word.end(), word.begin(),
              [](char c) {
                  return tolower(c);
             });
    return word;
}

unique_ptr<Book> create_book() {
    string title = validate_strings("Enter Book Title: ");

    int num_authors = validate_numbers("How many authors does this book have?");
    string author;
    vector<string> authors;
    for (int i = 0; i < num_authors; i++)
    {
        author = validate_strings("Enter Author Name: ");


        authors.push_back(author);
    }

    string genre = validate_strings("Enter Genre: ");
    string isbn = validate_strings("Enter ISBN: ");

    double price = validate_double("Enter Price: ");

    while (true) {
        int audio = validate_numbers("Is this an audio book? (1 for yes, 2 for no)");
        if (audio == 1) {
            int length = validate_numbers("Enter Length in Minutes (numbers only!): ");

            string narrator = validate_strings("Enter Narrator Name: ");
            return make_unique<Audio_Book>(title, authors, genre, isbn, price, length, narrator);
        }

        else if (audio == 2) {
            int length = validate_numbers("Enter Length in Pages (numbers only!): ");

            return make_unique<Book>(
                            title, authors,genre, isbn, price, length
                        );

        }

        else {
            cout << "Enter 1 or 2!!" << endl;
        }
    }


}

int validate_numbers(const string& prompt) {
    string input;
    int num;
    bool right = false;


    while (!right) {
        cout << prompt;
        getline(cin, input);
        stringstream ss(input);
        string leftover;


        if (input.empty() || isspace(input[0])) {
            ss.clear();
            cout << "No input. Enter a single number: ";

        }
        else if (ss >> num && !(ss >> leftover)) {
            right = true;
            return num;
        }
    }

}

string validate_strings(const string& prompt) {
    string input;

    bool right = false;
    string word;
    int count = 0;
    cout << prompt;
    getline(cin, input);
    stringstream ss(input);
    while (!right) {
        while (ss >> word) {
            count++;
        }

        if (input.length() == 1) {
            right = true;
            return input;
        }
        if (count < 1) {
            cout << "Invalid input. Enter a single sentence: ";
        }
        else {
            right = true;
            return input;
        }

    }

}

double validate_double(const string& prompt) {
    string input;
    double num;
    bool right = false;


    while (!right) {
        cout << prompt;
        getline(cin, input);
        stringstream ss(input);
        string leftover;
        ss >> num;


        if (input.empty() || isspace(input[0])) {
            ss.clear();
            cout << "No input. Enter a single number: ";
            continue;

        }
        else if (ss.fail()) {
            ss.clear();
            cout << "Invalid input. Enter a single number: ";
        }
        else if (ss >> leftover) {
            cout << "Invalid input. Enter a single float: ";
        }

        else {
            right = true;
            return num;
        }
    }

}

void saveShelves(vector<Shelf>& shelves, string filename)
{
    ofstream file(filename);
    string list_author;

    if (file.is_open())
    {

        file << "shelf, " << "title, " << "authors, " << "Genre, " << "ISBN, " << "price, " << "length, " << "narrator3"<< endl;
        for (Shelf s : shelves)
        {
            for (shared_ptr<Book> b : s.getBooks())
            {
                string title = b->get_title();
                vector<string> authors;
                authors.clear();
                list_author.clear();
                authors = b->get_authors();
                string slash = "/";
                for (int num = 0; num < authors.size(); num++) {
                    list_author += authors[num] += slash;
                }
                string genre = b->get_genre();
                string isbn = b->get_ISBN();
                double price = b->get_retail_price();
                string shelf = s.getShelfName();
                if (shared_ptr<Audio_Book> audio_book = dynamic_pointer_cast<Audio_Book>(b))
                {
                    int length = audio_book->get_length();
                    string narrator = audio_book->get_narrator();
                    file << shelf << ',' << title << ',' << "{" << list_author << "}" <<  ","  << genre << ',' <<isbn << ',' << price <<
                       ',' << length << ',' << narrator << endl;
                }
                else
                {
                    int length = b->get_length();
                    string narrator = "none";
                    file << shelf << ',' << title << ',' << "{" << list_author << "}" <<  ","  << genre << ',' << isbn << ',' << price <<
                       ',' << length << ',' << narrator << endl;
                }
            }
        }
    }
    else if (!file.is_open())
    {
        cout << "cannot open file" << endl;
    }

    file.close();
}