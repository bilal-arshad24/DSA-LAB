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
    void removeDuplicates() {
        Node* current = head;
        while (current != nullptr) {
            Node* p = current;
            while (p->next != nullptr) {
                if (p->next->data == current->data) {
                    Node* temp = p->next;
                    p->next = temp->next;
                    if (temp == tail) tail = p;
                    delete temp;
                }
                else p = p->next;
            }
            current = current->next;
        }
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
    list.insertAtTail(10); list.insertAtTail(20);
    list.insertAtTail(10); list.insertAtTail(30);
    list.removeDuplicates();
    list.display();
}
