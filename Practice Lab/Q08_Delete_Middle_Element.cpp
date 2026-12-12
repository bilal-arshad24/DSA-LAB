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
    void deleteMiddle() {
        if (isEmpty()) return;
        int mid = t / 2;
        for (int i = mid; i < t; i++) arr[i] = arr[i + 1];
        t--;
    }
};

int main() {
    Stack s;
    s.push(10); s.push(20); s.push(30);
    s.push(40); s.push(50);
    s.deleteMiddle();
    s.display();
}
