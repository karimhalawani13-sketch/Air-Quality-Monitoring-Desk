#pragma once
#include"../3_Linked List/LinkedList.h"
#include <iostream>
#include <string>
using namespace std;

//struct Sensor {
//int id; string location; double airQuality;
//};
struct TreeNode{
Sensor data; TreeNode *left, *right;
};
struct BST{
TreeNode* createNode(Sensor s) {
TreeNode* newNode = new TreeNode;
newNode->data = s;
newNode->left = newNode->right = NULL;
return newNode;
}

TreeNode* insertNode(TreeNode* root, Sensor s) {
if (root == NULL) 
return createNode(s);

if (s.id < root->data.id) root->left = insertNode(root->left, s);
else if (s.id > root->data.id) root->right = insertNode(root->right, s);
else cout << "Duplicate Sensor ID " << s.id << " ignored\n";
return root;
}
TreeNode* searchByID(TreeNode* root, int id) {
if (root == NULL || root->data.id == id) return root;
if (id < root->data.id) return searchByID(root->left, id);
return searchByID(root->right, id);
}
void findSensorByID(TreeNode* root, int id) {
TreeNode* res = searchByID(root, id);
if (res == NULL) cout << "Sensor with ID " << id << " not found\n";
else cout << "Found -> ID: " << res->data.id << " | Location: " << res->data.location << " | Air Quality: " << res->data.airQuality << endl;
}
TreeNode* getSuccessor(TreeNode* curr) {
curr = curr->right;
while (curr != NULL && curr->left != NULL) curr = curr->left;
return curr;
}
TreeNode* deleteNode(TreeNode* root, int id, bool& deleted) {
if (root == NULL) return root;
if (id < root->data.id) root->left = deleteNode(root->left, id, deleted);
else if (id > root->data.id) root->right = deleteNode(root->right, id, deleted);
else {
deleted = true;
if (root->left == NULL) { TreeNode* temp = root->right; delete root; return temp; }
if (root->right == NULL) { TreeNode* temp = root->left; delete root; return temp; }
TreeNode* succ = getSuccessor(root);
root->data = succ->data;
root->right = deleteNode(root->right, succ->data.id, deleted);
}
return root;
}
void DisplayBSTInorder(TreeNode* root) {
if (root == NULL) return;
DisplayBSTInorder(root->left);
cout << "ID: " << root->data.id << "  Location: " << root->data.location << "  Air Quality: " << root->data.airQuality << endl;
DisplayBSTInorder(root->right);
}
void DisplayBSTPreorder(TreeNode* root) {
if (root == NULL) return;
cout << "ID: " << root->data.id << "  Location: " << root->data.location << "  Air Quality: " << root->data.airQuality << endl;
DisplayBSTPreorder(root->left);
DisplayBSTPreorder(root->right);
}

TreeNode* rootNode = NULL;
    void insert(Sensor s) { rootNode = insertNode(rootNode, s); }
    TreeNode* search(int id) { return searchByID(rootNode, id); }
    bool remove(int id) {
        bool deleted = false;
        rootNode = deleteNode(rootNode, id, deleted);
        return deleted;
    }
    void clearTree(TreeNode* node) {
        if (node == NULL) return;
        clearTree(node->left);
        clearTree(node->right);
        delete node;
    }
    void clear() { clearTree(rootNode); rootNode = NULL; }
    void display() { DisplayBSTInorder(rootNode); }

};
