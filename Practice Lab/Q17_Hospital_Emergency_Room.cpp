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

class Hospital {
    PriorityQueue patients;
public:
    void addPatient(int id, int severity) {
        if (!patients.enqueue(id, severity)) cout << "Queue Full\n";
    }
    void treatPatient() {
        if (patients.isEmpty()) { cout << "No patients\n"; return; }
        Request p = patients.dequeue();
        cout << "Treating Patient: " << p.id << " Severity: " << p.priority << endl;
    }
};
int main() {
    Hospital h;
    h.addPatient(101, 2); h.addPatient(102, 5);
    h.addPatient(103, 3); h.addPatient(104, 4);
    h.treatPatient(); h.treatPatient(); h.treatPatient(); h.treatPatient();
}
