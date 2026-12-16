#include <iostream>
using namespace std;

int findMax(int arr[], int size)
{

    if (size == 1)
    {
        return arr[0];    // Base Case
    }
    int max = findMax(arr, size - 1);   // Recursive Case

    if (arr[size - 1] > max)
    {
        return arr[size - 1];
    }                              // Compare last element with maximum
    else
    {
        return max;
    }
}

int main()
{
    int arr[] = { 12, 5, 18, 7, 3 };
    int size = 5;

    int maximum = findMax(arr, size);

    cout << "Maximum element: " << maximum << endl;

    return 0;
}
