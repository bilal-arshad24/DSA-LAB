#include <iostream>
using namespace std;
struct Node
{
    int data;
    Node* next;
};

void display(Node* head)
{

    if (head == NULL)
    {
        return;    // Base Case
    }

    cout << head->data << " ";
    display(head->next);    // Recursive Case
}

int main()
{

    Node* head = new Node();
    Node* second = new Node();
    Node* third = new Node();

    head->data = 10;
    head->next = second;

    second->data = 20;
    second->next = third;

    third->data = 30;
    third->next = NULL;

    cout << "Linked List: ";
    display(head);

    return 0;
}
