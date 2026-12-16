#ifndef AVLTREE_H
#define AVLTREE_H

#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

//stores books in a self balancing AVL tree
class AVLTree
{
private:
    //creates node for each book
    struct Node
    {
        string title;
        string isbn;
        int height = 1; //stores height of node

        //pointers to left and right children
        Node* left = nullptr;
        Node* right = nullptr;

        //sets up new node with book information
        Node(const string& t, const string& i)
        {
            title = t;
            isbn = i;
        }
    };

    Node* root = nullptr; //points to first node in tree

    //returns height of node
    int height(Node* n) const
    {
        return n ? n->height : 0;
    }

    //calculates balance factor of node
    int balance(Node* n) const
    {
        return n ? height(n->left) - height(n->right) : 0;
    }

    //updates height of node
    void update(Node* n)
    {
        n->height = 1 + max(height(n->left), height(n->right));
    }

    //rotates tree to right
    Node* rotateRight(Node* y)
    {
        Node* x = y->left;
        Node* t = x->right;

        //changes connections between nodes
        x->right = y;
        y->left = t;

        //updates heights after rotation
        update(y);
        update(x);
        return x;
    }

    //rotates tree to left
    Node* rotateLeft(Node* x)
    {
        Node* y = x->right;
        Node* t = y->left;

        //changes connections between nodes
        y->left = x;
        x->right = t;

        //updates heights after rotation
        update(x);
        update(y);
        return y;
    }

    //checks if node needs to be balanced
    Node* rebalance(Node* n)
    {
        if (!n)
            return n;

        update(n); //updates node's height
        int b = balance(n);

        //handles left-heavy tree
        if (b > 1)
        {
            //performs left rotation first if needed
            if (balance(n->left) < 0)
                n->left = rotateLeft(n->left);

            return rotateRight(n);
        }

        //handles right-heavy tree
        if (b < -1)
        {
            //performs right rotation first if needed
            if (balance(n->right) > 0)
                n->right = rotateRight(n->right);

            return rotateLeft(n);
        }
        return n;
    }

    //inserts new book into tree
    Node* insertNode(Node* n, const string& t, const string& i)
    {
        //creates new node when an empty spot is found
        if (!n)
            return new Node(t, i);

        //places book on left if it comes first alphabetically
        if (t < n->title || (t == n->title && i < n->isbn))
            n->left = insertNode(n->left, t, i);

        //places book on right if it comes later
        else if (t > n->title || (t == n->title && i > n->isbn))
            n->right = insertNode(n->right, t, i);

        //does not insert duplicate books
        else
            return n;

        //balances tree after inserting
        return rebalance(n);
    }

    //finds smallest node in subtree
    Node* minNode(Node* n) const
    {
        while (n && n->left)
            n = n->left;

        return n;
    }

    //removes book from tree
    Node* removeNode(Node* n, const string& t, const string& i)
    {
        //stops if node does not exist
        if (!n)
            return nullptr;

        //searches left side for book
        if (t < n->title || (t == n->title && i < n->isbn))
        {
            n->left = removeNode(n->left, t, i);
        }

        //searches right side for book
        else if (t > n->title || (t == n->title && i > n->isbn))
        {
            n->right = removeNode(n->right, t, i);
        }
        else
        {
            //handles nodes with zero or one child
            if (!n->left || !n->right)
            {
                Node* child = n->left ? n->left : n->right;
                delete n;//deletes node
                return child;
            }
            Node* successor = minNode(n->right); //finds smallest node on right side

            //copies successor's information into current node
            n->title = successor->title;
            n->isbn = successor->isbn;

            //removes original successor node
            n->right = removeNode(
                n->right,
                successor->title,
                successor->isbn
            );
        }
        return rebalance(n); //balances tree after removing node
    }

    //displays books in alphabetical order
    void printInOrder(Node* n) const
    {
        if (!n)
            return;

        //visits left side first
        printInOrder(n->left);

        //displays current book
        cout << n->title << " | ISBN: " << n->isbn << "\n";

        //visits right side
        printInOrder(n->right);
    }

    //deletes all nodes in tree
    void destroy(Node* n)
    {
        if (!n)
            return;

        //deletes left and right subtrees first
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    //constructor
    AVLTree() = default;

    //deletes entire tree when object is destroyed
    ~AVLTree()
    {
        destroy(root);
    }

    //prevents copying tree
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    //adds book to tree
    void insert(const string& t, const string& i)
    {
        root = insertNode(root, t, i);
    }

    //removes book from tree
    void remove(const string& t, const string& i)
    {
        root = removeNode(root, t, i);
    }

    //checks if book title exists in tree
    bool contains(const string& t) const
    {
        Node* n = root;
        //searches through tree for title
        while (n)
        {
            if (t == n->title)
                return true;

            //moves left or right depending on title
            n = t < n->title ? n->left : n->right;
        }
        return false;
    }

    //displays all books in tree
    void display() const
    {
        if (!root)
            cout << "No books indexed.\n";
        else
            printInOrder(root);
    }
};

#endif