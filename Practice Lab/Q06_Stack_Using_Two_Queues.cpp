#include <iostream>
using namespace std;

class Queue {
    int arr[100]{};
    int f, r, count;

public:
    Queue() { f = 0; r = -1; count = 0; }
    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == 100; }
    int size() const { return count; }

    bool enqueue(int x) {
        if (isFull()) return false;
        r = (r + 1) % 100;
        arr[r] = x;
        count++;
        return true;
    }

    int dequeue() {
        if (isEmpty()) return 0;
        int x = arr[f];
        f = (f + 1) % 100;
        count--;
        return x;
    }

    int front() const {
        if (isEmpty()) return 0;
        return arr[f];
    }

    void display() const {
        for (int i = 0; i < count; i++)
            cout << arr[(f + i) % 100] << " ";
        cout << endl;
    }

};

class Stack {
    Queue q1, q2;
public:
    bool isEmpty() const { return q1.isEmpty(); }
    void push(int x) {
        if (q1.isFull()) return;
        q2.enqueue(x);
        while (!q1.isEmpty()) q2.enqueue(q1.dequeue());
        while (!q2.isEmpty()) q1.enqueue(q2.dequeue());
    }
    int pop() { return q1.dequeue(); }
    int top() const { return q1.front(); }
    void display() const { q1.display(); }
};
int main() {
    Stack s;
    s.push(10); s.push(20); s.push(30);
    cout << s.top() << endl;
    cout << s.pop() << endl;
    s.display();
}
