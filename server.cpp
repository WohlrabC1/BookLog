
#include "httplib.h"
#include "nlohman/json.hpp"
#include "Library.h"
#include "Audio_Book.h"

#include <iostream>
#include<memory>

#define BOOKLOG_PATH "../data/BookLog.txt"
#define WEBSITE_PATH "../website"

using namespace std;
using json = nlohmann::json;

int main() {
    loadShelves(BOOKLOG_PATH)

    httplib::Server server;

    server.set_mount_point("/", WEBSITE_PATH) 
    server.GET("api/shelves", [](const httplib::Request& req, httplib::Response& res)) {
        json shelf_list = json::array();

        for (const Shelf& shelf : shelves) {
            json shelf_data;

            shelf_data["name"] = shelf.getShelfName();

            shelf_data["books"] = json::array();
            for (const auto& book : shelf.getBooks()) {
                json book_data;

                book_data["title"] = book->get_title();
                book_data["authors"] = book->get_authors();
                book_data["genre"] = book->get_genre();
                book_data["isbn"] = book->get_ISBN();
                book_data["price"] = book->get_retail_price();
                book_data["length"] = book->get_length();
                book_data["lengthWithUnit"] = book->get_length_with_unit();

                if (auto audio =
                    dynamic_pointer_cast<Audio_Book>(book)) {

                    book_data["type"] = "audiobook";
                    book_data["narrator"] = audio->get_narrator();
                }
                else {
                    book_data["type"] = "book";
                    book_data["narrator"] = nullptr;
                }

                shelf_data["books"].push_back(book_data);
            }
            shelf_list.push_back(shelf_data);
        }
        res.set_content(
            shelf_list.dump(4), 
            "application/json"
        );
        }

    cout << "Book Server is running!" << endl;
    cout << "Website: http://localhost:8000" << endl;

    server.listen("127.0.0.1", 8000);
    return 0;
};