#include <iostream>
using namespace std;

class TwoStacks {
    int arr[10]{};
    int t1, t2;
public:
    TwoStacks() { t1 = -1; t2 = 10; }
    bool isFull() const { return t1 + 1 == t2; }
    bool isEmpty1() const { return t1 == -1; }
    bool isEmpty2() const { return t2 == 10; }
    void push1(int x) {
        if (isFull()) cout << "Overflow\n";
        else arr[++t1] = x;
    }
    void push2(int x) {
        if (isFull()) cout << "Overflow\n";
        else arr[--t2] = x;
    }
    void pop1() {
        if (isEmpty1()) cout << "Underflow\n";
        else t1--;
    }
    void pop2() {
        if (isEmpty2()) cout << "Underflow\n";
        else t2++;
    }
    void display() const {
        cout << "Stack 1: ";
        for (int i = t1; i >= 0; i--) cout << arr[i] << " ";
        cout << "\nStack 2: ";
        for (int i = t2; i < 10; i++) cout << arr[i] << " ";
        cout << endl;
    }
};
int main() {
    TwoStacks s;
    s.push1(10); s.push1(20); s.push1(30);
    s.push2(40); s.push2(50); s.push2(60);
    s.pop1(); s.pop2();
    s.display();
}
