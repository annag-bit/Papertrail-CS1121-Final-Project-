#ifndef BOOK_H
#define BOOK_H

#include <iostream>
#include <string>
using namespace std;

//stores information about a book
struct Book
{
    string isbn;
    string title;
    string author;
    string genre;

    int publicationYear = 0; //year book was published
    bool available = true; //tracks if book can be checked out
    bool reservedHold = false; //tracks if reservation has been placed on book
    string borrowerId;//stores ID of user for reservation

    //displays the book information
    void display() const
    {
        cout << "\nTitle: " << title << "\nAuthor: " << author << "\nISBN: " << isbn;

        //only displays genre if one is provided
        if (!genre.empty())
            cout << "\nGenre: " << genre;

        //only displays year if it is valid
        if (publicationYear > 0)
            cout << "\nYear: " << publicationYear;

        //displays book's status
        cout << "\nStatus: ";

        //shows if book is available
        if (available)
            cout << "Available";

        //shows if book has reservation
        else if (reservedHold)
            cout << "On hold for borrower " << borrowerId;

        //otherwise book is checked out
        else
            cout << "Checked out by borrower " << borrowerId;

        cout << "\n";
    }
};

#endif