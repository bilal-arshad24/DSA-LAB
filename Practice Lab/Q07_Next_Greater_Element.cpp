#include <iostream>
using namespace std;

class Stack {
    int arr[100]{};
    int t;

public:
    Stack() { t = -1; }
    bool isEmpty() const { return t == -1; }
    bool isFull() const { return t == 99; }
    int size() const { return t + 1; }

    bool push(int x) {
        if (isFull()) return false;
        arr[++t] = x;
        return true;
    }

    int pop() {
        if (isEmpty()) return 0;
        return arr[t--];
    }

    int top() const {
        if (isEmpty()) return 0;
        return arr[t];
    }

    void display() const {
        for (int i = t; i >= 0; i--)
            cout << arr[i] << " ";
        cout << endl;
    }

};

class NextGreater {
public:
    void find(const int arr[], int n) {
        if (n < 0 || n > 100) return;
        Stack s;
        int result[100];
        for (int i = n - 1; i >= 0; i--) {
            while (!s.isEmpty() && s.top() <= arr[i]) s.pop();
            if (s.isEmpty()) result[i] = -1;
            else result[i] = s.top();
            s.push(arr[i]);
        }
        for (int i = 0; i < n; i++)
            cout << arr[i] << " -> " << result[i] << endl;
    }
};
int main() {
    int arr[5] = {4, 5, 2, 10, 8};
    NextGreater n;
    n.find(arr, 5);
}
