#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int x) : data(x), left(NULL), right(NULL) {}
};

Node* insertBST(Node* root, int key) {
    if (!root) return new Node(key);
    if (key < root->data) root->left = insertBST(root->left, key);
    else if (key > root->data) root->right = insertBST(root->right, key);
    return root;
}

Node* searchRec(Node* root, int key) {
    if (!root || root->data == key) return root;
    if (key < root->data) return searchRec(root->left, key);
    return searchRec(root->right, key);
}

Node* searchIter(Node* root, int key) {
    while (root) {
        if (key == root->data) return root;
        else if (key < root->data) root = root->left;
        else root = root->right;
    }
    return NULL;
}

Node* findMin(Node* root) {
    while (root && root->left) root = root->left;
    return root;
}

Node* findMax(Node* root) {
    while (root && root->right) root = root->right;
    return root;
}

Node* inorderSuccessor(Node* root, Node* x) {
    if (x->right) return findMin(x->right);

    Node* succ = NULL;
    while (root) {
        if (x->data < root->data) {
            succ = root;
            root = root->left;
        } else if (x->data > root->data) root = root->right;
        else break;
    }
    return succ;
}

Node* inorderPredecessor(Node* root, Node* x) {
    if (x->left) return findMax(x->left);

    Node* pred = NULL;
    while (root) {
        if (x->data > root->data) {
            pred = root;
            root = root->right;
        } else if (x->data < root->data) root = root->left;
        else break;
    }
    return pred;
}

int main() {
    Node* root = NULL;
    int n, x;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> x;
        root = insertBST(root, x);
    }

    int key;
    cin >> key;
    Node* r = searchRec(root, key);
    cout << "Recursive search: " << (r ? "Found" : "Not found") << "\n";

    r = searchIter(root, key);
    cout << "Iterative search: " << (r ? "Found" : "Not found") << "\n";

    cout << "Minimum: " << findMin(root)->data << "\n";
    cout << "Maximum: " << findMax(root)->data << "\n";

    Node* suc = inorderSuccessor(root, searchIter(root, key));
    Node* pre = inorderPredecessor(root, searchIter(root, key));

    if (suc) cout << "Successor: " << suc->data << "\n";
    else cout << "Successor: None\n";

    if (pre) cout << "Predecessor: " << pre->data << "\n";
    else cout << "Predecessor: None\n";
}
