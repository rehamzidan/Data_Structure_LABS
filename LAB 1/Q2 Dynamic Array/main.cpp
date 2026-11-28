#include <iostream>
#include <string>
using namespace std;

template <typename T>
class MyVector
{
    T* data;
    int size;
    int capacity;

    void resize(int newCapacity)
    {
        T* newData = new T[newCapacity];
        for (int i = 0; i < size; i++)
        {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    MyVector()
    {
        capacity = 2;
        size = 0;
        data = new T[capacity];
    }

    ~MyVector()
    {
        delete[] data;
    }

    void push_back(const T& value)
    {
        if (size == capacity)
        {
            resize(capacity * 2);
        }
        data[size] = value;
        size++;
    }

    void pop_back()
    {
        if (size == 0)
        {
            cout << "Vector is empty!" << endl;
            return;
        }
        size--;
    }

    void clear()
    {
        size = 0;
    }

    T& operator[](int index)
    {
        if (index < 0 || index >= size)
        {
            cout << "Invalid index!" << endl;
            static T dummy = T();
            return dummy;
        }
        return data[index];
    }

    void print()
    {
        cout << "[ ";
        for (int i = 0; i < size; i++)
        {
            cout << data[i] << " ";
        }
        cout << "]  size=" << size << "  capacity=" << capacity << endl;
    }
};

// ===== Bonus =====
class Customer
{
public:
    int id;
    string name;
    Customer() : id(0), name("") {}
    Customer(int i, string n) : id(i), name(n) {}
};

ostream& operator<<(ostream& os, const Customer& c)
{
    os << "(" << c.id << ", " << c.name << ")";
    return os;
}

int main()
{
    // ===== int =====
    cout << "===== int =====" << endl;
    MyVector<int> v;
    v.print();
    for (int i = 1; i <= 9; i++)
    {
        v.push_back(i * 10);
        v.print();
    }
    v[0] = 999;
    v.print();
    v.pop_back();
    v.print();
    v.clear();
    v.print();
    cout << v[0] << endl;

    // ===== double (Bonus) =====
    cout << "\n===== double =====" << endl;
    MyVector<double> d;
    d.push_back(1.5);
    d.push_back(2.7);
    d.push_back(3.9);
    d.print();

    // ===== Customer (Bonus) =====
    cout << "\n===== Customer =====" << endl;
    MyVector<Customer> c;
    c.push_back(Customer(1, "Ahmed"));
    c.push_back(Customer(2, "Sara"));
    c.push_back(Customer(3, "Mona"));
    c.print();
    c[1].name = "Laila";
    c.print();

    return 0;
}
