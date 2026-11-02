
#include "httplib.h"
#include "nlohmann/json.hpp"
#include "Library.h"
#include "Audio_book.h"

#include <iostream>
#include <memory>
#include <fstream>

#define BOOKLOG_PATH "../data/BookLog.txt"
#define WEBSITE_PATH "../website"

using namespace std;
using json = nlohmann::json;

int main() {

    loadShelves(BOOKLOG_PATH);

    httplib::Server server;

    if (!server.set_mount_point("/", WEBSITE_PATH)) {
        cerr << "Could not find website directory!" << endl;
        return 1;
    }

    server.Get("/api/shelves",
        [](const httplib::Request& req,
           httplib::Response& res) {

            try {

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

                        book_data["price"] =
                            book->get_retail_price();

                        book_data["length"] =
                            book->get_length();

                        book_data["lengthWithUnit"] =
                            book->get_length_with_unit();

                        if (auto audio =
                            dynamic_pointer_cast<Audio_Book>(book)) {

                            book_data["type"] = "audiobook";
                            book_data["narrator"] =
                                audio->get_narrator();

                        }
                        else {

                            book_data["type"] = "physical";
                            book_data["narrator"] = nullptr;

                        }

                        book_data["coverUrl"] = nullptr;
                        book_data["description"] = nullptr;

                        shelf_data["books"].push_back(book_data);
                    }

                    shelf_list.push_back(shelf_data);
                }

                res.status = 200;

                res.set_content(
                    shelf_list.dump(4),
                    "application/json"
                );

            }
            catch (const exception& e) {

                cerr << "API error: " << e.what() << endl;

                res.status = 500;

                res.set_content(
                    R"({"error":"Could not retrieve library"})",
                    "application/json"
                );

            }

        }
    );

    cout << "BookLog server is running!" << endl;
    cout << "Website: http://localhost:8000" << endl;

    if (!server.listen("127.0.0.1", 8000)) {

        cerr << "Failed to start server!" << endl;
        return 1;

    }

    return 0;
}