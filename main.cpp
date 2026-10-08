//
// Created by Carly Wohlrab on 10/5/26.
//

#include "Audio_book.h"
#include "Book.h"
#include <iostream>

using namespace std;
int menu();

int main() {
    int choice = menu();

    // need to add, update, display, and delete objects from a list
    // have shelves for read books, to be read, favorites (vectors??)

    // declare functions to add vector to shelf, delete from, etc.
    // prompt the user for a shelf name (i.e tbr, read, favorites, etc.)
    // prompt user for action
    // perform action on shelf name
    // track shelves in its own vector or other list
}

/** function that takes no parameters and displays a list of choices
 * to the user. When the user makes their choice, the choice is returned
 * as an int. */
int menu() {
    cout << "1. Add Book to Shelf" << endl;
    cout << "2. Delete Book from Shelf" << endl;
    cout << "3. View Shelf" << endl;
    cout << "4. Update Book on Shelf" << endl;
    cout << "5. Exit" << endl;
    cout << "Enter your choice: ";
    int choice;
    cin >> choice;
}