#include <iostream>
using namespace std;

class Queue {
    long long arr[1000]{};
    int f, r, count;

public:
    Queue() { f = 0; r = -1; count = 0; }
    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == 1000; }
    int size() const { return count; }

    bool enqueue(long long x) {
        if (isFull()) return false;
        r = (r + 1) % 1000;
        arr[r] = x;
        count++;
        return true;
    }

    long long dequeue() {
        if (isEmpty()) return 0;
        long long x = arr[f];
        f = (f + 1) % 1000;
        count--;
        return x;
    }

    long long front() const {
        if (isEmpty()) return 0;
        return arr[f];
    }

    void display() const {
        for (int i = 0; i < count; i++)
            cout << arr[(f + i) % 1000] << " ";
        cout << endl;
    }

};

class BinaryGenerator {
public:
    void generate(int n) {
        if (n < 1 || n > 1000) return;
        Queue q;
        q.enqueue(1);
        int created = 1;
        for (int i = 0; i < n; i++) {
            long long x = q.dequeue();
            cout << x << " ";
            if (created < n) { q.enqueue(x * 10); created++; }
            if (created < n) { q.enqueue(x * 10 + 1); created++; }
        }
        cout << endl;
    }
};
int main() {
    BinaryGenerator b;
    int n;
    cin >> n;
    b.generate(n);
}
