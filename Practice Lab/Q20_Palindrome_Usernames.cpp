#include <iostream>
using namespace std;

class Stack {
    char arr[100]{};
    int t;

public:
    Stack() { t = -1; }
    bool isEmpty() const { return t == -1; }
    bool isFull() const { return t == 99; }
    int size() const { return t + 1; }

    bool push(char x) {
        if (isFull()) return false;
        arr[++t] = x;
        return true;
    }

    char pop() {
        if (isEmpty()) return 0;
        return arr[t--];
    }

    char top() const {
        if (isEmpty()) return 0;
        return arr[t];
    }

    void display() const {
        for (int i = t; i >= 0; i--)
            cout << arr[i] << " ";
        cout << endl;
    }

};

class UsernameChecker {
public:
    bool isPalindrome(const char name[]) {
        Stack s;
        for (int i = 0; name[i] != '\0'; i++)
            if (!s.push(name[i])) return false;
        for (int i = 0; name[i] != '\0'; i++)
            if (name[i] != s.pop()) return false;
        return true;
    }
};
int main() {
    UsernameChecker u;
    char name[100];
    cin.getline(name, 100);
    if (u.isPalindrome(name)) cout << "Username is Palindrome\n";
    else cout << "Username is not Palindrome\n";
}
