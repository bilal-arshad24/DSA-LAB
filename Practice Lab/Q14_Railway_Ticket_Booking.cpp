#include <iostream>
using namespace std;

struct Request {
    int id;
    int priority;
};
class PriorityQueue {
    Request arr[100];
    int count;
public:
    PriorityQueue() { count = 0; }
    bool isEmpty() const { return count == 0; }
    bool enqueue(int id, int priority) {
        if (count == 100) return false;
        int i = count - 1;
        while (i >= 0 && arr[i].priority < priority) {
            arr[i + 1] = arr[i];
            i--;
        }
        arr[i + 1] = Request{id, priority};
        count++;
        return true;
    }
    Request dequeue() {
        if (isEmpty()) return Request{0, 0};
        Request x = arr[0];
        for (int i = 0; i < count - 1; i++) arr[i] = arr[i + 1];
        count--;
        return x;
    }
};

class Railway {
    PriorityQueue requests;
public:
    void book(int id, bool vip) {
        if (!requests.enqueue(id, vip ? 2 : 1)) cout << "Queue Full\n";
    }
    void process() {
        if (requests.isEmpty()) cout << "No requests\n";
        else cout << "Processing Customer: " << requests.dequeue().id << endl;
    }
};
int main() {
    Railway r;
    r.book(101, false); r.book(102, false);
    r.book(103, true); r.book(104, true);
    r.process(); r.process(); r.process(); r.process();
}
