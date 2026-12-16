#ifndef BOOKGRAPH_H
#define BOOKGRAPH_H

#include "Book.h"

#include <iostream>
#include <queue>
#include <vector>
using namespace std;

//creates graph to find related books
class BookGraph
{
private:
    vector<Book> books; //stores all books in graph
    vector<vector<int>> edges; //stores which books are connected to each other

public:
    //builds graph using library catalog
    void build(const vector<Book>& catalog)
    {
        books = catalog;
        edges.assign(books.size(), {}); //creates an empty list of connections for each book

        //compares each book with every other book
        for (size_t i = 0; i < books.size(); ++i)
        {
            for (size_t j = i + 1; j < books.size(); ++j)
            {
                //connects books if they have same author or genre
                if ((!books[i].author.empty() &&
                     books[i].author == books[j].author) ||

                    (!books[i].genre.empty() &&
                     books[i].genre == books[j].genre))
                {
                    //adds a connection between two books
                    edges[i].push_back(static_cast<int>(j));
                    edges[j].push_back(static_cast<int>(i));
                }
            }
        }
    }

    //finds related books using BFS
    void recommendBFS(const string& isbn) const
    {
        int start = -1;
        //finds starting book using its ISBN
        for (size_t i = 0; i < books.size(); ++i)
        {
            if (books[i].isbn == isbn)
            {
                start = static_cast<int>(i);
                break;
            }
        }

        //checks if book was found
        if (start < 0)
        {
            cout << "Book not found in recommendation graph.\n";
            return;
        }

        //tracks which books have already been visited
        vector<bool> visited(books.size(), false);

        //creates queue for BFS
        queue<int> q;

        //marks starting book as visited and adds it to queue
        visited[start] = true;
        q.push(start);
        cout << "Related books:\n";
        bool found = false;

        //continues until queue is empty
        while (!q.empty())
        {
            //gets next book from front of queue
            int v = q.front();
            q.pop();

            //displays book if it is not starting book
            if (v != start)
            {
                cout << "- " << books[v].title << " by " << books[v].author << "\n";
                found = true;
            }

            //checks all books connected to current book
            for (int n : edges[v])
            {
                if (!visited[n])
                {
                    //marks book as visited and adds it to queue
                    visited[n] = true;
                    q.push(n);
                }
            }
        }

        //displays message if no related books were found
        if (!found)
            cout << "No related books found.\n";
    }

    //explores related books using DFS
    void exploreDFS(const string& isbn) const
    {
        int start = -1;
        //finds starting book using its ISBN
        for (size_t i = 0; i < books.size(); ++i)
        {
            if (books[i].isbn == isbn)
            {
                start = static_cast<int>(i);
                break;
            }
        }

        //checks if the book was found
        if (start < 0)
        {
            cout << "Book not found in recommendation graph.\n";
            return;
        }

        //tracks which books have already been visited
        vector<bool> visited(books.size(), false);

        cout << "Related books :\n";
        dfs(start, start, visited); //starts search

        //displays message if starting book has no connections
        if (edges[start].empty())
            cout << "No related books found.\n";
    }

private:
    //recursively explores connected books using DFS
    void dfs(int v, int start, vector<bool>& visited) const
    {
        //marks current book as visited
        visited[v] = true;

        //displays book if it is not starting book
        if (v != start)
        {
            cout << "- " << books[v].title << " by " << books[v].author << "\n";
        }

        //checks all books connected to current book
        for (int n : edges[v])
        {
            if (!visited[n])
                dfs(n, start, visited);
        }
    }
};

#endif