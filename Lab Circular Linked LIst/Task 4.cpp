
#include <iostream>
using namespace std;

struct Node
{
    int processID;
    int burstTime;
    Node* next;
};

void insertProcess(Node*& head, int id, int burst)
{
    Node* newNode = new Node;

    newNode->processID = id;
    newNode->burstTime = burst;

    if (head == NULL)
    {
        head = newNode;
        newNode->next = head;
    }
    else
    {
        Node* temp = head;

        while (temp->next != head)
        {
            temp = temp->next;
        }

        temp->next = newNode;
        newNode->next = head;
    }

    cout << "Process added successfully.\n";
}

void displayProcesses(Node* head)
{
    if (head == NULL)
    {
        cout << "No process available.\n";
        return;
    }

    Node* temp = head;

    cout << "\nProcess ID\tBurst Time\n";

    do
    {
        cout << temp->processID << "\t\t"
            << temp->burstTime << endl;

        temp = temp->next;

    } while (temp != head);
}

void removeProcess(Node*& head, int id)
{
    if (head == NULL)
    {
        cout << "No process available.\n";
        return;
    }

    Node* temp = head;
    Node* prev = NULL;

    do
    {
        if (temp->processID == id)
        {
            if (temp == head && temp->next == head)
            {
                delete temp;
                head = NULL;
            }
            else if (temp == head)
            {
                Node* last = head;

                while (last->next != head)
                {
                    last = last->next;
                }

                head = head->next;
                last->next = head;

                delete temp;
            }
            else
            {
                prev->next = temp->next;
                delete temp;
            }

            cout << "Process removed successfully.\n";
            return;
        }

        prev = temp;
        temp = temp->next;

    } while (temp != head);

    cout << "Process not found.\n";
}

void executeRoundRobin(Node*& head, int quantum)
{
    if (head == NULL)
    {
        cout << "No process available for execution.\n";
        return;
    }

    if (quantum <= 0)
    {
        cout << "Time quantum must be greater than zero.\n";
        return;
    }

    Node* current = head;
    Node* prev = NULL;

    cout << "\nRound Robin Execution Started\n";

    while (head != NULL)
    {
        cout << "\nExecuting Process: " << current->processID << endl;

        if (current->burstTime > quantum)
        {
            current->burstTime = current->burstTime - quantum;

            cout << "Executed Time: " << quantum << endl;
            cout << "Remaining Burst Time: "
                << current->burstTime << endl;

            prev = current;
            current = current->next;
        }
        else
        {
            cout << "Executed Time: "
                << current->burstTime << endl;

            cout << "Process "
                << current->processID
                << " completed.\n";

            Node* del = current;

            if (current == head && current->next == head)
            {
                delete current;
                head = NULL;
                current = NULL;
            }
            else
            {
                if (current == head)
                {
                    Node* last = head;

                    while (last->next != head)
                    {
                        last = last->next;
                    }

                    head = head->next;
                    last->next = head;

                    current = head;
                    delete del;
                    prev = last;
                }
                else
                {
                    prev->next = current->next;
                    current = current->next;
                    delete del;
                }
            }
        }
    }

    cout << "\nAll processes completed.\n";
}

int main()
{
    Node* head = NULL;

    int choice, id, burst, quantum;

    do
    {
        cout << "\n===== ROUND ROBIN CPU SCHEDULING =====\n";
        cout << "1. Add Process\n";
        cout << "2. Display Processes\n";
        cout << "3. Execute Round Robin\n";
        cout << "4. Remove Process\n";
        cout << "5. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter Process ID: ";
            cin >> id;

            cout << "Enter Burst Time: ";
            cin >> burst;

            if (burst <= 0)
            {
                cout << "Burst time must be greater than zero.\n";
                break;
            }

            insertProcess(head, id, burst);
            break;

        case 2:
            displayProcesses(head);
            break;

        case 3:
            cout << "Enter Time Quantum: ";
            cin >> quantum;

            executeRoundRobin(head, quantum);
            break;

        case 4:
            cout << "Enter Process ID to remove: ";
            cin >> id;

            removeProcess(head, id);
            break;

        case 5:
            cout << "Program ended.\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 5);

    while (head != NULL)
    {
        removeProcess(head, head->processID);
    }

    return 0;
}
