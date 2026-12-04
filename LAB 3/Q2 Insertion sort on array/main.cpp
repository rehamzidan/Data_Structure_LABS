#include <iostream>
using namespace std;


void insertionSort(int arr[], int Size)
{
    for (int i = 1; i < Size; i++)
    {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void printArray(int arr[], int Size)
{
    for (int i = 0; i < Size; i++)
    {
        cout << arr[i] << "\t";
    }
    cout << endl;
}

int main()
{
    int arr[] = {5, 2, 4, 6, 1, 3};
    int Size = sizeof(arr) / sizeof(arr[0]);

    cout << "Before: ";
    printArray(arr, Size);

    insertionSort(arr, Size);

    cout << "After:  ";
    printArray(arr, Size);

    return 0;
}
