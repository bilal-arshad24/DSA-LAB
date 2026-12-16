
#include <iostream>
using namespace std;

int findMaxIndex(int arr[], int size, int index = 0)
{
    if (index == size - 1)
        return index;

    int maxIndex = findMaxIndex(arr, size, index + 1);

    if (arr[index] > arr[maxIndex])
        return index;

    return maxIndex;
}

bool subsetSum(int arr[], int size, int target)
{
    if (target == 0)
        return true;

    if (size == 0)
        return false;

    if (arr[size - 1] > target)
        return subsetSum(arr, size - 1, target);

    return subsetSum(arr, size - 1, target - arr[size - 1])
        || subsetSum(arr, size - 1, target);
}

int findMagicNumber(int arr[], int size)
{
    if (size < 2)
        return -1;

    int maxIndex = findMaxIndex(arr, size);

    int temp = arr[maxIndex];
    arr[maxIndex] = arr[size - 1];
    arr[size - 1] = temp;

    int largest = arr[size - 1];

    if (subsetSum(arr, size - 1, largest))
        return largest;

    return findMagicNumber(arr, size - 1);
}

int main()
{
    int arr[] = { 2, 3, 5, 8, 13 };
    int size = 5;

    int result = findMagicNumber(arr, size);

    if (result != -1)
        cout << "Magic Number: " << result << endl;
    else
        cout << "No Magic Number Found!" << endl;

    return 0;
}
