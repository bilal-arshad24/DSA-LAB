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
    bool isEqual(const Queue &other) const {
        if (size() != other.size()) return false;
        Queue a = *this, b = other;
        while (!a.isEmpty())
            if (a.dequeue() != b.dequeue()) return false;
        return true;
    }
};

int main() {
    Queue a, b;
    a.enqueue(10); a.enqueue(20); a.enqueue(30);
    b.enqueue(10); b.enqueue(20); b.enqueue(30);
    if (a.isEqual(b)) cout << "Queues are identical\n";
    else cout << "Queues are not identical\n";
}
