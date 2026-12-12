#include <iostream>
using namespace std;

class Stack {
    char arr[100]{};
    int t;

public:
    Stack() { t = -1; }
    bool isEmpty() const { return t == -1; }
    bool isFull() const { return t == 99; }
    int size() const { return t + 1; }

    bool push(char x) {
        if (isFull()) return false;
        arr[++t] = x;
        return true;
    }

    char pop() {
        if (isEmpty()) return 0;
        return arr[t--];
    }

    char top() const {
        if (isEmpty()) return 0;
        return arr[t];
    }

    void display() const {
        for (int i = t; i >= 0; i--)
            cout << arr[i] << " ";
        cout << endl;
    }
    void clear() { t = -1; }
    void displayText() const {
        for (int i = 0; i <= t; i++) cout << arr[i];
        cout << endl;
    }
};

class TextEditor {
    Stack undoStack, redoStack;
public:
    void type(char ch) {
        if (undoStack.push(ch)) redoStack.clear();
    }
    void undo() {
        if (!undoStack.isEmpty()) redoStack.push(undoStack.pop());
    }
    void redo() {
        if (!redoStack.isEmpty()) undoStack.push(redoStack.pop());
    }
    void display() const { undoStack.displayText(); }
};
int main() {
    TextEditor e;
    e.type('A'); e.type('B'); e.type('C');
    e.display(); e.undo(); e.display(); e.undo(); e.display();
    e.redo(); e.display();
}
