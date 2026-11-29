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

long long factorial(int n)
{
    if (n<0)
    {
        cout << "Factorial of negative number is not defined" << endl;
        return -1;
    }
    Stack s;
    for (int i = n; i>= 1; i--)
    {
        s.push(i);
    }
    int value;
    long long result = 1;
    while (s.pop(value))
    {
        result = result * value;
    }

    return result;
}

int main()
{

    cout << "5! = " << factorial(5) << endl;
    cout << "10! = " << factorial(10) << endl;
    cout << "factorial(-5) = " << factorial(-5) << endl;

    return 0;
}
