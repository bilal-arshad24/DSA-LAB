#include <iostream>
using namespace std;

class CircularQueue {
    int arr[5]{};
    int f, r, count;

public:
    CircularQueue() { f = 0; r = -1; count = 0; }
    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == 5; }
    int size() const { return count; }

    bool enqueue(int x) {
        if (isFull()) return false;
        r = (r + 1) % 5;
        arr[r] = x;
        count++;
        return true;
    }

    int dequeue() {
        if (isEmpty()) return 0;
        int x = arr[f];
        f = (f + 1) % 5;
        count--;
        return x;
    }

    int front() const {
        if (isEmpty()) return 0;
        return arr[f];
    }

    void display() const {
        for (int i = 0; i < count; i++)
            cout << arr[(f + i) % 5] << " ";
        cout << endl;
    }

};

int main() {
    CircularQueue q;
    q.enqueue(10); q.enqueue(20); q.enqueue(30);
    q.enqueue(40); q.enqueue(50);
    cout << q.dequeue() << endl;
    cout << q.dequeue() << endl;
    q.enqueue(60); q.enqueue(70);
    q.display();
}
