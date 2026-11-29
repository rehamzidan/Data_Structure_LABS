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

class Stack
{
    Node * head;
public:
    Stack()
    {
        head = NULL;
    }

    Stack (const Stack& s)
    {
        head = NULL;
        Stack buckup;
        Node* current = s.head;
        while (current != NULL)
        {
            buckup.push(current->data);
            current = current->next;
        }

        int value;
        while (buckup.pop(value))
            push(value);
    }

    Stack& operator=(const Stack& s)
    {
        if (this == &s)
            return *this;
        clear();

        Stack buckup;
        Node* current = s.head;
        while (current != NULL)
        {
            buckup.push(current->data);
            current = current->next;
        }

        int value;
        while(buckup.pop(value))
            push(value);

        return *this;
    }


    ~Stack()
    {
       clear();
    }

    void push(int data)
    {
        Node* node = new Node(data);
        node->next = head;
        head = node;
    }
    bool pop(int& value)
    {
        if (head == NULL)
            return false;
        value = head->data;
        Node* old = head;
        head = head->next;
        delete old;
        return true;
    }

    void clear()
    {
        int value;
        while (pop(value))
        {

        }
    }

    void display()
    {
        Node* current = head;
        if (current == NULL)
        {
            cout << "Stack is Empty" << endl;
            return;
        }
        while(current != NULL)
        {
            cout << current->data << "\t";
            current = current->next;
        }
        cout << endl;
    }
};


int main()
{
   Stack S1;
   S1.push(10);
   S1.push(20);
   S1.push(30);
   S1.push(40);
   S1.push(50);
   S1.display();

   Stack S2 = S1;
   S2.push(80);
   S2.display();
   S1.display();

   int v;

   S1.pop(v);
   S1.display();

   S1.clear();
   S1.display();

    return 0;
}
