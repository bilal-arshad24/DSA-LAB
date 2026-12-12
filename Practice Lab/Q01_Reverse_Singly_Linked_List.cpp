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
    void reverse() {
        Node* prev = nullptr;
        Node* current = head;
        tail = head;
        while (current != nullptr) {
            Node* next = current->next;
            current->next = prev;
            prev = current;
            current = next;
        }
        head = prev;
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
    SinglyLinkedList list;
    list.insertAtTail(10); list.insertAtTail(20); list.insertAtTail(30);
    list.reverse();
    list.display();
}
