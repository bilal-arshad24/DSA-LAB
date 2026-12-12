#include <iostream>
using namespace std;

class DigitStack {
    struct StackNode {
        int data;
        StackNode* next;
    };
    StackNode* t;
public:
    DigitStack() { t = nullptr; }
    bool isEmpty() const { return t == nullptr; }
    void push(int x) { t = new StackNode{x, t}; }
    int pop() {
        if (isEmpty()) return 0;
        StackNode* p = t;
        int x = p->data;
        t = t->next;
        delete p;
        return x;
    }
    ~DigitStack() { while (!isEmpty()) pop(); }
};

struct Node {
    int data;
    Node* next;
};

class SinglyLinkedList {
    Node* head;
    Node* tail;

public:
    SinglyLinkedList() { head = tail = nullptr; }
    Node* getHead() const { return head; }
    void insertAtTail(int x) {
        Node* p = new Node{x, nullptr};
        if (head == nullptr) head = tail = p;
        else {
            tail->next = p;
            tail = p;
        }
    }
    void display() const {
        Node* p = head;
        while (p != nullptr) {
            cout << p->data << " -> ";
            p = p->next;
        }
        cout << "NULL\n";
    }
    void insertAtHead(int x) {
        Node* p = new Node{x, head};
        head = p;
        if (tail == nullptr) tail = p;
    }
    void addNumbers(const SinglyLinkedList &other, SinglyLinkedList &result) const {
        DigitStack a, b;
        for (Node* p = head; p != nullptr; p = p->next) a.push(p->data);
        for (Node* p = other.head; p != nullptr; p = p->next) b.push(p->data);
        while (result.head != nullptr) {
            Node* p = result.head;
            result.head = p->next;
            delete p;
        }
        result.tail = nullptr;
        int carry = 0;
        while (!a.isEmpty() || !b.isEmpty() || carry != 0) {
            int sum = a.pop() + b.pop() + carry;
            result.insertAtHead(sum % 10);
            carry = sum / 10;
        }
        if (result.head == nullptr) result.insertAtHead(0);
    }

    ~SinglyLinkedList() {
        while (head != nullptr) {
            Node* p = head;
            head = head->next;
            delete p;
        }
    }
};

int main() {
    SinglyLinkedList a, b, result;
    a.insertAtTail(7); a.insertAtTail(2); a.insertAtTail(4);
    b.insertAtTail(5); b.insertAtTail(6);
    a.addNumbers(b, result);
    result.display();
}
