
#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* next;
};

Node* insertBeginning(Node* head, int value)
{
    Node* newNode = new Node();

    newNode->data = value;
    newNode->next = head;

    return newNode;
}

Node* insertEnd(Node* head, int value)
{
    if (head == NULL)
    {
        Node* newNode = new Node();
        newNode->data = value;
        newNode->next = NULL;

        return newNode;
    }

    head->next = insertEnd(head->next, value);

    return head;
}

Node* insertPositionHelper(Node* head, int value,
    int pos, bool& inserted)
{
    if (pos == 1)
    {
        Node* newNode = new Node();
        newNode->data = value;
        newNode->next = head;

        inserted = true;
        return newNode;
    }

    if (head == NULL)
        return NULL;

    head->next = insertPositionHelper(
        head->next, value, pos - 1, inserted);

    return head;
}

Node* insertPosition(Node* head, int value, int pos)
{
    if (pos < 1)
    {
        cout << "Invalid position!" << endl;
        return head;
    }

    bool inserted = false;

    Node* result = insertPositionHelper(
        head, value, pos, inserted);

    if (!inserted)
        cout << "Invalid position!" << endl;

    return result;
}

Node* deleteValue(Node* head, int value)
{
    if (head == NULL)
        return NULL;

    if (head->data == value)
    {
        Node* temp = head->next;
        delete head;
        return temp;
    }

    head->next = deleteValue(head->next, value);

    return head;
}

Node* deletePositionHelper(Node* head, int pos,
    bool& deleted)
{
    if (head == NULL)
        return NULL;

    if (pos == 1)
    {
        Node* temp = head->next;
        delete head;

        deleted = true;
        return temp;
    }

    head->next = deletePositionHelper(
        head->next, pos - 1, deleted);

    return head;
}

Node* deletePosition(Node* head, int pos)
{
    if (pos < 1)
    {
        cout << "Invalid position!" << endl;
        return head;
    }

    bool deleted = false;

    Node* result = deletePositionHelper(
        head, pos, deleted);

    if (!deleted)
        cout << "Invalid position!" << endl;

    return result;
}

int search(Node* head, int value, int position = 1)
{
    if (head == NULL)
        return -1;

    if (head->data == value)
        return position;

    return search(head->next, value, position + 1);
}

void display(Node* head)
{
    if (head == NULL)
        return;

    cout << head->data << " ";

    display(head->next);
}

void printList(Node* head)
{
    cout << "Linked List: ";
    display(head);
    cout << endl;
}

void freeList(Node* head)
{
    if (head == NULL)
        return;

    freeList(head->next);
    delete head;
}

int main()
{
    Node* head = NULL;

    head = insertBeginning(head, 20);
    printList(head);

    head = insertEnd(head, 30);
    printList(head);

    head = insertPosition(head, 25, 2);
    printList(head);

    head = deleteValue(head, 25);
    printList(head);

    head = deletePosition(head, 2);
    printList(head);

    int result = search(head, 20);

    if (result != -1)
        cout << "Value found at position: " << result << endl;
    else
        cout << "Value not found!" << endl;

    result = search(head, 100);

    cout << "Search result for 100: " << result << endl;

    freeList(head);
    head = NULL;

    return 0;
}
