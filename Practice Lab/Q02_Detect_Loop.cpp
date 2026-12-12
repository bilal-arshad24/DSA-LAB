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
    void createLoop(int position) {
        Node* p = head;
        for (int i = 1; i < position && p != nullptr; i++)
            p = p->next;
        if (position > 0 && tail != nullptr && p != nullptr)
            tail->next = p;
    }
    bool detectLoop() const {
        Node* slow = head;
        Node* fast = head;
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) return true;
        }
        return false;
    }
    void removeLoop() {
        if (tail != nullptr) tail->next = nullptr;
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
    list.insertAtTail(30); list.insertAtTail(40);
    list.createLoop(2);
    if (list.detectLoop()) cout << "Loop detected\n";
    else cout << "No loop\n";
    list.removeLoop();
}
