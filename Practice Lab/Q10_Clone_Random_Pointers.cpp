#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* random;
};
class SinglyLinkedList {
    Node* head;
    Node* tail;
    Node* findNode(int position) const {
        if (position < 1) return nullptr;
        Node* p = head;
        for (int i = 1; i < position && p != nullptr; i++) p = p->next;
        return p;
    }
public:
    SinglyLinkedList() { head = tail = nullptr; }
    void insertAtTail(int x) {
        Node* p = new Node{x, nullptr, nullptr};
        if (head == nullptr) head = tail = p;
        else { tail->next = p; tail = p; }
    }
    void setRandom(int from, int to) {
        Node* p = findNode(from);
        if (p != nullptr) p->random = findNode(to);
    }
    void clone(SinglyLinkedList &result) {
        if (this == &result) return;
        result.clear();
        Node* p = head;
        while (p != nullptr) {
            Node* copy = new Node{p->data, p->next, nullptr};
            p->next = copy;
            p = copy->next;
        }
        p = head;
        while (p != nullptr) {
            if (p->random != nullptr) p->next->random = p->random->next;
            p = p->next->next;
        }
        p = head;
        while (p != nullptr) {
            Node* copy = p->next;
            p->next = copy->next;
            copy->next = nullptr;
            if (result.head == nullptr) result.head = result.tail = copy;
            else { result.tail->next = copy; result.tail = copy; }
            p = p->next;
        }
    }
    void display() const {
        for (Node* p = head; p != nullptr; p = p->next) {
            cout << p->data << " Random: ";
            if (p->random != nullptr) cout << p->random->data;
            else cout << "NULL";
            cout << endl;
        }
    }
    void clear() {
        while (head != nullptr) {
            Node* p = head;
            head = head->next;
            delete p;
        }
        tail = nullptr;
    }
    ~SinglyLinkedList() { clear(); }
};
int main() {
    SinglyLinkedList list, copy;
    list.insertAtTail(10); list.insertAtTail(20); list.insertAtTail(30);
    list.setRandom(1, 3); list.setRandom(2, 1); list.setRandom(3, 2);
    list.clone(copy);
    copy.display();
}
