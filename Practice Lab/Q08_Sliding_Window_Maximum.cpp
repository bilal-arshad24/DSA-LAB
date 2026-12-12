#include <iostream>
using namespace std;

class Deque {
    int arr[100]{};
    int f, count;
public:
    Deque() { f = 0; count = 0; }
    bool isEmpty() const { return count == 0; }
    void pushBack(int x) {
        if (count == 100) return;
        arr[(f + count) % 100] = x;
        count++;
    }
    void popFront() {
        if (isEmpty()) return;
        f = (f + 1) % 100;
        count--;
    }
    void popBack() { if (!isEmpty()) count--; }
    int front() const { return arr[f]; }
    int back() const { return arr[(f + count - 1) % 100]; }
};
class SlidingWindow {
public:
    void maximum(const int arr[], int n, int k) {
        if (k < 1 || k > n || k > 100) return;
        Deque q;
        for (int i = 0; i < n; i++) {
            while (!q.isEmpty() && q.front() <= i - k) q.popFront();
            while (!q.isEmpty() && arr[q.back()] <= arr[i]) q.popBack();
            q.pushBack(i);
            if (i >= k - 1) cout << arr[q.front()] << " ";
        }
        cout << endl;
    }
};
int main() {
    int arr[8] = {1, 3, -1, -3, 5, 3, 6, 7};
    SlidingWindow w;
    w.maximum(arr, 8, 3);
}
