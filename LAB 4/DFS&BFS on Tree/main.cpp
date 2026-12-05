#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* left;
    Node* right;
    Node(int data)
    {
        this->data = data;
        this->left = NULL;
        this->right = NULL;
    }
};

class QNode
{
public:
    Node* data;
    QNode* next;
    QNode(Node* data)
    {
        this->data = data;
        this->next = NULL;
    }
};

class Queue
{
    QNode* frontPtr;
    QNode* rearPtr;
public:
    Queue()
    {
        frontPtr = rearPtr = NULL;
    }

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    ~Queue()
    {
        clear();
    }

    bool empty()
    {
        return frontPtr == NULL;
    }

    void enqueue(Node* data)
    {
        QNode* node = new QNode(data);
        if (empty())
        {
            frontPtr = rearPtr = node;
        }
        else
        {
            rearPtr->next = node;
            rearPtr = node;
        }
    }

    void dequeue()
    {
        if (empty())
        {
            cout << "Queue Empty" << endl;
            return;
        }
        QNode* old = frontPtr;
        frontPtr = frontPtr->next;
        if (frontPtr == NULL)
        {
            rearPtr = NULL;
        }
        delete old;
    }

    Node* front()
    {
        if (empty())
        {
            cout << "Queue Empty" << endl;
            return NULL;
        }
        return frontPtr->data;
    }

    int size()
    {
        int n = 0;
        QNode* current = frontPtr;
        while (current != NULL)
        {
            n++;
            current = current->next;
        }
        return n;
    }

    void clear()
    {
        while (!empty())
        {
            dequeue();
        }
    }
};

class Tree
{
    Node* root;

    int maxDepthHelper(Node* node)
    {
        if (node == NULL)
            return 0;

        int leftDepth = maxDepthHelper(node->left);
        int rightDepth = maxDepthHelper(node->right);

        if (leftDepth > rightDepth)
            return leftDepth + 1;
        else
            return rightDepth + 1;
    }

    void deleteTree(Node* node)
    {
        if (node == NULL)
            return;
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    Tree()
    {
        root = NULL;
    }

    ~Tree()
    {
        deleteTree(root);
    }

    void insert(int value)
    {
        Node* node = new Node(value);
        if (root == NULL)
        {
            root = node;
            return;
        }

        Node* oldCurrent = NULL;
        Node* current = root;
        while (current != NULL)
        {
            oldCurrent = current;
            if (value < current->data)
                current = current->left;
            else
                current = current->right;
        }

        if (value < oldCurrent->data)
            oldCurrent->left = node;
        else
            oldCurrent->right = node;
    }

    int maxDepthRecursive()
    {
        return maxDepthHelper(root);
    }

    int maxDepthIterative()
    {
        if (root == NULL)
            return 0;

        Queue q;
        q.enqueue(root);
        int depth = 0;

        while (!q.empty())
        {
            int levelSize = q.size();
            for (int i = 0; i < levelSize; i++)
            {
                Node* current = q.front();
                q.dequeue();

                if (current->left != NULL)
                    q.enqueue(current->left);
                if (current->right != NULL)
                    q.enqueue(current->right);
            }
            depth++;
        }
        return depth;
    }
};

int main()
{
    Tree t;
    t.insert(50);
    t.insert(30);
    t.insert(70);
    t.insert(20);
    t.insert(40);
    t.insert(10);

    cout << "Recursive = " << t.maxDepthRecursive() << endl;
    cout << "Iterative = " << t.maxDepthIterative() << endl;

    Tree empty;
    cout << "Empty tree: " << empty.maxDepthRecursive() << " " << empty.maxDepthIterative() << endl;

    Tree one;
    one.insert(7);
    cout << "One node:   " << one.maxDepthRecursive() << " " << one.maxDepthIterative() << endl;

    Tree line;
    for (int i = 1; i <= 5; i++)
        line.insert(i * 10);
    cout << "Line tree:  " << line.maxDepthRecursive() << " " << line.maxDepthIterative() << endl;

    return 0;
}
