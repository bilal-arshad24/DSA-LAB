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

class Palindrome {
public:
    bool check(const char str[]) {
        Stack s;
        for (int i = 0; str[i] != '\0'; i++)
            if (!s.push(str[i])) return false;
        for (int i = 0; str[i] != '\0'; i++)
            if (str[i] != s.pop()) return false;
        return true;
    }
};
int main() {
    Palindrome p;
    char str[100];
    cin.getline(str, 100);
    if (p.check(str)) cout << "Palindrome\n";
    else cout << "Not Palindrome\n";
}
