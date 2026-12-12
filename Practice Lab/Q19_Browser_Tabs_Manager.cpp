#include <iostream>
using namespace std;

struct Node {
    char name[100];
    Node* prev;
    Node* next;
};
class BrowserTabs {
    Node* head;
    Node* tail;
    Node* current;
    Node* findTab(int position) const {
        if (position < 1) return nullptr;
        Node* p = head;
        for (int i = 1; i < position && p != nullptr; i++) p = p->next;
        return p;
    }
    void removeNode(Node* p) {
        if (p == nullptr) return;
        if (p->prev != nullptr) p->prev->next = p->next;
        else head = p->next;
        if (p->next != nullptr) p->next->prev = p->prev;
        else tail = p->prev;
        if (current == p) current = (p->next != nullptr ? p->next : p->prev);
        delete p;
    }
public:
    BrowserTabs() { head = tail = current = nullptr; }
    void openTab(const char* name) {
        Node* p = new Node;
        int i = 0;
        while (i < 99 && name[i] != '\0') { p->name[i] = name[i]; i++; }
        p->name[i] = '\0';
        p->prev = tail;
        p->next = nullptr;
        if (head == nullptr) head = p;
        else tail->next = p;
        tail = current = p;
    }
    void nextTab() {
        if (current != nullptr && current->next != nullptr) {
            current = current->next;
            cout << "Current: " << current->name << endl;
        }
    }
    void previousTab() {
        if (current != nullptr && current->prev != nullptr) {
            current = current->prev;
            cout << "Current: " << current->name << endl;
        }
    }
    void closeTab(int position) { removeNode(findTab(position)); }
    void mergeTabs(int pos1, int pos2) {
        Node* a = findTab(pos1);
        Node* b = findTab(pos2);
        if (a == nullptr || b == nullptr || a == b) return;
        int i = 0, j = 0;
        while (a->name[i] != '\0') i++;
        while (b->name[j] != '\0') j++;
        if (i + j + 1 >= 100) { cout << "Tab name too long\n"; return; }
        a->name[i++] = '+';
        for (int k = 0; k < j; k++) a->name[i++] = b->name[k];
        a->name[i] = '\0';
        removeNode(b);
        current = a;
    }
    void display() const {
        for (Node* p = head; p != nullptr; p = p->next)
            cout << p->name << " <-> ";
        cout << "NULL\n";
    }
    ~BrowserTabs() { while (head != nullptr) removeNode(head); }
};
int main() {
    BrowserTabs b;
    b.openTab("Google"); b.openTab("YouTube"); b.openTab("Facebook");
    b.previousTab(); b.nextTab();
    b.mergeTabs(1, 2); b.closeTab(2); b.display();
}
