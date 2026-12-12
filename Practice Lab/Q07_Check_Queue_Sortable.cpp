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
    bool canBeSorted() const {
        Queue input = *this;
        Stack s;
        int last = 0;
        bool first = true;
        while (!input.isEmpty()) {
            int x = input.dequeue();
            while (!s.isEmpty() && s.top() < x) {
                int y = s.pop();
                if (!first && y < last) return false;
                last = y;
                first = false;
            }
            s.push(x);
        }
        while (!s.isEmpty()) {
            int y = s.pop();
            if (!first && y < last) return false;
            last = y;
            first = false;
        }
        return true;
    }
};

int main() {
    Queue q;
    q.enqueue(5); q.enqueue(1); q.enqueue(2);
    q.enqueue(4); q.enqueue(3);
    if (q.canBeSorted()) cout << "Queue can be sorted\n";
    else cout << "Queue cannot be sorted\n";
}
