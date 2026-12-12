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
    Node* reversePart(Node* p) {
        Node* prev = nullptr;
        while (p != nullptr) {
            Node* next = p->next;
            p->next = prev;
            prev = p;
            p = next;
        }
        return prev;
    }
    bool isPalindrome() {
        if (head == nullptr || head->next == nullptr) return true;
        Node* slow = head;
        Node* fast = head;
        while (fast->next != nullptr && fast->next->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }
        Node* second = reversePart(slow->next);
        Node* a = head;
        Node* b = second;
        bool same = true;
        while (b != nullptr) {
            if (a->data != b->data) same = false;
            a = a->next;
            b = b->next;
        }
        slow->next = reversePart(second);
        return same;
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
    list.insertAtTail(1); list.insertAtTail(2);
    list.insertAtTail(2); list.insertAtTail(1);
    if (list.isPalindrome()) cout << "Palindrome\n";
    else cout << "Not Palindrome\n";
}
