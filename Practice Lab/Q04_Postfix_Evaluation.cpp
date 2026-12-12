#include <iostream>
using namespace std;

class Stack {
    int arr[100]{};
    int t;

public:
    Stack() { t = -1; }
    bool isEmpty() const { return t == -1; }
    bool isFull() const { return t == 99; }
    int size() const { return t + 1; }

    bool push(int x) {
        if (isFull()) return false;
        arr[++t] = x;
        return true;
    }

    int pop() {
        if (isEmpty()) return 0;
        return arr[t--];
    }

    int top() const {
        if (isEmpty()) return 0;
        return arr[t];
    }

    void display() const {
        for (int i = t; i >= 0; i--)
            cout << arr[i] << " ";
        cout << endl;
    }

};

class PostfixEvaluator {
public:
    bool evaluate(const char exp[], int &result) {
        Stack s;
        for (int i = 0; exp[i] != '\0'; i++) {
            char ch = exp[i];
            if (ch == ' ') continue;
            if (ch >= '0' && ch <= '9') {
                if (!s.push(ch - '0')) return false;
            }
            else {
                if (s.size() < 2) return false;
                int b = s.pop(), a = s.pop();
                if (ch == '+') s.push(a + b);
                else if (ch == '-') s.push(a - b);
                else if (ch == '*') s.push(a * b);
                else if (ch == '/' && b != 0) s.push(a / b);
                else return false;
            }
        }
        if (s.size() != 1) return false;
        result = s.pop();
        return true;
    }
};
int main() {
    PostfixEvaluator p;
    char exp[100];
    int result;
    cin.getline(exp, 100);
    if (p.evaluate(exp, result)) cout << result << endl;
    else cout << "Invalid expression\n";
}
