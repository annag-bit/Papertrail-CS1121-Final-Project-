Papertrail - Library Management and Book Recommendation System

Papertrail is a C++ library management system, here are a list of some of the features:
1) Book Management: Add, remove, search, browse, and explore books in an organized format.
2) User Management: Each user has an account. There are reader accounts and librarian accounts, each have different permissions within the program.
3) Book Checkout and Returns: Efficiently manages book availibility and allows readers to check books in and out.
4) Reservation System: Allows users to reserve a book that is currently checked out by another user. If there are other reservations the user in placed in a line to checkout the book.
5) Overdue Book Management: Overdue books do have to be manually inputted by a librarian. Overdue books are prioritized by how many days they have been overdue for.
6) Book Recommendations: Recommends new books to users by finding similar genres and authors to a book they already enjoy.
7) File Storage: Text files store and save the data.

Data Structures and Algorithms: 
1) Hash Table: Stores and search for books
2) Queue: Manages book reservations with FIFO order
3) Priority Queue: Prioritizes overdue books by their days
4) AVL Tree: Organizes books alphabetically
5) Graph: Uses BFS and DFS to show relationships between books

Files and Descriptions:
1) main.cpp: Main program, menu, and user interaction
2) Book.h: Defines book class and associated information
3) Borrower.h: Defines borrower class and associated information
4) HashTable.h: Implements hash table
5) ReservationQueue.h: Implements queue for reservations
6) PriorityQueue.h: Implements max heap for prioritizing overdue books
7) AVLTree.h: Implements AVL Tree for book organization
8) BookGraph.h: Implements book recommendation graph and BFS and DFS
9) Library.h: Connects data strutures and library operations
10) books.txt: Stores the books and associated information
11) users.txt: Stores the users and associated information
12) reservations.txt: Stores active reservations

How to compile and run:
1) Ensure you have all the files above along with a C++ compiler
2) Compile the project with this command: g++ -pedantic main.cpp -o Papertrail
3) Run the program with this command: ./Papertrail
4) The text files will automatically load
5) Follow the prompts given from the program

Premade account logins to begin:
The first account listed in a librarian account while the rest are reader accounts

    ID          Password
1) L001         admin123
2) B100        reader123
3) B101        reader123
4) B102        reader123
5) B103        reader123
6) B104        reader123

