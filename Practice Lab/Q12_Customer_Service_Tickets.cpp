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

class CustomerService {
    Queue tickets;
    int nextToken;
public:
    CustomerService() { nextToken = 1; }
    void issueTicket() {
        if (tickets.enqueue(nextToken)) {
            cout << "Issued Token: " << nextToken << endl;
            nextToken++;
        }
    }
    void serveCustomer() {
        if (tickets.isEmpty()) cout << "No customers\n";
        else cout << "Serving Token: " << tickets.dequeue() << endl;
    }
    void display() const { tickets.display(); }
};
int main() {
    CustomerService s;
    s.issueTicket(); s.issueTicket(); s.issueTicket();
    s.serveCustomer(); s.display();
}
