#include <iostream>
using namespace std;
class node {
public:
    int data, height;
    node* left, * right;
    node(int value) {
        data = value;
        height = 1;
        left = right = NULL;
    }
};
int getheight(node* root) {
    if (!root) {
        return 0;
    }
    return root->height;
}
int getbalance(node* root) {
    return getheight(root->left) - getheight(root->right);
}
node* rightrotation(node* root) { // right rotatation
    node* child = root->left;
    node* childright = child->right;
    child->right = root;
    root->left = childright;
    root->height = 1 + max(getheight(root->left), getheight(root->right));
    child->height = 1 + max(getheight(child->left), getheight(child->right));

    return child;
}
node* leftrotation(node* root) { // left rotataion
    node* child = root->right;
    node* childleft = child->left;
    child->left = root;
    root->right = childleft;
    root->height = 1 + max(getheight(root->left), getheight(root->right));
    child->height = 1 + max(getheight(child->left), getheight(child->right));
    return child;
}
node* insert(node* root, int key) {
    if (!root) {// if root does not exist
        return new node(key);
    }
    if (key < root->data) {// if the root exists 
        root->left = insert(root->left, key);
    }
    else if (key > root->data) {
        root->right = insert(root->right, key);
    }
    else
        return root;// duplicates values are not allowed
    root->height = 1 + max(getheight(root->left), getheight(root->right));// update the height
    int balance = getbalance(root);// checking balance 
    if (balance > 1 && key < root->left->data) {// left left case
        return rightrotation(root);
    }
    else if (balance < -1 && root->right->data < key) {// right right case
       return  leftrotation(root);
    }
    else if(balance > 1 && key > root->left->data){// left right case
       root->left= leftrotation(root->left);
       return rightrotation(root);
    }
    else if (balance < -1 && root->right->data > key) {// right left case
       root->right= rightrotation(root->right);
       return leftrotation(root);
    }
    else {
        return root;
    }
}
void preorder(node*root) {
    if (!root) {
        return;
    }
    preorder(root->left);
    cout << root->data << " ";
    preorder(root->right);
}
int main() {
    node* root = NULL;
    int choice, value;
    while (true) {
        cin.ignore();
        cin.get();
        system("cls");
        cout << "\n=== MENU ===\n";
        cout << "1. Insert Node\n";
        cout << "2. Display Inorder Traversal.\n";
        cout << "3. Exit.\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
        case 1:
            cout << "Enter value to insert: ";// enter the value 
            cin >> value;
            root = insert(root, value);
            break;
        case 2:
            cout << "Tree Traversal: ";
            preorder(root);// calling preorder function
            cout << endl;
            break;
        case 3:
            cout << "Exiting program...\n";// exit program
            return 0;
        default:
            cout << "Invalid choice! Please enter a valid option.\n";
        }
    }
}

