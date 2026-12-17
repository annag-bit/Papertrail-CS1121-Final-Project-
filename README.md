Papertrail - Library Management and Book Recommendation System

Papertrail is a C++ library management system, here are a list of some of the features:
-Book Management: Add, remove, search, browse, and explore books in an organized format.
-User Management: Each user has an account. There are reader accounts and librarian accounts, each have different permissions within the program.
-Book Checkout and Returns: Efficiently manages book availibility and allows readers to check books in and out.
-Reservation System: Allows users to reserve a book that is currently checked out by another user. If there are other reservations the user in placed in a line to checkout the book.
-Overdue Book Management: Overdue books do have to be manually inputted by a librarian. Overdue books are prioritized by how many days they have been overdue for.
-Book Recommendations: Recommends new books to users by finding similar genres and authors to a book they already enjoy.
-File Storage: Text files store and save the data.

Data Structures and Algorithms: 
-Hash Table: Stores and search for books
-Queue: Manages book reservations with FIFO order
-Priority Queue: Prioritizes overdue books by their days
-AVL Tree: Organizes books alphabetically
-Graph: Uses BFS and DFS to show relationships between books

Files and Descriptions:
-main.cpp: Main program, menu, and user interaction
-Book.h: Defines book class and associated information
-Borrower.h: Defines borrower class and associated information
-HashTable.h: Implements hash table
-ReservationQueue.h: Implements queue for reservations
-PriorityQueue.h: Implements max heap for prioritizing overdue books
-AVLTree.h: Implements AVL Tree for book organization
-BookGraph.h: Implements book recommendation graph and BFS and DFS
-Library.h: Connects data strutures and library operations
-books.txt: Stores the books and associated information
-users.txt: Stores the users and associated information
-reservations.txt: Stores active reservations

How to compile and run:
1) Ensure you have all the files above along with a C++ compiler
2) Compile the project with this command: g++ -pedantic main.cpp -o Papertrail
3) Run the program with this command: ./Papertrail
4) The text files will automatically load
5) Follow the prompts given from the program

Premade account logins to begin:
The first account listed in a librarian account while the rest are reader accounts

ID          Password
------------------------
L001        admin123
B100        reader123
B101        reader123
B102        reader123
B103        reader123
B104        reader123

