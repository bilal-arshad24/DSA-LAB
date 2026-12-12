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
    void removeNthFromEnd(int n) {
        if (n <= 0) return;
        Node dummy{0, head};
        Node* fast = &dummy;
        Node* slow = &dummy;
        for (int i = 0; i < n; i++) {
            fast = fast->next;
            if (fast == nullptr) return;
        }
        while (fast->next != nullptr) {
            fast = fast->next;
            slow = slow->next;
        }
        Node* p = slow->next;
        slow->next = p->next;
        if (p == tail) tail = (slow == &dummy ? nullptr : slow);
        delete p;
        head = dummy.next;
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
    list.removeNthFromEnd(2);
    list.display();
}
