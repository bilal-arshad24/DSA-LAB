#include <iostream>
using namespace std;

int findLength(string str, int index)
{

    if (str[index] == '\0')
    {
        return 0;    // Base Case
    }


    return 1 + findLength(str, index + 1);    // Recursive Case
}

bool isPalindrome(string str, int start, int end)
{
    if (start >= end)
    {
        return true;    // Base Case
    }

    if (str[start] != str[end])
    {
        return false;    // Check characters
    }

    return isPalindrome(str, start + 1, end - 1);    // Recursive Case
}

int main()
{
    string str;

    cout << "Enter a string: ";
    cin >> str;

    int size = findLength(str, 0);

    bool result = isPalindrome(str, 0, size - 1);

    if (result == true)
    {
        cout << str << " is a Palindrome." << endl;
    }
    else
    {
        cout << str << " is not a Palindrome." << endl;
    }

    return 0;
}
