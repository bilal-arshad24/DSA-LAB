#include <iostream>
using namespace std;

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
    void merge(SinglyLinkedList &other) {
        if (this == &other) return;
        Node* a = head;
        Node* b = other.head;
        Node dummy{0, nullptr};
        Node* p = &dummy;
        while (a != nullptr && b != nullptr) {
            if (a->data <= b->data) {
                p->next = a;
                a = a->next;
            }
            else {
                p->next = b;
                b = b->next;
            }
            p = p->next;
        }
        if (a != nullptr) p->next = a;
        else p->next = b;
        head = dummy.next;
        tail = head;
        while (tail != nullptr && tail->next != nullptr)
            tail = tail->next;
        other.head = other.tail = nullptr;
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
    SinglyLinkedList a, b;
    a.insertAtTail(10); a.insertAtTail(30);
    b.insertAtTail(20); b.insertAtTail(40);
    a.merge(b);
    a.display();
}
