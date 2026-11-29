#include <iostream>

using namespace std;


class Node
{
public:
    Node* next;
    int data;
    Node(int data)
    {
        this->data = data;
        this->next = NULL;
    }
};

class Queue
{
    Node* frontpt;
    Node* rearpt;

public:
    Queue()
    {
        frontpt = rearpt = NULL;
    }
    bool Empty()
    {
        return frontpt == NULL;
    }

    void enqueue(int data)
    {
        Node* node = new Node(data);
        if (Empty())
        {
            frontpt = rearpt = node;
        }
        else
        {
            rearpt->next = node;
            rearpt = node;
        }
    }

    void dequeue()
    {
        if (Empty())
        {
            cout << "Queue is Empty" << endl;
            return;
        }
        Node* old = frontpt;
        frontpt = frontpt->next;
        if (frontpt == NULL)
        {
            rearpt = NULL;
        }
        delete old;
    }

    int Front ()
    {
        if (Empty())
        {
            cout << "Queue is Empty" << endl;
            return -1;
        }
       return frontpt->data;
    }
    int Back ()
    {
        if (Empty())
        {
            cout << "Queue is Empty" << endl;
            return -1;
        }
       return rearpt->data;
    }

    int Size()
    {
        int n = 0;
        Node* current = frontpt;
        while (current != NULL)
        {
            n++;
            current = current->next;
        }
        return n;
    }

    void clear()
    {
        while (!Empty())
        {
            dequeue();
        }
    }

    ~Queue()
    {
        clear();
    }
    Queue (const Queue& q)
    {
        frontpt = rearpt = NULL;
        Node* current = q.frontpt;
        while (current != NULL)
        {
            enqueue(current->data);
            current = current->next;
        }
    }

    Queue& operator=(const Queue& q)
    {
        if (this == &q)
            return *this;
        clear();

        Node* current = q.frontpt;
        while (current != NULL)
        {
            enqueue(current->data);
            current = current->next;
        }
        return *this;
    }
};

int main()
{
    Queue q;
    q.dequeue();                                    // Queue Empty
    q.Front();                                      // Queue Empty

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    cout << "front = " << q.Front() << endl;
    cout << "back  = " << q.Back() << endl;
    cout << "size  = " << q.Size() << endl;

    q.dequeue();
    cout << "front = " << q.Front() << endl;
    cout << "size  = " << q.Size() << endl;


    Queue q2 = q;
    q2.enqueue(99);
    cout << "q  back = " << q.Back() << endl;
    cout << "q2 back = " << q2.Back() << endl;
    cout << "q  size = " << q.Size() << endl;
    cout << "q2 size = " << q2.Size() << endl;

    Queue q3;
    q3.enqueue(5);
    q3 = q;
    cout << "q3 front = " << q3.Front() << endl;
    cout << "q3 size  = " << q3.Size() << endl;

    q.dequeue();
    q.dequeue();
    q.dequeue();
    q.enqueue(77);
    cout << "front = " << q.Front() << endl;
    cout << "back  = " << q.Back() << endl;


    q2.clear();
    cout << "q2 size = " << q2.Size() << endl;

    return 0;
}
