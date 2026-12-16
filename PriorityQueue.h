#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

//stores information about an overdue book
struct OverdueTask
{
    string isbn;
    string bookTitle;
    int daysOverdue = 0;
};

//manages overdue books using priority queue
class OverduePriorityQueue
{
private:
    vector<OverdueTask> heap;//stores tasks in heap

    //moves a new item up to the correct position
    void siftUp(size_t i)
    {
        while (i > 0)
        {
            size_t p = (i - 1) / 2; //finds parent of current item

            //stops if parent has a higher priority
            if (heap[p].daysOverdue >= heap[i].daysOverdue)
                break;

            swap(heap[p], heap[i]); //swaps item with its parent
            i = p;
        }
    }

    //moves an item down to correct position
    void siftDown(size_t i)
    {
        while (true)
        {
            //finds left and right children
            size_t left = 2 * i + 1;
            size_t right = 2 * i + 2;
            size_t largest = i;

            //checks if left child has higher priority
            if (left < heap.size() &&
                heap[left].daysOverdue > heap[largest].daysOverdue)
            {
                largest = left;
            }

            //checks if right child has higher priority
            if (right < heap.size() &&
                heap[right].daysOverdue > heap[largest].daysOverdue)
            {
                largest = right;
            }

            //stops if current item is already in right place
            if (largest == i)
                break;

            swap(heap[i], heap[largest]); //swaps item with child that has highest priority
            i = largest;
        }
    }

public:
    //adds a new overdue task to the queue
    void push(const OverdueTask& task)
    {
        heap.push_back(task);
        siftUp(heap.size() - 1); //moves new item into correct position
    }

    //removes highest priority task
    bool pop(OverdueTask& out)
    {
        //checks if heap is empty
        if (heap.empty())
            return false;

        out = heap[0]; //saves highest priority task

        //removes only item if there is just one
        if (heap.size() == 1)
        {
            heap.pop_back();
            return true;
        }

        heap[0] = heap.back(); //moves last item to front
        heap.pop_back(); //removes last position
        siftDown(0); //moves new front item into correct position
        return true;
    }

    //returns highest priority task without removing it
    const OverdueTask* peek() const
    {
        return heap.empty() ? nullptr : &heap[0];
    }

    //checks if queue is empty
    bool isEmpty() const
    {
        return heap.empty();
    }

    //returns number of tasks
    size_t size() const
    {
        return heap.size();
    }

    //displays all overdue tasks from highest to lowest priority
    void display() const
    {
        //checks if there are no overdue tasks
        if (heap.empty())
        {
            cout << "No overdue tasks.\n";
            return;
        }

        vector<OverdueTask> copy = heap; //makes copy so original heap is not changed

        //goes through all tasks
        while (!copy.empty())
        {
            size_t best = 0;

            //finds task with most days overdue
            for (size_t i = 1; i < copy.size(); ++i)
            {
                if (copy[i].daysOverdue > copy[best].daysOverdue)
                    best = i;
            }

            //displays task information
            cout << copy[best].bookTitle << " (" << copy[best].isbn << ") - " << copy[best].daysOverdue << " days overdue\n";

            copy.erase(copy.begin() + static_cast<long>(best)); //removes displayed task from copy
        }
    }
};

#endif