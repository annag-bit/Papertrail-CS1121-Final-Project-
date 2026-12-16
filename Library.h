#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "Borrower.h"
#include "HashTable.h"
#include "ReservationQueue.h"
#include "PriorityQueue.h"
#include "AVLTree.h"
#include "BookGraph.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

//manages library and all of its features
class Library
{
private:
    //stores books and borrowers using hash tables
    HashTable<Book> books;
    HashTable<Borrower> borrowers;

    //stores different data structures used by library
    AVLTree titleIndex;
    OverduePriorityQueue overdueTasks;
    BookGraph recommendationGraph;

    //groups reservation queues by book ISBN
    struct ReservationGroup
    {
        string isbn;
        ReservationQueue queue;
        ReservationGroup* next = nullptr; //points to next reservation group
        //creates new reservation group
        explicit ReservationGroup(const string& i)
        {
            isbn = i;
        }
    };

    ReservationGroup* reservationGroups = nullptr; //points to first reservation group

    //splits line of text into separate fields
    static vector<string> split(const string& line, char delimiter = '|')
    {
        vector<string> fields;
        string field;
        stringstream ss(line);

        //separates text using delimiter
        while (getline(ss, field, delimiter))
            fields.push_back(field);

        //handles an empty field at end of line
        if (!line.empty() && line.back() == delimiter)
            fields.push_back("");

        return fields;
    }

    //changes string to lowercase
    static string lower(string s)
    {
        for (char& c : s)
        {
            c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        }
        return s;
    }

    //finds reservation group using its ISBN
    ReservationGroup* findGroup(const string& isbn) const
    {
        for (ReservationGroup* g = reservationGroups; g; g = g->next)
        {
            if (g->isbn == isbn)
                return g;
        }

        return nullptr;
    }

    //finds reservation group or creates new one
    ReservationGroup* getOrCreateGroup(const string& isbn)
    {
        ReservationGroup* g = findGroup(isbn);

        //returns group if it already exists
        if (g)
            return g;

        g = new ReservationGroup(isbn); //creates new reservation group

        //adds new group to beginning of list
        g->next = reservationGroups;
        reservationGroups = g;
        return g;
    }

    //removes reservation group if its queue is empty
    void removeEmptyGroup(const string& isbn)
    {
        ReservationGroup* cur = reservationGroups;
        ReservationGroup* prev = nullptr;

        //searches through reservation groups
        while (cur)
        {
            //checks if group matches and has no reservations
            if (cur->isbn == isbn && cur->queue.isEmpty())
            {
                //connects previous group to next group
                if (prev)
                    prev->next = cur->next;
                else
                    reservationGroups = cur->next;

                //deletes empty group
                delete cur;

                return;
            }
            prev = cur;
            cur = cur->next;
        }
    }

public:
    //constructor
    Library() = default;

    //deletes all reservation groups when library is destroyed
    ~Library()
    {
        while (reservationGroups)
        {
            //saves next group before deleting current one
            ReservationGroup* next = reservationGroups->next;
            delete reservationGroups;
            reservationGroups = next;
        }
    }

    //prevents copying library
    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    //returns number of books
    size_t bookCount() const
    {
        return books.size();
    }

    //returns number of borrowers
    size_t borrowerCount() const
    {
        return borrowers.size();
    }

    //finds book using its ISBN
    Book* getBook(const string& isbn)
    {
        return books.find(isbn);
    }

    //finds book without allowing changes
    const Book* getBook(const string& isbn) const
    {
        return books.find(isbn);
    }

    //finds a borrower using their ID
    Borrower* getBorrower(const string& id)
    {
        return borrowers.find(id);
    }

    //finds borrower without allowing changes
    const Borrower* getBorrower(const string& id) const
    {
        return borrowers.find(id);
    }

    //loads books from text file
    //ISBN|Title|Author|Genre|Year|Available|BorrowerID|ReservedHold
    bool loadBooksFromFile(const string& filename)
    {
        ifstream in(filename); //opens file
        //checks if file opened successfully
        if (!in)
            return false;

        string line;
        //reads file one line at a time
        while (getline(in, line))
        {
            //skips empty lines and comments
            if (line.empty() || line[0] == '#')
                continue;

            vector<string> f = split(line); //splits line into separate fields

            //skips lines without enough information
            if (f.size() < 3)
                continue;

            Book b;

            //loads basic book information
            b.isbn = f[0];
            b.title = f[1];
            b.author = f[2];

            //loads genre if provided
            if (f.size() > 3)
                b.genre = f[3];

            //loads publication year but also don't crash if not a number or not there
            try
            {
                if (f.size() > 4 && !f[4].empty())
                    b.publicationYear = stoi(f[4]);
            }
            catch (...)
            {}

            //loads book's availability
            if (f.size() > 5)
                b.available = (f[5] != "0");

            //loads borrower's ID
            if (f.size() > 6)
                b.borrowerId = f[6];

            //loads reservation hold status
            if (f.size() > 7)
                b.reservedHold = (f[7] == "1");

            //clears borrower information if book is available
            if (b.available)
            {
                b.borrowerId = "";
                b.reservedHold = false;
            }

            //adds book if its ISBN is not already in hash table
            if (books.insert(b.isbn, b))
            {
                //adds book to AVL tree
                titleIndex.insert(b.title, b.isbn);
            }
        }

        return true;
    }

    //loads user accounts from text file
    //ID|Name|Email|Role|Password
    bool loadBorrowersFromFile(const string& filename)
    {
        ifstream in(filename); //opens file
        if (!in)
            return false;

        string line;

        //reads file one line at a time
        while (getline(in, line))
        {
            if (line.empty() || line[0] == '#')
                continue;

            vector<string> f = split(line);

            if (f.size() < 3)
                continue;

            Borrower b;

            //loads borrower's information
            b.id = f[0];
            b.name = f[1];
            b.email = f[2];

            //loads role if one is provided
            if (f.size() > 3 && !f[3].empty())
                b.role = lower(f[3]);

            //loads password
            if (f.size() > 4)
                b.password = f[4];

            //makes sure role is either librarian or reader
            if (b.role != "librarian")
                b.role = "reader";

            //adds borrower to hash table
            borrowers.insert(b.id, b);
        }
        return true;
    }

    //loads reservations in order they appear in file
    bool loadReservationsFromFile(const string& filename)
    {
        ifstream in(filename); //opens file
        if (!in)
            return false;

        string line;

        //reads file one line at a time
        while (getline(in, line))
        {
            if (line.empty() || line[0] == '#')
                continue;

            vector<string> f = split(line);
            if (f.size() < 2)
                continue;

            //finds book and borrower
            Book* b = books.find(f[0]);
            Borrower* user = borrowers.find(f[1]);

            //skips reservation if book or borrower does not exist
            if (!b || !user)
                continue;

            //adds borrower to book's reservation queue
            getOrCreateGroup(f[0])->queue.enqueue(
                { user->id, user->name }
            );
        }
        return true;
    }

    //saves all books to text file
    bool saveBooksToFile(const string& filename) const
    {
        ofstream out(filename);
        if (!out)
            return false;

        out << "# ISBN|Title|Author|Genre|Year|Available(1/0)|BorrowerID|ReservedHold(1/0)\n"; //writes file format at top

        //goes through all books in library
        for (const Book& b : books.getAll())
        {
            //writes each book's information to file
            out << b.isbn << '|' << b.title << '|' << b.author << '|' << b.genre << '|' << b.publicationYear << '|' << (b.available ? 1 : 0) << '|' << b.borrowerId << '|' << (b.reservedHold ? 1 : 0) << '\n';
        }
        return true;
    }

    //saves all borrowers to text file
    bool saveBorrowersToFile(const string& filename) const
    {
        ofstream out(filename);
        if (!out)
            return false;

        out << "# ID|Name|Email|Role|Password (demo project only)\n"; //writes file format at top
        //goes through all borrowers
        for (const Borrower& b : borrowers.getAll())
        {
            //writes each borrower's information
            out << b.id << '|' << b.name << '|' << b.email << '|' << b.role << '|' << b.password << '\n';
        }

        return true;
    }

    //saves all reservations to text file
    bool saveReservationsToFile(const string& filename) const
    {
        ofstream out(filename);
        if (!out)
            return false;

        //writes file format at top
        out << "# ISBN|BorrowerID (queue order, first line is first in line)\n";
        //goes through all reservation groups
        for (ReservationGroup* g = reservationGroups; g; g = g->next)
        {
            vector<Reservation> entries = g->queue.toVector(); //gets reservations in their queue order
            //writes each reservation to file
            for (const Reservation& r : entries)
            {
                out << g->isbn << '|' << r.borrowerId << '\n';
            }
        }
        return true;
    }

    //adds new book to library
    bool addBook(const Book& b)
    {
        //checks if book with this ISBN already exists
        if (books.find(b.isbn))
            return false;

        books.insert(b.isbn, b); //adds book to hash table
        titleIndex.insert(b.title, b.isbn); //adds book to AVL tree
        return true;
    }

    //removes book from library
    bool removeBook(const string& isbn)
    {
        Book* b = books.find(isbn); //finds book using its ISBN
        //cannot remove book that is missing, checked out, or on hold
        if (!b || !b->available || b->reservedHold)
            return false;

        ReservationGroup* g = findGroup(isbn); //finds book's reservation group
        //cannot remove book that has waiting reservations
        if (g && !g->queue.isEmpty())
            return false;

        titleIndex.remove(b->title, b->isbn); //removes book from AVL tree
        books.remove(isbn); //removes book from hash table
        return true;
    }

    //searches for book using its ISBN
    vector<Book> searchByISBN(const string& q) const
    {
        vector<Book> out;
        const Book* b = books.find(q); //looks for ISBN in hash table
        //adds the book to results if found
        if (b)
            out.push_back(*b);

        return out;
    }

    //searches for books using their titles
    vector<Book> searchByTitle(const string& q) const
    {
        vector<Book> out;
        string needle = lower(q); //changes search text to lowercase
        //checks every book in library
        for (const Book& b : books.getAll())
        {
            //adds books whose titles contain search text
            if (lower(b.title).find(needle) != string::npos)
                out.push_back(b);
        }

        //sorts results alphabetically by title
        sort(out.begin(), out.end(),
             [](const Book& a, const Book& b)
             {
                 return lower(a.title) < lower(b.title);
             });

        return out;
    }

    //searches for books using their authors
    vector<Book> searchByAuthor(const string& q) const
    {
        vector<Book> out;
        string needle = lower(q); //changes search text to lowercase
        //checks every book in library
        for (const Book& b : books.getAll())
        {
            //adds books whose authors contain search text
            if (lower(b.author).find(needle) != string::npos)
                out.push_back(b);
        }

        //sorts results alphabetically by author
        sort(out.begin(), out.end(),
             [](const Book& a, const Book& b)
             {
                 return lower(a.author) < lower(b.author);
             });
        return out;
    }

    //displays all books in alphabetical order
    void displayBooksAlphabetically() const
    {
        titleIndex.display();
    }

    //registers new borrower
    bool registerBorrower(const Borrower& b)
    {
        //checks for missing information or an existing ID
        if (b.id.empty() ||
            b.password.empty() ||
            borrowers.find(b.id))
        {
            return false;
        }
        Borrower copy = b; //makes copy of borrower information

        //sets role to reader unless it is librarian
        if (copy.role != "librarian")
            copy.role = "reader";

        borrowers.insert(copy.id, copy); //adds borrower to hash table
        return true;
    }

    //checks user's ID and password
    const Borrower* authenticate(const string& id, const string& password) const
    {
        const Borrower* b = borrowers.find(id); //finds borrower using their ID
        //checks if password matches
        if (b && b->password == password)
            return b;

        return nullptr;
    }

    //displays borrower's information
    void displayBorrower(const string& id) const
    {
        const Borrower* b = borrowers.find(id); //finds borrower using their ID
        //displays borrower if found
        if (b)
            b->display();
        else
            cout << "Borrower not found.\n";
    }

    //checks out book
    bool checkoutBook(const string& isbn, const string& borrowerId)
    {
        Book* b = books.find(isbn); //finds book
        //checks if book and borrower exist
        if (!b || !borrowers.find(borrowerId))
            return false;

        //normal checkout if book is available
        if (b->available)
        {
            //updates book's checkout information
            b->available = false;
            b->borrowerId = borrowerId;
            b->reservedHold = false;
            return true;
        }

        //only person with active hold can check it out
        if (b->reservedHold && b->borrowerId == borrowerId)
        {
            //removes hold when borrower checks out book
            b->reservedHold = false;
            return true;
        }
        return false;
    }

    //returns book and automatically assigns next reservation
    bool returnBook(const string& isbn, const string& borrowerId)
    {
        Book* b = books.find(isbn);
        //checks if book can be returned by this borrower
        if (!b || b->available || b->reservedHold || b->borrowerId != borrowerId)
        {
            return false;
        }

        //marks book as available
        b->available = true;
        b->borrowerId = "";
        ReservationGroup* g = findGroup(isbn); //finds book's reservation group
        Reservation next;
        //checks if someone is waiting for book
        if (g && g->queue.dequeue(next))
        {
            //places book on hold for next borrower
            b->available = false;
            b->reservedHold = true;
            b->borrowerId = next.borrowerId;
            cout << "Book returned. It is now on hold for " << next.borrowerName << " (" << next.borrowerId << ").\n"; //displays who book is being held for
            removeEmptyGroup(isbn); //removes reservation group if queue is empty
        }
        else
        {
            //displays message if nobody is waiting
            cout << "Book returned and is now available.\n";
        }
        return true;
    }

    //adds borrower to reservation queue
    bool reserveBook(const string& isbn, const string& borrowerId)
    {
        //finds book and borrower
        Book* b = books.find(isbn);
        Borrower* user = borrowers.find(borrowerId);

        //checks if book and borrower exist and book is checked out
        if (!b || !user || b->available)
            return false;

        //prevents borrowers from reserving their own checked out book
        if (b->borrowerId == borrowerId)
            return false;

        //finds book's reservation group
        ReservationGroup* g = findGroup(isbn);

        //prevents same borrower from reserving book twice
        if (g && g->queue.containsBorrower(borrowerId))
            return false;

        //adds borrower to end of reservation queue
        getOrCreateGroup(isbn)->queue.enqueue(
            { user->id, user->name }
        );
        return true;
    }

    //displays reservation queue for book
    void displayReservationQueue(const string& isbn) const
    {
        ReservationGroup* g = findGroup(isbn); //finds book's reservation group
        //checks if anyone is waiting
        if (!g)
            cout << "No one is waiting for this book.\n";
        else
            g->queue.display();
    }

    //adds book to overdue priority queue
    void addOverdueTask(const string& isbn, int days)
    {
        const Book* b = books.find(isbn); //finds book using its ISBN
        //checks if book exists
        if (!b)
        {
            cout << "Book not found.\n";
            return;
        }
        //adds overdue book to priority queue
        overdueTasks.push({ isbn, b->title, days });
    }

    //displays all overdue tasks
    void displayOverdueTasks() const
    {
        overdueTasks.display();
    }

    //processes most overdue book first
    void processMostUrgentTask()
    {
        OverdueTask t;
        //removes highest priority task
        if (!overdueTasks.pop(t))
        {
            cout << "No overdue tasks.\n";
        }
        else
        {
            //displays processed task
            cout << "Processed: " << t.bookTitle << " (" << t.isbn << "), " << t.daysOverdue << " days overdue.\n";
        }
    }

    //rebuilds book recommendation graph
    void rebuildRecommendationGraph()
    {
        recommendationGraph.build(books.getAll());
    }

    //finds related books using BFS
    void recommendBFS(const string& isbn) const
    {
        recommendationGraph.recommendBFS(isbn);
    }

    //explores related books using DFS
    void exploreDFS(const string& isbn) const
    {
        recommendationGraph.exploreDFS(isbn);
    }
};

#endif