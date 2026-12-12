#include <iostream>
using namespace std;

class Stack {
    const char* arr[100]{};
    int t;

public:
    Stack() { t = -1; }
    bool isEmpty() const { return t == -1; }
    bool isFull() const { return t == 99; }
    int size() const { return t + 1; }

    bool push(const char* x) {
        if (isFull()) return false;
        arr[++t] = x;
        return true;
    }

    const char* pop() {
        if (isEmpty()) return nullptr;
        return arr[t--];
    }

    const char* top() const {
        if (isEmpty()) return nullptr;
        return arr[t];
    }

    void display() const {
        for (int i = t; i >= 0; i--)
            cout << arr[i] << " ";
        cout << endl;
    }

};

class Browser {
    Stack history;
public:
    void visit(const char* page) {
        if (history.push(page)) cout << "Visiting: " << page << endl;
    }
    void back() {
        if (history.size() <= 1) { cout << "No previous page\n"; return; }
        history.pop();
        cout << "Back to: " << history.top() << endl;
    }
    void current() const {
        if (!history.isEmpty()) cout << "Current: " << history.top() << endl;
    }
};
int main() {
    Browser b;
    b.visit("Google"); b.visit("YouTube"); b.visit("Facebook");
    b.back(); b.back(); b.current();
}
