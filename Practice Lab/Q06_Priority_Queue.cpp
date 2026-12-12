#include <iostream>
using namespace std;

class PriorityQueue {
    int arr[100]{};
    int count;
public:
    PriorityQueue() { count = 0; }
    bool isEmpty() const { return count == 0; }
    bool enqueue(int x) {
        if (count == 100) return false;
        int i = count - 1;
        while (i >= 0 && arr[i] > x) {
            arr[i + 1] = arr[i];
            i--;
        }
        arr[i + 1] = x;
        count++;
        return true;
    }
    int dequeue() {
        if (isEmpty()) return 0;
        int x = arr[0];
        for (int i = 0; i < count - 1; i++) arr[i] = arr[i + 1];
        count--;
        return x;
    }
    int front() const { return isEmpty() ? 0 : arr[0]; }
    void display() const {
        for (int i = 0; i < count; i++) cout << arr[i] << " ";
        cout << endl;
    }
};
int main() {
    PriorityQueue q;
    q.enqueue(50); q.enqueue(10); q.enqueue(30); q.enqueue(20);
    cout << q.dequeue() << endl;
    q.display();
}
