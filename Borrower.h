#ifndef BORROWER_H
#define BORROWER_H

#include <iostream>
#include <string>
using namespace std;

//stores information about a user
struct Borrower
{
    string id;
    string name;
    string email;
    string role = "reader"; //sets the default role to reader
    string password;

    //checks if user is an admin
    bool isLibrarian() const
    {
        return role == "librarian";
    }

    //displays information
    void display() const
    {
        cout << "\nID: " << id
             << "\nName: " << name
             << "\nEmail: " << email
             << "\nRole: " << role << "\n";
    }
};

#endif