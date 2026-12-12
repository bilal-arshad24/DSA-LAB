#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};
class Queue {
    Node* head;
    Node* tail;
public:
    Queue() { head = tail = nullptr; }
    bool isEmpty() const { return head == nullptr; }
    void enqueue(int x) {
        Node* p = new Node{x, nullptr};
        if (isEmpty()) head = tail = p;
        else { tail->next = p; tail = p; }
    }
    int dequeue() {
        if (isEmpty()) return 0;
        Node* p = head;
        int x = p->data;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        delete p;
        return x;
    }
    int front() const { return isEmpty() ? 0 : head->data; }
    void display() const {
        for (Node* p = head; p != nullptr; p = p->next)
            cout << p->data << " ";
        cout << endl;
    }
    ~Queue() { while (!isEmpty()) dequeue(); }
};
int main() {
    Queue q;
    q.enqueue(10); q.enqueue(20); q.enqueue(30);
    cout << q.dequeue() << endl;
    q.display();
}
