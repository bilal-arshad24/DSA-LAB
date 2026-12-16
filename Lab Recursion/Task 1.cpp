#include <iostream>
using namespace std;

int arraysum(int arr[], int size) {
	if (size == 0)
	{
		return 0;       //Base case
	}
	return arr[size - 1] + arraysum(arr, size - 1);   // Recursive case
}
int main()
{
	int arr[] = { 10, 20, 30, 40, 50 };
	int size = 5;

	int sum = arraysum(arr, size);

	cout << "Sum of array elements: " << sum << endl;

	return 0;
}