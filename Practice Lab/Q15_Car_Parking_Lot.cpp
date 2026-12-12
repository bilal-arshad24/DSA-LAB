#include <iostream>
using namespace std;

class Stack {
    int arr[8]{};
    int t;

public:
    Stack() { t = -1; }
    bool isEmpty() const { return t == -1; }
    bool isFull() const { return t == 7; }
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

class ParkingLot {
    Stack cars;
public:
    void park(int id) {
        if (cars.push(id)) cout << "Parked: " << id << endl;
        else cout << "Parking Full\n";
    }
    void exitCar(int id) {
        Stack temp;
        while (!cars.isEmpty() && cars.top() != id) {
            int x = cars.pop();
            cout << "Moved: " << x << endl;
            temp.push(x);
        }
        if (cars.isEmpty()) cout << "Car not found\n";
        else cout << "Removed: " << cars.pop() << endl;
        while (!temp.isEmpty()) cars.push(temp.pop());
    }
    void display() const { cars.display(); }
};
int main() {
    ParkingLot p;
    p.park(101); p.park(102); p.park(103); p.park(104);
    p.exitCar(102); p.display();
}
