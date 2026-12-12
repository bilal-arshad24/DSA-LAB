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

class SpecialStack {
    Stack values, minimum;
public:
    bool isEmpty() const { return values.isEmpty(); }
    void push(int x) {
        if (values.isFull()) return;
        values.push(x);
        if (minimum.isEmpty() || x <= minimum.top()) minimum.push(x);
        else minimum.push(minimum.top());
    }
    void pop() {
        if (!isEmpty()) {
            values.pop();
            minimum.pop();
        }
    }
    int top() const { return values.top(); }
    int getMinimum() const { return minimum.top(); }
};
int main() {
    SpecialStack s;
    s.push(30); s.push(10); s.push(5); s.push(20);
    cout << s.top() << endl;
    cout << s.getMinimum() << endl;
    s.pop(); s.pop();
    cout << s.getMinimum() << endl;
}
