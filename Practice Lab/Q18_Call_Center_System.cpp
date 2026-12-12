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

class CallCenter {
    Queue calls;
public:
    void incomingCall(int id) {
        if (calls.enqueue(id)) cout << "Incoming Call: " << id << endl;
        else cout << "Queue Full\n";
    }
    void answerCall() {
        if (calls.isEmpty()) cout << "No pending calls\n";
        else cout << "Answering Call: " << calls.dequeue() << endl;
    }
    void pendingCalls() const { calls.display(); }
};
int main() {
    CallCenter c;
    c.incomingCall(101); c.incomingCall(102); c.incomingCall(103);
    c.answerCall(); c.pendingCalls();
}
