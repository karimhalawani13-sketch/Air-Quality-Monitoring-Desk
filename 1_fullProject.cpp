// ============================================================
//  Air Quality Monitoring Desk - Full Project (single file)
//  Queue + Stack + Linked List + BST + main
// ============================================================
#include <iostream>
#include <string>
using namespace std;

// ============================================================
//  1) QUEUE (circular)
// ============================================================
struct Reading {
int sensorID;
float reading;
};

struct Queue {
static const int n = 100;
Reading Arr[n];
int front = -1, rear = -1;
bool isempty() { return front == -1; }
bool isfull() { return (rear + 1) % n == front; }
void enqueue(Reading val) {
if (isfull()) {
cout << "Queue Overflow\n";
return;
}
if (isempty()) {
front = 0;
rear = 0;
} else {
rear = (rear + 1) % n;
}
Arr[rear] = val;
}
Reading dequeue() {
if (isempty()) {
cout << "Queue Underflow\n";
return {-1, 0};
}
Reading val = Arr[front];
if (front == rear) {
front = -1;
rear = -1;
} else {
front = (front + 1) % n;
}
return val;
}
void peek() {
if (isempty())
cout << "Queue is empty\n";
else
cout << Arr[front].sensorID << " " << Arr[front].reading << endl;
}
void getrear() {
if (isempty())
cout << "Queue is empty\n";
else
cout << Arr[rear].sensorID << " " << Arr[rear].reading << endl;
}
int QueueSize() {
if (isempty())
return 0;
if (rear >= front)
return rear - front + 1;
else
return n - front + rear + 1;
}
void DisplayQueue() {
if (isempty()) {
cout << "Queue is empty\n";
return;
}
int i = front;
while (true) {
cout << "Sensor ID: " << Arr[i].sensorID << " Reading: " << Arr[i].reading << endl;
if (i == rear)
break;
i = (i + 1) % n;
}
}
};

// ============================================================
//  2) STACK
// ============================================================
struct Alert {
int sensorId;
string message;
};
struct Node {
Alert data;
struct Node *next;
};
struct Stack{
struct Node* top = NULL;

bool isEmpty() {
return top == NULL;
}

int size() {
int count = 0;
struct Node* ptr = top;
while (ptr != NULL) {
count++;
ptr = ptr->next;
}
return count;
}

void push(Alert a) {
struct Node* newnode = new Node;
newnode->data = a;
newnode->next = top;
top = newnode;
cout << "Alert for sensor " << a.sensorId << " pushed to stack." << endl;
}

void pop() {
if (top == NULL)
cout << "Stack Underflow" << endl;
else {
struct Node* temp = top;
cout << "Alert for sensor " << top->data.sensorId << " popped from stack." << endl;
top = top->next;
delete temp;
}
}

Alert peek() {
if (top == NULL) {
cout << "Stack is empty!" << endl;
Alert empty = {-1, ""};
return empty;
}
return top->data;
}

void display() {
struct Node* ptr;
if (top == NULL)
cout << "Stack is empty." << endl;
else {
ptr = top;
cout << "Alerts (top to bottom):" << endl;
while (ptr != NULL) {
cout << "Sensor " << ptr->data.sensorId << " - " << ptr->data.message << endl;
ptr = ptr->next;
}
}
}

void clearStack() {
while (top != NULL) {
Node* temp = top;
top = top->next;
delete temp;
}
}

};

// ============================================================
//  3) LINKED LIST
// ============================================================
struct Sensor {
int id; string location; double airQuality;
};
struct node {
Sensor data; struct node *next;
};
struct LinkedList {
struct node *head = NULL;

void InsertAtEnd(Sensor s) {
struct node *newnode;
newnode = new node;
newnode->data = s;
newnode->next = NULL;
if (head == NULL) {
head = newnode;
return;
}
struct node *temp = head;
while (temp->next != NULL) {
temp = temp->next;
}
temp->next = newnode;
}
void DeleteNode(int key) {
if (head == NULL)
{
cout << "List is Empty." << endl;
return;  }

if (head->data.id == key) {
    struct node *temp = head;
    head = head->next;
    delete temp;
    return;
}
struct node *temp = head;
while (temp->next != NULL && temp->next->data.id != key) {
    temp = temp->next;
}
if (temp->next != NULL) {
    struct node *del = temp->next;
    temp->next = temp->next->next;
    delete del;
}
    else {
        cout << "Sensor not found."<<endl;
    }
}

struct node* SearchNode(int key) {
struct node *temp = head;
while (temp != NULL) {
if (temp->data.id == key)
return temp;
temp = temp->next;
}
return NULL;
}

void UpdateNode(int key, string loc, double aq) {
struct node *n = SearchNode(key);
if (n == NULL) {
cout << "Sensor not found." << endl; return; }
n->data.location = loc;
n->data.airQuality = aq;
}

int size() {
int count = 0;
struct node *temp = head;
while (temp != NULL)
{ count++;
temp = temp->next;
}
return count;
}

void display() {
if (head == NULL)
{
cout <<"No sensors registered."<<endl;
return;
}
struct node *temp = head;
while (temp != NULL) {
cout << "ID: " << temp->data.id
<< " Location: " << temp->data.location
<< " Air Quality: " << temp->data.airQuality
<< endl;
temp = temp->next;
}
}

void ClearList()
{
while (head != NULL){
struct node *temp = head;
head = head->next;
delete temp ;

}
}

};

// ============================================================
//  4) BST
// ============================================================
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

// ============================================================
//  5) MAIN
// ============================================================
int main() {
Queue q;
Stack s;
LinkedList sensors;
BST bst;
int choice;

do {
cout << "\n=== Air Quality Monitoring Desk ===\n";
cout << "1. Add a new reading (Queue)\n";
cout << "2. Review next reading (Queue -> Stack)\n";
cout << "3. Display pending readings\n";
cout << "4. Display acknowledged alerts (Stack)\n";
cout << "5. Undo last acknowledged alert (pop)\n";
cout << "6. Show last acknowledged alert (peek)\n";
cout << "7. Register a sensor\n";
cout << "8. Delete a sensor\n";
cout << "9. Search for a sensor (BST)\n";
cout << "10. Update a sensor\n";
cout << "11. Display sensors (registration order)\n";
cout << "12. Display sensors sorted by ID (BST)\n";
cout << "13. Exit\n";
cout << "Enter your choice: ";
if (!(cin >> choice)) {
cin.clear();
cin.ignore(1000, '\n');
choice = 0;
}

switch (choice) {
    case 1: {
        Reading r;
        cout << "Enter Sensor ID and Reading: ";
        if (!(cin >> r.sensorID >> r.reading)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input!" << endl;
            break;
        }
        if (r.sensorID <= 0 || r.reading < 0) {
            cout << "Sensor Id must be Positive and reading cannot be negative!" << endl;
            break;
        }
        if (bst.search(r.sensorID) == NULL) {
            cout << "Sensor is not registered!" << endl;
            break;
        }
        q.enqueue(r);
        break;
    }

    case 2: {
Reading r = q.dequeue();
if (r.sensorID == -1) break;
cout << "Reviewing sensor " << r.sensorID << ", reading " << r.reading << endl;

        TreeNode* t = bst.search(r.sensorID);
        if (t == NULL) {
            cout << "Sensor no longer registered, reading discarded." << endl;
            break;
        }
        t->data.airQuality = r.reading;                       
        struct node* ln = sensors.SearchNode(r.sensorID);
        if (ln != NULL) ln->data.airQuality = r.reading;  

        if (r.reading >= 150) {
            Alert a;
            a.sensorId = r.sensorID;
            a.message = "Danger level at " + t->data.location;
            s.push(a);
        } else {
            cout << "Reading is normal, no alert." << endl;
        }
        break;
    }
    case 3: q.DisplayQueue(); break;
    case 4: s.display(); break;
    case 5: s.pop(); break;
    case 6: {
        Alert a = s.peek();
        if (a.sensorId != -1)
            cout << "Last alert: Sensor " << a.sensorId << " - " << a.message << endl;
        break;
    }
    case 7: {
        Sensor sn;
        cout << "Enter Sensor ID, Location, Air Quality: ";
        if (!(cin >> sn.id >> sn.location >> sn.airQuality)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input!" << endl;
            break;
        }
        if (sn.id <= 0 || sn.airQuality < 0) {
            cout << "ID must be positive and air quality cannot be negative!" << endl;
            break;
        }
        if (bst.search(sn.id) != NULL) {
            cout << "Sensor ID already exists!" << endl;
            break;
        }
        sensors.InsertAtEnd(sn);
        bst.insert(sn);
        cout << "Sensor registered." << endl;
        break;
    }
    case 8: {
int id;
cout << "Enter Sensor ID to delete: ";
if (!(cin >> id)) {
cin.clear();
cin.ignore(1000, '\n');
cout << "Invalid input!" << endl;
break;
}
if (bst.search(id) == NULL) {
cout << "Sensor not found." << endl;
break;
}
sensors.DeleteNode(id);
bst.remove(id);
cout << "Sensor deleted." << endl;
break;
}
case 9: {
int id;
cout << "Enter Sensor ID to search: ";

if (!(cin >> id)) {
cin.clear();
cin.ignore(1000, '\n');
cout << "Invalid input!" << endl;
break;
}
TreeNode* t = bst.search(id);
if (t == NULL)
cout << "Sensor not found." << endl;
else
cout << "ID: " << t->data.id << " Location: " << t->data.location
<< " Air Quality: " << t->data.airQuality << endl;
break;
}
case 10: {
int id;
string loc;
double aq;
cout << "Enter Sensor ID, new Location, new Air Quality: ";
if (!(cin >> id >> loc >> aq)) {
cin.clear();
cin.ignore(1000, '\n');
cout << "Invalid input!" << endl;
break;
}
if (aq < 0) {
cout << "Air quality cannot be negative!" << endl;
break;
}
TreeNode* t = bst.search(id);
if (t == NULL) {
cout << "Sensor not found." << endl;
break;
}
sensors.UpdateNode(id, loc, aq);
t->data.location = loc;
t->data.airQuality = aq;
cout << "Sensor updated." << endl;
break;
}
case 11: sensors.display(); break;
case 12:
if (sensors.size() == 0)
cout << "No sensors registered." << endl;
else {
cout << "Sensors sorted by ID:" << endl;
bst.display();
}
break;
case 13:
s.clearStack();
sensors.ClearList();
bst.clear();
cout << "Exiting program." << endl;
break;
default: cout << "Invalid Choice! Please try again." << endl;
}
} while (choice != 13);

return 0;
}
