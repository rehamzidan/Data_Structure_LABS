#include <iostream>
using namespace std;

class Node
{
public:
    Node* prev;
    Node* next;
    int data;
    Node(int data)
    {
        this->data = data;
        this->next = NULL;
        this->prev = NULL;
    }
};

class LinkedList
{
    Node* head;
    Node* tail;
    int index;
public:
    LinkedList()
    {
        head = tail = NULL;
        index = -1;
    }

    void add(int data)
    {
        Node* node = new Node(data);
        index = index + 1;
        if (head == NULL)
        {
            head = tail = node;
        }
        else
        {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
    }

    void display()
    {
        Node* current = head;
        if (current == NULL)
        {
            cout << "Linked list Empty" << endl;
            return;
        }
        while (current != NULL)
        {
            cout << current->data << "\t";
            current = current->next;
        }
        cout << endl;
    }

    bool searchNodeBydata(int data)
    {
        Node* node = getNodeUsingData(data);
        if (node == NULL)
            return false;
        else
            return true;
    }

    // ---------- 1) InsertAfter ----------
    void InsertAfter(int data, int afterData)
    {
        Node* node = getNodeUsingData(afterData);
        if (node == NULL)
        {
            cout << "Element Not found" << endl;
            return;
        }
        if (node == tail)
        {
            add(data);
            return;
        }
        Node* newNode = new Node(data);
        newNode->next = node->next;
        newNode->prev = node;
        node->next->prev = newNode;
        node->next = newNode;
        index = index + 1;
    }

    // ---------- 2) InsertBefore ----------
    void InsertBefore(int data, int beforeData)
    {
        Node* node = getNodeUsingData(beforeData);
        if (node == NULL)
        {
            cout << "Element Not found" << endl;
            return;
        }
        Node* newNode = new Node(data);
        if (node == head)
        {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        else
        {
            newNode->prev = node->prev;
            newNode->next = node;
            node->prev->next = newNode;
            node->prev = newNode;
        }
        index = index + 1;
    }

    // ---------- 3) GetCount ----------
    int GetCount()
    {
        return index + 1;
    }

    // ---------- 4.a) GetDataByIndex ----------
    int GetDataByIndex(int i)
    {
        if (i < 0 || i > index)
        {
            cout << "Invalid index!" << endl;
            return -1;
        }
        Node* current = head;
        for (int j = 0; j < i; j++)
        {
            current = current->next;
        }
        return current->data;
    }

    // ---------- 4.b) operator[] ----------
    int& operator[](int i)
    {
        if (i < 0 || i > index)
        {
            cout << "Invalid index!" << endl;
            static int dummy = -1;
            return dummy;
        }
        Node* current = head;
        for (int j = 0; j < i; j++)
        {
            current = current->next;
        }
        return current->data;
    }

    void removeNode(int data)
    {
        Node* node = getNodeUsingData(data);
        if (node == NULL)
        {
            cout << "Element Not found to delete" << endl;
            return;
        }
        index = index - 1;
        if (node == head)
        {
            if (tail == node)
            {
                tail = head = NULL;
            }
            else
            {
                head = head->next;
                head->prev = NULL;
            }
        }
        else if (node == tail)
        {
            tail = node->prev;
            tail->next = NULL;
        }
        else
        {
            Node* C = node->next;
            Node* B = node->prev;
            C->prev = B;
            B->next = C;
        }
        delete node;
    }

    ~LinkedList()
    {
        Node* current = head;
        Node* currentold = NULL;
        while (current != NULL)
        {
            currentold = current;
            current = current->next;
            removeNode(currentold->data);
        }
        head = tail = NULL;
    }

private:
    Node* getNodeUsingData(int data)
    {
        Node* current = head;
        while (current != NULL)
        {
            if (current->data == data)
                return current;
            current = current->next;
        }
        return NULL;
    }
};

int main()
{
    LinkedList l;
    l.add(10);
    l.add(20);
    l.add(30);
    l.display();

    l.InsertAfter(25, 20);
    l.display();
    l.InsertAfter(40, 30);
    l.display();

    l.InsertBefore(5, 10);
    l.InsertBefore(15, 20);
    l.display();
    l.InsertAfter(1, 99);

    cout << "Count = " << l.GetCount() << endl;

    cout << l.GetDataByIndex(0) << endl;
    cout << l.GetDataByIndex(1) << endl;
    cout << l.GetDataByIndex(2) << endl;

    cout << l[0] << endl;
    cout << l[6] << endl;

    l[0] = 100;
    l.display();

    cout << l[10] << endl;          // Invalid index!

    l.removeNode(100);              // head
    l.removeNode(40);               // tail
    l.removeNode(20);               // mid
    l.display();
    cout << "Count = " << l.GetCount() << endl;

    return 0;
}
