#include <iostream>
using namespace std;

class Queue {
    char arr[100]{};
    int f, r, count;

public:
    Queue() { f = 0; r = -1; count = 0; }
    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == 100; }
    int size() const { return count; }

    bool enqueue(char x) {
        if (isFull()) return false;
        r = (r + 1) % 100;
        arr[r] = x;
        count++;
        return true;
    }

    char dequeue() {
        if (isEmpty()) return 0;
        char x = arr[f];
        f = (f + 1) % 100;
        count--;
        return x;
    }

    char front() const {
        if (isEmpty()) return 0;
        return arr[f];
    }

    void display() const {
        for (int i = 0; i < count; i++)
            cout << arr[(f + i) % 100] << " ";
        cout << endl;
    }

};

class Stream {
public:
    void firstNonRepeating(const char str[]) {
        Queue q;
        int freq[256] = {0};
        for (int i = 0; str[i] != '\0'; i++) {
            unsigned char ch = str[i];
            freq[ch]++;
            if (freq[ch] == 1 && !q.enqueue(str[i])) return;
            while (!q.isEmpty() && freq[(unsigned char)q.front()] > 1)
                q.dequeue();
            if (q.isEmpty()) cout << "-1 ";
            else cout << q.front() << " ";
        }
        cout << endl;
    }
};
int main() {
    Stream s;
    char str[100];
    cin.getline(str, 100);
    s.firstNonRepeating(str);
}
