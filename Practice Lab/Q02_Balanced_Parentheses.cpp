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

class ParenthesesChecker {
public:
    bool check(const char str[]) {
        Stack s;
        for (int i = 0; str[i] != '\0'; i++) {
            char ch = str[i];
            if (ch == '(' || ch == '[' || ch == '{') {
                if (!s.push(ch)) return false;
            }
            else if (ch == ')' || ch == ']' || ch == '}') {
                if (s.isEmpty()) return false;
                char x = s.pop();
                if ((ch == ')' && x != '(') ||
                    (ch == ']' && x != '[') ||
                    (ch == '}' && x != '{')) return false;
            }
        }
        return s.isEmpty();
    }
};
int main() {
    ParenthesesChecker p;
    char str[100];
    cin.getline(str, 100);
    if (p.check(str)) cout << "Balanced\n";
    else cout << "Not Balanced\n";
}
