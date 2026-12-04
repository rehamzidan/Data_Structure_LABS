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

    Node* getNodeUsingindex(int i)
    {
        Node* current = head;
        for (int j = 0; j < i; j++)
        {
            current = current->next;
        }
        return current;
    }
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

    ~LinkedList()
    {
        Node* current = head;
        Node* currentold = NULL;
        while (current != NULL)
        {
            currentold = current;
            current = current->next;
            delete currentold;
        }
        head = tail = NULL;
    }

    void bubblesort()
    {

        if (head == NULL)
            return;
        bool swapped;
        Node* last = NULL;
        do{
            swapped = false;
            Node* current = head;
            while (current->next != last)
            {
                if (current->data > current->next->data)
                {
                    int temp = current->data;
                    current->data = current->next->data;
                    current->next->data = temp;
                    swapped = true;
                }
                current = current->next;
            }
            last = current;
        }while (swapped);
    }

    void selectionsort()
    {
        Node* current = head;
        while (current != NULL)
        {
            Node* minNode = current;
            Node* check = current->next;
            while (check != NULL)
            {
                if (check->data < minNode->data)
                {
                    minNode = check;
                }
                check = check->next;
            }
            if (minNode != current)
            {
                int temp = current->data;
                current->data = minNode->data;
                minNode->data = temp;
            }
            current = current->next;
        }
    }

    int binarysearch(int target)
    {
        int first = 0;
        int last = index;
        while (first <= last)
        {
            int mid = first + (last - first)/2;
            Node* midnode = getNodeUsingindex(mid);
            if (midnode->data == target)
            {
                return mid;
            }
            else if (midnode->data < target)
            {
                first = mid + 1;
            }
            else{
                last = mid - 1;
            }
        }
        return -1;
    }
};

int main()
{
     LinkedList l;
    l.add(5);
    l.add(3);
    l.add(8);
    l.add(1);
    l.add(9);
    l.add(2);

    cout << "Before:    ";
    l.display();

    l.bubblesort();
    cout << "Bubble:    ";
    l.display();

    cout << "search 8 -> index " << l.binarysearch(8) << endl;
    cout << "search 5 -> index " << l.binarysearch(5) << endl;
    cout << "search 7 -> index " << l.binarysearch(7) << endl;

    LinkedList l2;
    l2.add(15);
    l2.add(13);
    l2.add(18);
    l2.add(10);
    l2.add(19);
    l2.add(12);

    l2.selectionsort();
    cout << "Selection: ";
    l2.display();
    return 0;
}
