#ifndef RESERVATIONQUEUE_H
#define RESERVATIONQUEUE_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

//stores information a reservation
struct Reservation
{
    string borrowerId;
    string borrowerName;
};

//manages reservations using queue
class ReservationQueue
{
private:
    //creates node for each reservation
    struct Node
    {
        Reservation data;
        Node* next;

        //new node
        Node(const Reservation& r)
        {
            data = r;
            next = nullptr;
        }
    };

    //keeps track of first and last nodes
    Node* frontNode = nullptr;
    Node* rearNode = nullptr;

    //keeps track number of reservations
    size_t count = 0;

public:
    //constructor
    ReservationQueue() = default;

    //clears queue when object is destroyed
    ~ReservationQueue()
    {
        clear();
    }

    //prevents copying the queue
    ReservationQueue(const ReservationQueue&) = delete;
    ReservationQueue& operator=(const ReservationQueue&) = delete;

    //adds reservation to back of queue
    void enqueue(const Reservation& r)
    {
        Node* n = new Node(r);

        //connects new node to the end of queue
        if (rearNode)
            rearNode->next = n;
        else
            frontNode = n;

        rearNode = n; //updates the last node
        ++count;
    }

    //removes first reservation from queue
    bool dequeue(Reservation& out)
    {
        //checks if queue empty
        if (!frontNode)
            return false;

        Node* old = frontNode; //saves the first node
        out = old->data; //copies reservation data
        frontNode = frontNode->next; //moves front to next node

        //resets rear if queue is now empty
        if (!frontNode)
            rearNode = nullptr;

        //deletes old first node
        delete old;
        --count;
        return true;
    }

    //returns first reservation without removing it
    const Reservation* peek() const
    {
        return frontNode ? &frontNode->data : nullptr;
    }

    //checks if user already has reservation
    bool containsBorrower(const string& id) const
    {
        //goes through each reservation
        for (Node* cur = frontNode; cur; cur = cur->next)
        {
            if (cur->data.borrowerId == id)
                return true;
        }
        return false;
    }

    //checks if queue is empty
    bool isEmpty() const
    {
        return frontNode == nullptr;
    }

    //returns number of reservations
    size_t size() const
    {
        return count;
    }

    //copies all reservations into vector
    vector<Reservation> toVector() const
    {
        vector<Reservation> result;
        result.reserve(count);

        //goes through queue and adds each reservation
        for (Node* cur = frontNode; cur; cur = cur->next)
        {
            result.push_back(cur->data);
        }

        return result;
    }

    //displays all reservations in queue
    void display() const
    {
        //checks if there are no reservations
        if (isEmpty())
        {
            cout << "No reservations.\n";
            return;
        }

        int position = 1;

        //displays each reservation and its position
        for (Node* cur = frontNode; cur; cur = cur->next)
        {
            cout << position++ << ". " << cur->data.borrowerName << " (" << cur->data.borrowerId << ")\n";
        }
    }

    //removes all reservations from queue
    void clear()
    {
        Reservation temp;

        //keeps removing reservations until queue is empty
        while (dequeue(temp))
        {
        }
    }
};

#endif