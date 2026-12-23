#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* createCircle(int n) {
    Node* head = nullptr;
    Node* tail = nullptr;

    for (int i = 1; i <= n; i++) {
        Node* newNode = new Node;
        newNode->data = i;
        newNode->next = nullptr;

        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    tail->next = head;
    return head;
}

void displayCircle(Node* head) {
    if (head == nullptr)
        return;

    Node* temp = head;

    do {
        cout << temp->data << " ";
        temp = temp->next;
    } while (temp != head);

    cout << endl;
}

void startGame(int n, int start, int skip) {

    Node* head = createCircle(n);
    Node* current = head;
    Node* previous = nullptr;

    while (current->data != start) {
        previous = current;
        current = current->next;
    }

    if (previous == nullptr) {
        previous = head;

        while (previous->next != head) {
            previous = previous->next;
        }
    }

    cout << "Creating circle: ";
    Node* temp = head;
    do {
        cout << temp->data;
        temp = temp->next;

        if (temp != head)
            cout << " -> ";

    } while (temp != head);
    cout << " -> (back to " << head->data << ")" << endl;
    cout << "--- Game Start ---" << endl;
    int round = 1;
   
    while (current->next != current) {
        cout << "Round " << round << ": Counting... ";
        for (int i = 0; i < skip; i++) {
            cout << current->data << " (skip) -> ";
            previous = current;
            current = current->next;
        }

        cout << current->data;

        cout << " => Person " << current->data<< " is eliminated!" << endl;

        Node* deletedNode = current;

        previous->next = current->next;
        current = current->next;
        if (deletedNode == head) {
            head = current;
        }

        delete deletedNode;

        cout << " Circle now: ";
        displayCircle(head);
        round++;
    }

    cout << "*** GAME OVER ***" << endl;
    cout << "*** SURVIVOR : Person "<< current->data << " ***" << endl;
    delete current;
}

int main() {

    int choice;

    do {
        cout << "============================" << endl;
        cout << " THE JOSEPHUS PROBLEM" << endl;
        cout << "============================" << endl;

        cout << "MENU:" << endl;
        cout << " 1. Start Game" << endl;
        cout << " 2. Exit" << endl;

        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {

            int n, start, skip;

            cout << "Enter total number of people: ";
            cin >> n;

            cout << "Enter starting person number: ";
            cin >> start;

            cout << "Enter how many to skip: ";
            cin >> skip;

            if (n <= 0 || start < 1 || start > n || skip < 0) {
                cout << "Invalid input! Please try again." << endl;
                continue;
            }

            startGame(n, start, skip);
        }
        else if (choice == 2) {
            cout << "Goodbye!" << endl;
        }
        else {
            cout << "Invalid choice! Try again." << endl;
        }

    } while (choice != 2);

    return 0;
}
