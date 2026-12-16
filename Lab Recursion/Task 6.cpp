
#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* next;
    Node* prev;
};

Node* insertBeginning(Node* head, int value)
{
    Node* newNode = new Node();

    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = head;

    if (head != NULL)
        head->prev = newNode;

    return newNode;
}

Node* insertEndHelper(Node* head, int value, Node* previous)
{
    if (head == NULL)
    {
        Node* newNode = new Node();

        newNode->data = value;
        newNode->next = NULL;
        newNode->prev = previous;

        return newNode;
    }

    head->next = insertEndHelper(head->next, value, head);

    return head;
}

Node* insertEnd(Node* head, int value)
{
    return insertEndHelper(head, value, NULL);
}

Node* insertPositionHelper(Node* head, int value,
    int pos, bool& inserted)
{
    if (pos == 1)
    {
        Node* newNode = new Node();

        newNode->data = value;
        newNode->prev = NULL;
        newNode->next = head;

        if (head != NULL)
            head->prev = newNode;

        inserted = true;

        return newNode;
    }

    if (head == NULL)
        return NULL;

    head->next = insertPositionHelper(
        head->next, value, pos - 1, inserted);

    if (head->next != NULL)
        head->next->prev = head;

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

        if (temp != NULL)
            temp->prev = head->prev;

        delete head;

        return temp;
    }

    head->next = deleteValue(head->next, value);

    if (head->next != NULL)
        head->next->prev = head;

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

        if (temp != NULL)
            temp->prev = head->prev;

        delete head;

        deleted = true;

        return temp;
    }

    head->next = deletePositionHelper(
        head->next, pos - 1, deleted);

    if (head->next != NULL)
        head->next->prev = head;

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

void displayForward(Node* head)
{
    if (head == NULL)
        return;

    cout << head->data << " ";

    displayForward(head->next);
}

void displayReverse(Node* tail)
{
    if (tail == NULL)
        return;

    cout << tail->data << " ";

    displayReverse(tail->prev);
}

Node* findTail(Node* head)
{
    if (head == NULL || head->next == NULL)
        return head;

    return findTail(head->next);
}

bool isPalindrome(Node* left, Node* right)
{
    if (left == NULL || right == NULL)
        return true;

    if (left == right || left->prev == right)
        return true;

    if (left->data != right->data)
        return false;

    return isPalindrome(left->next, right->prev);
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
    head = insertEnd(head, 30);
    head = insertBeginning(head, 10);
    head = insertPosition(head, 20, 2);

    cout << "Forward: ";
    displayForward(head);
    cout << endl;

    cout << "Reverse: ";
    displayReverse(findTail(head));
    cout << endl;

    int result = search(head, 20);

    cout << "Search position: " << result << endl;

    head = deleteValue(head, 20);

    cout << "After deleting value 20: ";
    displayForward(head);
    cout << endl;

    head = deletePosition(head, 2);

    cout << "After deleting position 2: ";
    displayForward(head);
    cout << endl;

    if (isPalindrome(head, findTail(head)))
        cout << "List is Palindrome." << endl;
    else
        cout << "List is not Palindrome." << endl;

    freeList(head);
    head = NULL;

    return 0;
}
