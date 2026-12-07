#include <iostream>
#include <string>
using namespace std;

struct Sensor {
    int id; string location; double airQuality;
};
struct Node {
    Sensor data; Node *left, *right;
};
Node* createNode(Sensor s) {
    Node* newNode = new Node;
    newNode->data = s;
    newNode->left = newNode->right = NULL;
    return newNode;
}
Node* insertNode(Node* root, Sensor s) {
    if (root == NULL) return createNode(s);
    if (s.id < root->data.id) root->left = insertNode(root->left, s);
    else if (s.id > root->data.id) root->right = insertNode(root->right, s);
    else cout << "Duplicate Sensor ID " << s.id << " ignored\n";
    return root;
}
Node* searchByID(Node* root, int id) {
    if (root == NULL || root->data.id == id) return root;
    if (id < root->data.id) return searchByID(root->left, id);
    return searchByID(root->right, id);
}
void findSensorByID(Node* root, int id) {
    Node* res = searchByID(root, id);
    if (res == NULL) cout << "Sensor with ID " << id << " not found\n";
    else cout << "Found -> ID: " << res->data.id << " | Location: " << res->data.location << " | Air Quality: " << res->data.airQuality << endl;
}
Node* getSuccessor(Node* curr) {
    curr = curr->right;
    while (curr != NULL && curr->left != NULL) curr = curr->left;
    return curr;
}
Node* deleteNode(Node* root, int id, bool& deleted) {
    if (root == NULL) return root;
    if (id < root->data.id) root->left = deleteNode(root->left, id, deleted);
    else if (id > root->data.id) root->right = deleteNode(root->right, id, deleted);
    else {
        deleted = true;
        if (root->left == NULL) { Node* temp = root->right; delete root; return temp; }
        if (root->right == NULL) { Node* temp = root->left; delete root; return temp; }
        Node* succ = getSuccessor(root);
        root->data = succ->data;
        root->right = deleteNode(root->right, succ->data.id, deleted);
    }
    return root;
}
void DisplayBSTInorder(Node* root) {
    if (root == NULL) return;
    DisplayBSTInorder(root->left);
    cout << "ID: " << root->data.id << "  Location: " << root->data.location << "  Air Quality: " << root->data.airQuality << endl;
    DisplayBSTInorder(root->right);
}
void DisplayBSTPreorder(Node* root) {
    if (root == NULL) return;
    cout << "ID: " << root->data.id << "  Location: " << root->data.location << "  Air Quality: " << root->data.airQuality << endl;
    DisplayBSTPreorder(root->left);
    DisplayBSTPreorder(root->right);
}
int main() {
    Node* root = NULL; bool deleted = false;
    root = insertNode(root, {102, "Alexandria", 28.0});
    root = insertNode(root, {101, "Cairo", 42.5});
    root = insertNode(root, {103, "Giza", 55.2});
    findSensorByID(root, 101);
    findSensorByID(root, 999);
    deleted = false; root = deleteNode(root, 102, deleted);
    if (!deleted) cout << "Sensor ID not found to delete\n";
    DisplayBSTInorder(root);
    DisplayBSTPreorder(root);
    return 0;
}