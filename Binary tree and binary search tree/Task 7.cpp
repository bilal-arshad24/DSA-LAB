#include <iostream>
using namespace std;

int findLargest(int arr[], int n) {
    if (n == 1)
        return arr[0];

    int largest = findLargest(arr, n - 1);

    if (arr[n - 1] > largest)
        return arr[n - 1];

    return largest;
}

bool subsetSum(int arr[], int n, int target) {
    if (target == 0)
        return true;

    if (n == 0 || target < 0)
        return false;
    bool include = subsetSum(
        arr, n - 1, target - arr[n - 1]
    );

    bool exclude = subsetSum(
        arr, n - 1, target
    );

    return include || exclude;
}

int magicNumber(int arr[], int n) {
    if (n < 2)
        return -1;

    int largest = findLargest(arr, n);

    int index = -1;

    for (int i = 0; i < n; i++) {
        if (arr[i] == largest) {
            index = i;
            break;
        }
    }


    int remaining[100];
    int j = 0;

    for (int i = 0; i < n; i++) {
        if (i != index) {
            remaining[j] = arr[i];
            j++;
        }
    }


    if (subsetSum(remaining, j, largest))
        return largest;


    return magicNumber(remaining, j);
}

int main() {
    int arr[] = { 2, 3, 5, 8, 13 };

    int n = 5;

    int result = magicNumber(arr, n);

    cout << "Magic Number: " << result << endl;

    return 0;
}
