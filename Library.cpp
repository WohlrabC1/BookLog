
#include "Library.h"
#include "Audio_Book.h"

#include <fstream>
#include <sstream>
#include <memory>
#include <iostream>

using namespace std;

vector<Shelf> shelves;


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

        getline(ss, genre, ",");
        getline(ss, ISBN, ',');
        getline(ss, price, ',');
        double price1 = stod(price); // https://www.geeksforgeeks.org/cpp/cpp-program-for-string-to-double-conversion/
        getline(ss, length, ',');
        int length1 = stoi(length); // https://www.geeksforgeeks.org/cpp/convert-string-to-int-in-cpp/
        getline(ss, narrator, ',');

        int index = find_or_create_shelf(shelves, shelf_name);
        if (narrator == "none") {
            shared_ptr<Book> new_book = make_shared<Book>(title, author_names, genre, ISBN, price1, length1);
            shelves[index].addBook(new_book);
        }

        else {
            shared_ptr<Book> new_book = make_shared<Audio_Book>(title, author_names, genre, ISBN, price1, length1,narrator);
            shelves[index].addBook(new_book);
        }
    }
}

int find_or_create_shelf(vector<Shelf>& shelves,const string& shelf_name) {
    for (int i = 0; i < shelves.size(); i++) {
        if (shelves[i].getShelfName() == shelf_name) {
            return i;
        }
    }

        Shelf new_shelf(shelf_name);
        shelves.push_back(new_shelf);
        return shelves.size()-1;
}

void saveShelves(vector<Shelf>& shelves, string filename)
{
    ofstream file(filename);
    string list_author;

    if (file.is_open())
    {

        file << "shelf, " << "title, " << "authors, "  << "genre, " << "ISBN, " << "price, " << "length, " << "narrator3"<< endl;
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
                    file << shelf << ',' << title << ',' << "{" << list_author << "}" <<  "," << genre << "," << isbn << ',' << price <<
                       ',' << length << ',' << narrator << endl;
                }
                else
                {
                    int length = b->get_length();
                    string narrator = "none";
                    file << shelf << ',' << title << ',' << "{" << list_author << "}" <<  ","<< genre << ","  <<isbn << ',' << price <<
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
