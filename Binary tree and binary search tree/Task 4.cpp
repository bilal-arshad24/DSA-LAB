#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = NULL;
        right = NULL;
    }
};

Node* insert(Node* root, int value) {
    if (root == NULL)
        return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

int findMin(Node* root) {
    if (root->left == NULL)
        return root->data;

    return findMin(root->left);
}

int findMax(Node* root) {
    if (root->right == NULL)
        return root->data;

    return findMax(root->right);
}

int main() {
    Node* root = NULL;

    root = insert(root, 50);
    insert(root, 30);
    insert(root, 70);
    insert(root, 20);
    insert(root, 40);
    insert(root, 60);
    insert(root, 80);

    cout << "Minimum value: " << findMin(root) << endl;
    cout << "Maximum value: " << findMax(root) << endl;

    return 0;
}
