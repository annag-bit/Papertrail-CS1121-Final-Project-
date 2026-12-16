#include "Library.h"

#include <limits>
#include <string>
using namespace std;
const string BOOK_FILE = "books.txt";
const string USER_FILE = "users.txt";
const string RESERVATION_FILE = "reservations.txt";

//clears an input error and removes anything left in input line
void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

//displays question and gets full line of text from user
string getLine(const string& prompt)
{
    cout << prompt;
    string value;
    getline(cin, value);
    return value;
}

//gets an integer from user and keeps asking until a valid number is entered
int getInt(const string& prompt)
{
    while (true)
    {
        cout << prompt;
        int value;
        //check whether valid integer
        if (cin >> value)
        {
            clearInput();
            return value;
        }
        cout << "Please enter a valid number.\n"; //display error if input was not a number
        clearInput();
    }
}

//pauses program until user presses Enter
void pauseScreen()
{
    cout << "\nPress Enter to continue...";
    cin.get();
}

//displays multiple book search results
void showBookResults(const vector<Book>& results)
{
    //check whether search returned any books
    if (results.empty())
    {
        cout << "\nNo matching books were found.\n";
        return;
    }
    cout << "\nFound " << results.size() << " book(s):\n"; //display how many matching books were found

    //loop through and display every book in results
    for (size_t i = 0; i < results.size(); ++i)
    {
        cout << "\n[" << i + 1 << "] ";
        results[i].display();
    }
}

//allow users to select a book using ISBN, title, or author
string chooseISBN(Library& library)
{
    //ask user how they want to search for a book
    cout << "\nFind a book by:" << "\n1. ISBN" << "\n2. Title" << "\n3. Author" << "\n0. Cancel\n";
    int choice = getInt("Choice: ");
    string query;
    vector<Book> results; //vector used to store books that match search

    //return an empty string if user cancels
    if (choice == 0)
        return "";

    //search for a book using its ISBN
    if (choice == 1)
    {
        query = getLine("Enter ISBN: ");
        results = library.searchByISBN(query);
    }
    //search for book using its title
    else if (choice == 2)
    {
        query = getLine("Enter all or part of the title: ");
        results = library.searchByTitle(query);
    }
    //search for book using its author's name
    else if (choice == 3)
    {
        query = getLine("Enter all or part of the author's name: ");
        results = library.searchByAuthor(query);
    }
    else
    {
        cout << "Invalid choice.\n";
        return "";
    }

    showBookResults(results); //display all books that matched search

    //if no books were found, return an empty string
    if (results.empty())
        return "";

    //if only one book was found, return its ISBN automatically
    if (results.size() == 1)
        return results[0].isbn;

    //if multiple books were found, ask the user to choose one
    int selected = getInt("Enter the number of the book you want (0 to cancel): ");

    //make sure selected number is within list
    if (selected < 1 || static_cast<size_t>(selected) > results.size())
    {
        return "";
    }

    //return ISBN of selected book
    return results[static_cast<size_t>(selected - 1)].isbn;
}

//search menu
void searchBooks(Library& library)
{
    //display different ways user can search catalog
    cout << "\nSEARCH CATALOG" << "\n1. ISBN" << "\n2. Title" << "\n3. Author" << "\n0. Back\n";
    int choice = getInt("Choice: ");
    string q;
    vector<Book> results; //store books that match search

    //search using ISBN
    if (choice == 1)
    {
        q = getLine("ISBN: ");
        results = library.searchByISBN(q);
    }
    //search using title or part of title
    else if (choice == 2)
    {
        q = getLine("Title or part of title: ");
        results = library.searchByTitle(q);
    }
    //search using author's name
    else if (choice == 3)
    {
        q = getLine("Author or part of author name: ");
        results = library.searchByAuthor(q);
    }
    else
    {
        return; //return to previous menu for any other choice
    }
    showBookResults(results); //display books that matched search
}

//reader menu
void readerMenu(Library& library, const Borrower& user)
{
    //keep displaying reader menu until user logs out
    while (true)
    {
        cout << "\n********** Papertrail | Reader **********" << "\nSigned in: " << user.name << " (" << user.id << ")"
        << "\n\n1. Search for a book" << "\n2. Browse books alphabetically" << "\n3. Check out a book" << "\n4. Return a book" << "\n5. Reserve an unavailable book" << "\n6. View a book's reservation queue" << "\n7. Get book recommendations" << "\n8. Explore related books" << "\n0. Log out\n";

        int choice = getInt("Select an option: ");
        string isbn; //stores ISBN of book selected by reader

        //run action that matches reader's menu choice
        switch (choice)
        {
            case 1:
                //allow reader to search for books
                searchBooks(library);
                break;
            case 2:
                //display all books in alphabetical order
                library.displayBooksAlphabetically();
                break;
            case 3:
                //let reader find book to check out
                isbn = chooseISBN(library);
                if (!isbn.empty())
                {
                    //try to check out selected book
                    if (library.checkoutBook(isbn, user.id))
                        cout << "Checkout successful!\n";
                    else
                        cout << "Checkout unavailable. The book may be checked out or held for another reader.\n";
                }
                break;
            case 4:
                //let reader find book to return
                isbn = chooseISBN(library);
                if (!isbn.empty())
                {
                    //try to return book 
                    if (!library.returnBook(isbn, user.id))
                    {
                        cout << "Return unsuccessful. Make sure this book is checked out to your account.\n";
                    }
                }
                break;
            case 5:
                //let reader select an unavailable book to reserve
                isbn = chooseISBN(library);
                if (!isbn.empty())
                {
                    //add reader to book's reservation queue
                    if (library.reserveBook(isbn, user.id))
                        cout << "You have been added to the reservation queue.\n";
                    else
                        cout << "Could not reserve this book. It may be available, or you may already be in the queue.\n";
                }
                break;
            case 6:
                //let reader view reservation queue for book
                isbn = chooseISBN(library);
                if (!isbn.empty())
                    library.displayReservationQueue(isbn);
                break;
            case 7:
                //use BFS to recommend related books
                isbn = chooseISBN(library);
                if (!isbn.empty())
                    library.recommendBFS(isbn);
                break;
            case 8:
                //use DFS to explore related books
                isbn = chooseISBN(library);
                if (!isbn.empty())
                    library.exploreDFS(isbn);
                break;
            case 0:
                //leave reader menu and log out
                return;
            default:
                cout << "Please choose a listed option.\n";
        }
        //pause before showing menu again
        pauseScreen();
    }
}

//librarian menu
void librarianMenu(Library& library, const Borrower& user)
{
    //keep displaying librarian menu until librarian logs out
    while (true)
    {
        cout << "\n********** Papertrail | Librarian **********" << "\nSigned in: " << user.name << " (" << user.id << ")"
             //display current number of books and accounts
             << "\nBooks: " << library.bookCount() << " | Accounts: " << library.borrowerCount()
             << "\n\n1. Search for a book" << "\n2. Browse books alphabetically" << "\n3. Add a book" << "\n4. Remove a book" << "\n5. Register a reader account" << "\n6. Look up a borrower" << "\n7. View a reservation queue" << "\n8. Add an overdue task" << "\n9. View overdue tasks" << "\n10. Process most urgent overdue task" << "\n11. Rebuild recommendation graph" << "\n0. Log out\n";

        int choice = getInt("Select an option: ");
        string isbn; //stores ISBN of book

        // Run the action that matches the librarian's menu choice.
        switch (choice)
        {
            case 1:
                //search library catalog
                searchBooks(library);
                break;
            case 2:
                //display all books in alphabetical order
                library.displayBooksAlphabetically();
                break;
            case 3:
            {
                Book b; //create new Book object
                //get information for new book
                b.isbn = getLine("ISBN: ");
                b.title = getLine("Title: ");
                b.author = getLine("Author: ");
                b.genre = getLine("Genre (optional): ");
                b.publicationYear = getInt(
                    "Publication year (0 if unknown): "
                );

                //try to add book to library
                if (library.addBook(b))
                    cout << "Book added.\n";
                else
                    cout << "A book with that ISBN already exists.\n";

                library.rebuildRecommendationGraph(); //update recommendation graph to include new book
                break;
            }
            case 4:
                //let librarian select a book to remove
                isbn = chooseISBN(library);
                if (!isbn.empty())
                {
                    //try to remove selected book
                    if (library.removeBook(isbn))
                        cout << "Book removed.\n";
                    else
                        cout << "Could not remove it. It may be checked out, on hold, or have reservations.\n";

                    //update recommendation graph after removal attempt
                    library.rebuildRecommendationGraph();
                }
                break;
            case 5:
            {
                Borrower b; //create new Borrower object for reader account

                //get new reader's account information
                b.id = getLine("New reader ID: ");
                b.name = getLine("Reader name: ");
                b.email = getLine("Email: ");
                b.role = "reader"; //new accounts created here are assigned reader role
                b.password = getLine("Temporary password: "); //get temporary password for new account

                //try to register new reader
                if (library.registerBorrower(b))
                    cout << "Reader account created.\n";
                else
                    cout << "Could not create account. Check that the ID is unique and password is not blank.\n";

                break;
            }
            case 6:
            {
                string id = getLine("Borrower ID: "); //ask for ID of borrower to look up
                library.displayBorrower(id); //display borrower's account information
                break;
            }
            case 7:
                //let librarian choose book and view its reservation queue
                isbn = chooseISBN(library);
                if (!isbn.empty())
                    library.displayReservationQueue(isbn);

                break;
            case 8:
                isbn = chooseISBN(library); //let librarian choose book with an overdue task
                if (!isbn.empty())
                {
                    int days = getInt("Days overdue: "); //get number of days book is overdue

                    //only add task if number of days is not negative
                    if (days >= 0)
                        library.addOverdueTask(isbn, days);
                    else
                        cout << "Days overdue cannot be negative.\n";
                }
                break;
            case 9:
                //display all current overdue tasks
                library.displayOverdueTasks();
                break;
            case 10:
                //process overdue task with highest priority
                library.processMostUrgentTask();
                break;
            case 11:
                //rebuild graph used to find related book recommendations
                library.rebuildRecommendationGraph();
                cout << "Recommendation graph rebuilt.\n";
                break;
            case 0:
                return; //leave librarian menu and log out
            default:
                cout << "Please choose a listed option.\n";
        }
        pauseScreen(); //pause before displaying menu again
    }
}

int main()
{
    Library library; //create main Library object that manages library's data

    //try to load books from books file
    if (!library.loadBooksFromFile(BOOK_FILE))
    {
        cout << "Could not open " << BOOK_FILE << ". Starting with an empty catalog.\n";
    }

    //try to load borrower accounts from users file
    if (!library.loadBorrowersFromFile(USER_FILE))
    {
        cout << "Could not open " << USER_FILE << ". No accounts were loaded.\n";
    }

    library.loadReservationsFromFile(RESERVATION_FILE); //load saved reservation queues
    library.rebuildRecommendationGraph(); //build recommendation graph using books that were loaded

    // Display the program title and the amount of data that was loaded.
    cout << "\n*----------------------------------------*"
         << "\n              Papertrail"
         << "\n       Library Management System"
         << "\n*----------------------------------------*"
        << "\nLoaded " << library.bookCount() << " books and " << library.borrowerCount() << " accounts.\n";

    //keep showing login screen until user chooses to exit
    while (true)
    {
        cout << "\n1. Log in" << "\n0. Exit\n";
        int choice = getInt("Choice: ");

        //exit login loop if user chooses 0
        if (choice == 0)
            break;

        //only allow login option
        if (choice != 1)
        {
            cout << "Invalid choice.\n";
            continue;
        }
        string id = getLine("User ID: "); //ask user for their account ID and password
        string password = getLine("Password: ");
        const Borrower* account = library.authenticate(id, password); //check entered login information is correct

        //if authentication fails, return to login screen
        if (!account)
        {
            cout << "Login failed. Check your ID and password.\n";
            continue;
        }

        cout << "\nWelcome, " << account->name << "!\n"; //display welcome message after successful login
        Borrower session = *account; //make session copy of logged in account

        //send librarians to librarian menu
        if (session.isLibrarian())
            librarianMenu(library, session);
        //send all other users to reader menu
        else
            readerMenu(library, session);
    }

    bool a = library.saveBooksToFile(BOOK_FILE); //save current book information to books file
    bool b = library.saveBorrowersToFile(USER_FILE); //save current borrower information to users file
    bool c = library.saveReservationsToFile(RESERVATION_FILE); //save current reservation queues to reservations file

    //check whether all three files were saved successfully
    if (a && b && c)
    {
        cout << "\nYour library data has been saved." << "\nGoodbye!\n";
    }
    else
    {
        //warn user if at least one file could not be saved
        cout << "\nWarning: one or more data files could not be saved.\n";
    }
    return 0;
}