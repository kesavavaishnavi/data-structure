#include <iostream>
#include <string>
using namespace std;

struct Node {
    string fileName;
    Node *left, *right;
    Node(string name) : fileName(name), left(NULL), right(NULL) {}
};

Node* insert(Node* root, const string& name) {
    if (root == NULL) return new Node(name);
    if (name < root->fileName)
        root->left = insert(root->left, name);
    else if (name > root->fileName)
        root->right = insert(root->right, name);
    else
        cout << "File \"" << name << "\" already exists.\n";
    return root;
}

bool search(Node* root, const string& name) {
    if (root == NULL) return false;
    if (name == root->fileName) return true;
    if (name < root->fileName) return search(root->left, name);
    return search(root->right, name);
}

// Inorder: Left -> Root -> Right (alphabetical)
void inorder(Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << "  " << root->fileName << endl;
    inorder(root->right);
}

int main() {
    Node* root = NULL;
    int choice;
    string name;

    do {
        cout << "\n--- File Management using BST ---\n";
        cout << "1. Insert file name\n";
        cout << "2. Search file\n";
        cout << "3. Display files (alphabetical)\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter file name: ";
                cin >> name;
                root = insert(root, name);
                cout << "File inserted.\n";
                break;
            case 2:
                cout << "Enter file name to search: ";
                cin >> name;
                if (search(root, name))
                    cout << "File \"" << name << "\" found.\n";
                else
                    cout << "File \"" << name << "\" not found.\n";
                break;
            case 3:
                if (root == NULL)
                    cout << "No files to display.\n";
                else {
                    cout << "Files in alphabetical order:\n";
                    inorder(root);
                }
                break;
            case 4:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}
