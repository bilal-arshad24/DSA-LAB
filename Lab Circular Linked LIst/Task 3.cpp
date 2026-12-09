
#include <iostream>
#include <string>
using namespace std;

struct Node
{
    int rollNo;
    string name;
    float marks;
    Node* next;
};

void insertBeginning(Node*& head, int roll, string name, float marks)
{
    Node* newNode = new Node;
    newNode->rollNo = roll;
    newNode->name = name;
    newNode->marks = marks;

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

        newNode->next = head;
        temp->next = newNode;
        head = newNode;
    }

    cout << "Student inserted successfully.\n";
}

void insertEnd(Node*& head, int roll, string name, float marks)
{
    Node* newNode = new Node;
    newNode->rollNo = roll;
    newNode->name = name;
    newNode->marks = marks;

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

    cout << "Student inserted successfully.\n";
}

void insertAfter(Node* head, int target, int roll, string name, float marks)
{
    if (head == NULL)
    {
        cout << "List is empty.\n";
        return;
    }

    Node* temp = head;

    do
    {
        if (temp->rollNo == target)
        {
            Node* newNode = new Node;
            newNode->rollNo = roll;
            newNode->name = name;
            newNode->marks = marks;

            newNode->next = temp->next;
            temp->next = newNode;

            cout << "Student inserted successfully.\n";
            return;
        }

        temp = temp->next;

    } while (temp != head);

    cout << "Roll number not found.\n";
}

void deleteStudent(Node*& head, int roll)
{
    if (head == NULL)
    {
        cout << "List is empty.\n";
        return;
    }

    Node* temp = head;
    Node* prev = NULL;

    do
    {
        if (temp->rollNo == roll)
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

            cout << "Student deleted successfully.\n";
            return;
        }

        prev = temp;
        temp = temp->next;

    } while (temp != head);

    cout << "Student not found.\n";
}

void display(Node* head)
{
    if (head == NULL)
    {
        cout << "List is empty.\n";
        return;
    }

    Node* temp = head;

    cout << "\nRoll No\tName\tMarks\n";

    do
    {
        cout << temp->rollNo << "\t"
            << temp->name << "\t"
            << temp->marks << endl;

        temp = temp->next;

    } while (temp != head);
}

void searchStudent(Node* head, int roll)
{
    if (head == NULL)
    {
        cout << "List is empty.\n";
        return;
    }

    Node* temp = head;

    do
    {
        if (temp->rollNo == roll)
        {
            cout << "Student found.\n";
            cout << "Roll No: " << temp->rollNo << endl;
            cout << "Name: " << temp->name << endl;
            cout << "Marks: " << temp->marks << endl;
            return;
        }

        temp = temp->next;

    } while (temp != head);

    cout << "Student not found.\n";
}

void updateStudent(Node* head, int roll)
{
    if (head == NULL)
    {
        cout << "List is empty.\n";
        return;
    }

    Node* temp = head;

    do
    {
        if (temp->rollNo == roll)
        {
            int choice;

            cout << "1. Update Name\n";
            cout << "2. Update Marks\n";
            cout << "Enter choice: ";
            cin >> choice;

            if (choice == 1)
            {
                cout << "Enter new name: ";
                cin >> ws;
                getline(cin, temp->name);
            }
            else if (choice == 2)
            {
                cout << "Enter new marks: ";
                cin >> temp->marks;
            }
            else
            {
                cout << "Invalid choice.\n";
                return;
            }

            cout << "Record updated successfully.\n";
            return;
        }

        temp = temp->next;

    } while (temp != head);

    cout << "Student not found.\n";
}

void statistics(Node* head)
{
    if (head == NULL)
    {
        cout << "List is empty.\n";
        return;
    }

    Node* temp = head;

    float highest = head->marks;
    float lowest = head->marks;
    float total = 0;
    int count = 0;

    do
    {
        if (temp->marks > highest)
            highest = temp->marks;

        if (temp->marks < lowest)
            lowest = temp->marks;

        total = total + temp->marks;
        count++;

        temp = temp->next;

    } while (temp != head);

    cout << "Highest Marks: " << highest << endl;
    cout << "Lowest Marks: " << lowest << endl;
    cout << "Average Marks: " << total / count << endl;
}

int main()
{
    Node* head = NULL;

    int choice, roll, target;
    string name;
    float marks;

    do
    {
        cout << "\n1. Insert at Beginning";
        cout << "\n2. Insert at End";
        cout << "\n3. Insert After Roll Number";
        cout << "\n4. Delete Student";
        cout << "\n5. Display Students";
        cout << "\n6. Search Student";
        cout << "\n7. Update Student";
        cout << "\n8. Calculate Statistics";
        cout << "\n9. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter roll number: ";
            cin >> roll;

            cout << "Enter name: ";
            cin >> ws;
            getline(cin, name);

            cout << "Enter marks: ";
            cin >> marks;

            insertBeginning(head, roll, name, marks);
            break;

        case 2:
            cout << "Enter roll number: ";
            cin >> roll;

            cout << "Enter name: ";
            cin >> ws;
            getline(cin, name);

            cout << "Enter marks: ";
            cin >> marks;

            insertEnd(head, roll, name, marks);
            break;

        case 3:
            cout << "Enter roll number after which to insert: ";
            cin >> target;

            cout << "Enter new roll number: ";
            cin >> roll;

            cout << "Enter name: ";
            cin >> ws;
            getline(cin, name);

            cout << "Enter marks: ";
            cin >> marks;

            insertAfter(head, target, roll, name, marks);
            break;

        case 4:
            cout << "Enter roll number to delete: ";
            cin >> roll;

            deleteStudent(head, roll);
            break;

        case 5:
            display(head);
            break;

        case 6:
            cout << "Enter roll number to search: ";
            cin >> roll;

            searchStudent(head, roll);
            break;

        case 7:
            cout << "Enter roll number to update: ";
            cin >> roll;

            updateStudent(head, roll);
            break;

        case 8:
            statistics(head);
            break;

        case 9:
            cout << "Program ended.\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 9);

    while (head != NULL)
    {
        deleteStudent(head, head->rollNo);
    }

    return 0;
}
