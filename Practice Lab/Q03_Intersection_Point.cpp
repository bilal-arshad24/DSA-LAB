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
    void attachSharedList(const SinglyLinkedList &other) {
        if (other.head == nullptr) return;
        if (head == nullptr) head = other.head;
        else tail->next = other.head;
        tail = other.tail;
    }
    Node* intersection(const SinglyLinkedList &other) const {
        Node* a = head;
        Node* b = other.head;
        while (a != b) {
            if (a == nullptr) a = other.head;
            else a = a->next;
            if (b == nullptr) b = head;
            else b = b->next;
        }
        return a;
    }
    void detachSharedList(Node* shared) {
        if (shared == nullptr) return;
        if (head == shared) { head = tail = nullptr; return; }
        Node* p = head;
        while (p != nullptr && p->next != shared) p = p->next;
        if (p != nullptr) { p->next = nullptr; tail = p; }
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
    SinglyLinkedList a, b, common;
    a.insertAtTail(10);
    b.insertAtTail(20);
    common.insertAtTail(30); common.insertAtTail(40);
    a.attachSharedList(common);
    b.attachSharedList(common);
    Node* p = a.intersection(b);
    if (p != nullptr) cout << "Intersection: " << p->data << endl;
    else cout << "No intersection\n";
    a.detachSharedList(common.getHead());
    b.detachSharedList(common.getHead());
}
