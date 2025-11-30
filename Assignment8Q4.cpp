#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int x) : data(x), left(NULL), right(NULL) {}
};

Node* insertSimple(Node* root, int key) {
    if (!root) return new Node(key);
    if (rand() % 2) root->left = insertSimple(root->left, key);
    else root->right = insertSimple(root->right, key);
    return root;
}

bool isBSTUtil(Node* root, int minv, int maxv) {
    if (!root) return true;
    if (root->data <= minv || root->data >= maxv) return false;
    return isBSTUtil(root->left, minv, root->data) &&
           isBSTUtil(root->right, root->data, maxv);
}

bool isBST(Node* root) {
    return isBSTUtil(root, -1000000000, 1000000000);
}

int main() {
    Node* root = NULL;
    root = new Node(8);
    root->left = new Node(4);
    root->right = new Node(10);
    root->left->left = new Node(2);
    root->left->right = new Node(6);

    cout << (isBST(root) ? "BST" : "Not BST");
}
