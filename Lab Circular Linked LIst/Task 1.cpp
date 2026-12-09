#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* next;
};


void insertAtBeginning(Node*& head, int value)
{
    Node* newNode = new Node;
    newNode->data = value;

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

    cout << "Node inserted at beginning successfully!\n";
}


void insertAtEnd(Node*& head, int value)
{
    Node* newNode = new Node;
    newNode->data = value;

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

    cout << "Node inserted at end successfully!\n";
}

void insertAtPosition(Node*& head, int value, int position)
{
    if (position < 1)
    {
        cout << "Invalid position!\n";
        return;
    }

    if (position == 1)
    {
        insertAtBeginning(head, value);
        return;
    }

    if (head == NULL)
    {
        cout << "Invalid position! List is empty.\n";
        return;
    }

    Node* temp = head;

    for (int i = 1; i < position - 1; i++)
    {
        temp = temp->next;

        if (temp == head)
        {
            cout << "Invalid position!\n";
            return;
        }
    }

    Node* newNode = new Node;
    newNode->data = value;

    newNode->next = temp->next;
    temp->next = newNode;

    cout << "Node inserted at position " << position << " successfully!\n";
}


void display(Node* head)
{
    if (head == NULL)
    {
        cout << "Linked List is empty!\n";
        return;
    }

    Node* temp = head;

    cout << "Circular Linked List: ";

    do
    {
        cout << temp->data << " -> ";
        temp = temp->next;
    } while (temp != head);

    cout << "(Back to Head)\n";
}

int main()
{
    Node* head = NULL;

    int choice, value, position;

    do
    {
        cout << "\n===== CIRCULAR LINKED LIST MENU =====\n";
        cout << "1. Insert at Beginning\n";
        cout << "2. Insert at End\n";
        cout << "3. Insert at Given Position\n";
        cout << "4. Display Linked List\n";
        cout << "5. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter value: ";
            cin >> value;
            insertAtBeginning(head, value);
            break;
        case 2:
            cout << "Enter value: ";
            cin >> value;
            insertAtEnd(head, value);
            break;

        case 3:
            cout << "Enter value: ";
            cin >> value;

            cout << "Enter position: ";
            cin >> position;

            insertAtPosition(head, value, position);
            break;

        case 4:
            display(head);
            break;

        case 5:
            cout << "Program terminated successfully!\n";
            break;

        default:
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 5);

    return 0;
}
