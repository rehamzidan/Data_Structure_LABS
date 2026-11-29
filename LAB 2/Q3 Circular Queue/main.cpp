#include <iostream>

using namespace std;

class CircularQueue
{
    static const int capacity = 5;
    int arr[capacity];
    int FrontIndex;
    int BackIndex;
public:
    CircularQueue()
    {
        FrontIndex = -1;
        BackIndex = -1;
    }

    bool Empty()
    {
        return FrontIndex == -1;
    }

    bool Full()
    {
        return (BackIndex + 1) % capacity == FrontIndex;
    }

    void enqueue(int value)
    {
        if (Full())
        {
            cout << "Queue Full" << endl;
            return;
        }

        if (Empty())
        {
            FrontIndex = 0;
            BackIndex = 0;
        }
        else
        {
            BackIndex = (BackIndex + 1) % capacity;
        }

        arr[BackIndex] = value;
    }

    void dequeue()
    {
        if (Empty())
        {
            cout << "Queue is Empty" << endl;
            return;
        }

        if (FrontIndex == BackIndex)
        {
            FrontIndex = -1;
            BackIndex = -1;
        }
        else
        {
           FrontIndex = (FrontIndex + 1) % capacity;
        }
    }

    int Front()
    {
        if (Empty())
        {
            cout << "Queue is Empty" << endl;
            return -1;
        }
        return arr[FrontIndex];
    }

    int Back()
    {
        if (Empty())
        {
            cout << "Queue is Empty" << endl;
            return -1;
        }
        return arr[BackIndex];
    }

    int Size()
    {
        if (Empty())
            return 0;
        int n = 1;
        int i = FrontIndex;
        while (i != BackIndex)
        {
            n++;
            i = (i + 1) % capacity;
        }
        return n;
    }
};

int main()
{
    CircularQueue q;
    for (int i = 1; i <= 5; i++)
        q.enqueue(i * 10);
    q.enqueue(80);

    cout << "Front = " << q.Front() << endl;
    cout << "Back = " << q.Back() << endl;
    cout << "Size = " << q.Size() << endl;

    q.dequeue();
    q.dequeue();
    q.dequeue();

    q.enqueue(90);

    cout << "Front = " << q.Front() << endl;
    cout << "Back = " << q.Back() << endl;
    cout << "Size = " << q.Size() << endl;


    return 0;
}
