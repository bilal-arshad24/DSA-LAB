
#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* next;
};

void insertAtEnd(Node*& head, int value)
{
    Node* newNode = new Node;
    newNode->data = value;

    if (head == NULL)
    {
        head = newNode;
        newNode->next = head;
        return;
    }

    Node* temp = head;

    while (temp->next != head)
    {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->next = head;
}

void deleteFromBeginning(Node*& head)
{
    if (head == NULL)
    {
        cout << "List is empty!\n";
        return;
    }

    if (head->next == head)
    {
        delete head;
        head = NULL;
    }
    else
    {
        Node* temp = head;
        Node* last = head;

        while (last->next != head)
        {
            last = last->next;
        }

        head = head->next;
        last->next = head;

        delete temp;
    }

    cout << "First node deleted successfully!\n";
}

void deleteFromEnd(Node*& head)
{
    if (head == NULL)
    {
        cout << "List is empty!\n";
        return;
    }

    if (head->next == head)
    {
        delete head;
        head = NULL;
    }
    else
    {
        Node* temp = head;

        while (temp->next->next != head)
        {
            temp = temp->next;
        }

        Node* last = temp->next;
        temp->next = head;

        delete last;
    }

    cout << "Last node deleted successfully!\n";
}

void deleteFromPosition(Node*& head, int position)
{
    if (head == NULL || position < 1)
    {
        cout << "Invalid position or empty list!\n";
        return;
    }

    if (position == 1)
    {
        deleteFromBeginning(head);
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

    if (temp->next == head)
    {
        cout << "Invalid position!\n";
        return;
    }

    Node* delNode = temp->next;
    temp->next = delNode->next;

    delete delNode;

    cout << "Node deleted successfully!\n";
}

void search(Node* head, int value)
{
    if (head == NULL)
    {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;
    int position = 1;
    bool found = false;

    do
    {
        if (temp->data == value)
        {
            cout << "Element found at position: "
                << position << endl;
            found = true;
            break;
        }

        temp = temp->next;
        position++;

    } while (temp != head);

    if (!found)
    {
        cout << "Element not found!\n";
    }
}

void update(Node* head, int position, int newValue)
{
    if (head == NULL || position < 1)
    {
        cout << "Invalid position or empty list!\n";
        return;
    }

    Node* temp = head;

    for (int i = 1; i < position; i++)
    {
        temp = temp->next;

        if (temp == head)
        {
            cout << "Invalid position!\n";
            return;
        }
    }

    temp->data = newValue;

    cout << "Node updated successfully!\n";
}

int countNodes(Node* head)
{
    if (head == NULL)
    {
        return 0;
    }

    int count = 0;
    Node* temp = head;

    do
    {
        count++;
        temp = temp->next;
    } while (temp != head);

    return count;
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

    int choice, value, position, newValue;

    do
    {
        cout << "\n===== CIRCULAR LINKED LIST MENU =====\n";
        cout << "1. Insert Node\n";
        cout << "2. Delete from Beginning\n";
        cout << "3. Delete from End\n";
        cout << "4. Delete from Position\n";
        cout << "5. Search Element\n";
        cout << "6. Update Node\n";
        cout << "7. Count Nodes\n";
        cout << "8. Display List\n";
        cout << "9. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter value: ";
            cin >> value;
            insertAtEnd(head, value);
            cout << "Node inserted successfully!\n";
            break;

        case 2:
            deleteFromBeginning(head);
            break;

        case 3:
            deleteFromEnd(head);
            break;

        case 4:
            cout << "Enter position: ";
            cin >> position;
            deleteFromPosition(head, position);
            break;

        case 5:
            cout << "Enter value to search: ";
            cin >> value;
            search(head, value);
            break;

        case 6:
            cout << "Enter position: ";
            cin >> position;

            cout << "Enter new value: ";
            cin >> newValue;

            update(head, position, newValue);
            break;

        case 7:
            cout << "Total nodes: "
                << countNodes(head) << endl;
            break;

        case 8:
            display(head);
            break;

        case 9:
            cout << "Program terminated!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 9);

    while (head != NULL)
    {
        deleteFromBeginning(head);
    }

    return 0;
}
