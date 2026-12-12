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

class Queue {
    Stack s1, s2;
    void transfer() {
        if (s2.isEmpty())
            while (!s1.isEmpty()) s2.push(s1.pop());
    }
public:
    bool isEmpty() const { return s1.isEmpty() && s2.isEmpty(); }
    int size() const { return s1.size() + s2.size(); }
    bool enqueue(int x) {
        if (size() == 100) return false;
        return s1.push(x);
    }
    int dequeue() { transfer(); return s2.pop(); }
    int front() { transfer(); return s2.top(); }
};
int main() {
    Queue q;
    q.enqueue(10); q.enqueue(20); q.enqueue(30);
    cout << q.dequeue() << endl;
    q.enqueue(40);
    while (!q.isEmpty()) cout << q.dequeue() << " ";
    cout << endl;
}
