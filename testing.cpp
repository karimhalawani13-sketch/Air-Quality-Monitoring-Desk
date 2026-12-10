#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

namespace QueueModule {
    struct AirQualityReading {
        int sensorID;
        float reading;
    };

    struct Queue {
        static const int n = 100;
        AirQualityReading Arr[n];
        int front = -1, rear = -1;

        bool isempty() { return front == -1; }
        bool isfull() { return (rear + 1) % n == front; }

        void enqueue(AirQualityReading val) {
            if (isfull()) {
                cout << "Queue Overflow\n";
                return;
            }
            if (isempty())
                front = rear = 0;
            else
                rear = (rear + 1) % n;
            Arr[rear] = val;
        }

        AirQualityReading dequeue() {
            if (isempty()) {
                cout << "Queue Underflow\n";
                AirQualityReading empty = {-1, 0};
                return empty;
            }
            AirQualityReading val = Arr[front];
            if (front == rear)
                front = rear = -1;
            else
                front = (front + 1) % n;
            return val;
        }

        void peek() {
            if (isempty())
                cout << "Queue is empty\n";
            else
                cout << "Front -> Sensor ID: " << Arr[front].sensorID
                     << " | Reading: " << Arr[front].reading << endl;
        }

        void getrear() {
            if (isempty())
                cout << "Queue is empty\n";
            else
                cout << "Rear  -> Sensor ID: " << Arr[rear].sensorID
                     << " | Reading: " << Arr[rear].reading << endl;
        }

        int size() {
            if (isempty())
                return 0;
            return (rear - front + n) % n + 1;
        }

        void display() {
            if (isempty()) {
                cout << "Queue is empty\n";
                return;
            }
            cout << left << setw(12) << "Sensor ID" << "Reading\n";
            cout << "---------------------\n";
            int i = front;
            while (true) {
                cout << left << setw(12) << Arr[i].sensorID << Arr[i].reading << endl;
                if (i == rear)
                    break;
                i = (i + 1) % n;
            }
        }
    };

    void menu() {
        static Queue q;
        int ch;
        AirQualityReading r;
        do {
            cout << "\n--- Queue Menu ---\n"
                 << "1. Enqueue\n"
                 << "2. Dequeue\n"
                 << "3. Front (peek)\n"
                 << "4. Rear\n"
                 << "5. Display\n"
                 << "6. Size\n"
                 << "7. Status\n"
                 << "0. Back\n"
                 << "Choice: ";
            if (!(cin >> ch)) {
                cin.clear();
                cin.ignore(1000, '\n');
                ch = -1;
            }
            if (ch == 1) {
                if (q.isfull()) {
                    cout << "Queue Overflow\n";
                } else {
                    cout << "Sensor ID: ";
                    if (!(cin >> r.sensorID)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Invalid Sensor ID!\n";
                        continue;
                    }
                    cout << "Reading: ";
                    if (!(cin >> r.reading)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Invalid Reading!\n";
                        continue;
                    }
                    q.enqueue(r);
                }
            } else if (ch == 2) {
                r = q.dequeue();
                if (r.sensorID != -1)
                    cout << "Dequeued: " << r.sensorID << " (" << r.reading << ")\n";
            } else if (ch == 3) {
                q.peek();
            } else if (ch == 4) {
                q.getrear();
            } else if (ch == 5) {
                q.display();
            } else if (ch == 6) {
                cout << "Size: " << q.size() << endl;
            } else if (ch == 7) {
                cout << "Empty: " << (q.isempty() ? "Yes" : "No")
                     << " | Full: " << (q.isfull() ? "Yes" : "No") << endl;
            } else if (ch != 0) {
                cout << "Invalid choice!\n";
            }
        } while (ch != 0);
    }
}

namespace StackModule {
    struct Alert {
        int sensorId;
        string message;
    };

    struct Node {
        Alert data;
        Node* next;
    };

    Node* top = NULL;

    bool isEmpty() { return top == NULL; }

    int size() {
        int count = 0;
        Node* ptr = top;
        while (ptr != NULL) {
            count++;
            ptr = ptr->next;
        }
        return count;
    }

    void push(const Alert& a) {
        Node* newnode = new Node;
        newnode->data = a;
        newnode->next = top;
        top = newnode;
        cout << "Alert for sensor " << a.sensorId << " pushed to stack.\n";
    }

    void pop() {
        if (top == NULL) {
            cout << "Stack Underflow\n";
            return;
        }
        Node* temp = top;
        cout << "Alert for sensor " << top->data.sensorId << " popped from stack.\n";
        top = top->next;
        delete temp;
    }

    Alert peek() {
        if (top == NULL) {
            cout << "Stack is empty!\n";
            Alert empty = {-1, ""};
            return empty;
        }
        return top->data;
    }

    void display() {
        if (top == NULL) {
            cout << "Stack is empty.\n";
            return;
        }
        Node* ptr = top;
        cout << "Alerts (top to bottom):\n";
        while (ptr != NULL) {
            cout << "Sensor " << ptr->data.sensorId << " - " << ptr->data.message << endl;
            ptr = ptr->next;
        }
    }

    void clearStack() {
        while (top != NULL) {
            Node* temp = top;
            top = top->next;
            delete temp;
        }
    }

    void menu() {
        int choice;
        Alert a;
        do {
            cout << "\n--- Stack Menu ---\n"
                 << "1. Push an alert\n"
                 << "2. Pop an alert\n"
                 << "3. Show last alert (peek)\n"
                 << "4. Display the stack\n"
                 << "5. Check if stack is empty\n"
                 << "6. Size of the stack\n"
                 << "0. Back\n"
                 << "Enter your choice: ";
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(1000, '\n');
                choice = -1;
            }
            switch (choice) {
                case 1:
                    cout << "Sensor id: ";
                    if (!(cin >> a.sensorId)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Invalid sensor id!\n";
                        break;
                    }
                    cout << "Message: ";
                    getline(cin >> ws, a.message);
                    push(a);
                    break;
                case 2:
                    pop();
                    break;
                case 3:
                    a = peek();
                    if (a.sensorId != -1)
                        cout << "Last alert: Sensor " << a.sensorId << " - " << a.message << endl;
                    break;
                case 4:
                    display();
                    break;
                case 5:
                    cout << (isEmpty() ? "Stack is empty.\n" : "Stack is not empty.\n");
                    break;
                case 6:
                    cout << "Current size of stack: " << size() << endl;
                    break;
                case 0:
                    break;
                default:
                    cout << "Invalid Choice! Please try again.\n";
            }
        } while (choice != 0);
    }
}

namespace LinkedListModule {
    struct Sensor {
        int id;
        string location;
        double airQuality;
    };

    struct node {
        Sensor data;
        node* next;
    };

    node* head = NULL;

    void InsertAtEnd(const Sensor& s) {
        node* newnode = new node;
        newnode->data = s;
        newnode->next = NULL;
        if (head == NULL) {
            head = newnode;
            return;
        }
        node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newnode;
    }

    bool DeleteNode(int key) {
        if (head == NULL) return false;
        if (head->data.id == key) {
            node* temp = head;
            head = head->next;
            delete temp;
            return true;
        }
        node* temp = head;
        while (temp->next != NULL && temp->next->data.id != key) {
            temp = temp->next;
        }
        if (temp->next != NULL) {
            node* del = temp->next;
            temp->next = temp->next->next;
            delete del;
            return true;
        }
        return false;
    }

    void display() {
        if (head == NULL) {
            cout << "Linked List is empty.\n";
            return;
        }
        node* temp = head;
        while (temp != NULL) {
            cout << "ID: " << temp->data.id
                 << " Location: " << temp->data.location
                 << " Air Quality: " << temp->data.airQuality << endl;
            temp = temp->next;
        }
    }

    void clearList() {
        while (head != NULL) {
            node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void menu() {
        int choice;
        do {
            cout << "\n--- Linked List Menu ---\n"
                 << "1. Add sensor\n"
                 << "2. Delete sensor by ID\n"
                 << "3. Display sensors\n"
                 << "0. Back\n"
                 << "Enter your choice: ";
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(1000, '\n');
                choice = -1;
            }
            if (choice == 1) {
                Sensor s;
                cout << "Sensor ID: ";
                if (!(cin >> s.id)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid ID!\n";
                    continue;
                }
                cout << "Location: ";
                getline(cin >> ws, s.location);
                cout << "Air Quality: ";
                if (!(cin >> s.airQuality)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid Air Quality!\n";
                    continue;
                }
                InsertAtEnd(s);
                cout << "Sensor added.\n";
            } else if (choice == 2) {
                int key;
                cout << "Enter Sensor ID to delete: ";
                if (!(cin >> key)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid ID!\n";
                    continue;
                }
                cout << (DeleteNode(key) ? "Sensor deleted.\n" : "Sensor not found.\n");
            } else if (choice == 3) {
                display();
            } else if (choice != 0) {
                cout << "Invalid Choice!\n";
            }
        } while (choice != 0);
    }
}

namespace BSTModule {
    struct Sensor {
        int id;
        string location;
        double airQuality;
    };

    struct Node {
        Sensor data;
        Node *left, *right;
    };

    Node* root = NULL;

    Node* createNode(const Sensor& s) {
        Node* newNode = new Node;
        newNode->data = s;
        newNode->left = newNode->right = NULL;
        return newNode;
    }

    Node* insertNode(Node* node, const Sensor& s) {
        if (node == NULL) return createNode(s);
        if (s.id < node->data.id)
            node->left = insertNode(node->left, s);
        else if (s.id > node->data.id)
            node->right = insertNode(node->right, s);
        else
            cout << "Duplicate Sensor ID " << s.id << " ignored\n";
        return node;
    }

    Node* searchByID(Node* node, int id) {
        if (node == NULL || node->data.id == id) return node;
        if (id < node->data.id) return searchByID(node->left, id);
        return searchByID(node->right, id);
    }

    void findSensorByID(Node* node, int id) {
        Node* res = searchByID(node, id);
        if (res == NULL)
            cout << "Sensor with ID " << id << " not found\n";
        else
            cout << "Found -> ID: " << res->data.id
                 << " | Location: " << res->data.location
                 << " | Air Quality: " << res->data.airQuality << endl;
    }

    Node* getSuccessor(Node* curr) {
        curr = curr->right;
        while (curr != NULL && curr->left != NULL) curr = curr->left;
        return curr;
    }

    Node* deleteNode(Node* node, int id, bool& deleted) {
        if (node == NULL) return node;
        if (id < node->data.id)
            node->left = deleteNode(node->left, id, deleted);
        else if (id > node->data.id)
            node->right = deleteNode(node->right, id, deleted);
        else {
            deleted = true;
            if (node->left == NULL) {
                Node* temp = node->right;
                delete node;
                return temp;
            }
            if (node->right == NULL) {
                Node* temp = node->left;
                delete node;
                return temp;
            }
            Node* succ = getSuccessor(node);
            node->data = succ->data;
            bool dummy = false;
            node->right = deleteNode(node->right, succ->data.id, dummy);
        }
        return node;
    }

    void DisplayBSTInorder(Node* node) {
        if (node == NULL) return;
        DisplayBSTInorder(node->left);
        cout << "ID: " << node->data.id
             << "  Location: " << node->data.location
             << "  Air Quality: " << node->data.airQuality << endl;
        DisplayBSTInorder(node->right);
    }

    void DisplayBSTPreorder(Node* node) {
        if (node == NULL) return;
        cout << "ID: " << node->data.id
             << "  Location: " << node->data.location
             << "  Air Quality: " << node->data.airQuality << endl;
        DisplayBSTPreorder(node->left);
        DisplayBSTPreorder(node->right);
    }

    void clearBST(Node* node) {
        if (node == NULL) return;
        clearBST(node->left);
        clearBST(node->right);
        delete node;
    }

    void menu() {
        int choice;
        do {
            cout << "\n--- BST Menu ---\n"
                 << "1. Insert sensor\n"
                 << "2. Search sensor by ID\n"
                 << "3. Delete sensor by ID\n"
                 << "4. Display Inorder\n"
                 << "5. Display Preorder\n"
                 << "0. Back\n"
                 << "Enter your choice: ";
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(1000, '\n');
                choice = -1;
            }
            if (choice == 1) {
                Sensor s;
                cout << "Sensor ID: ";
                if (!(cin >> s.id)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid ID!\n";
                    continue;
                }
                cout << "Location: ";
                getline(cin >> ws, s.location);
                cout << "Air Quality: ";
                if (!(cin >> s.airQuality)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid Air Quality!\n";
                    continue;
                }
                root = insertNode(root, s);
            } else if (choice == 2) {
                int id;
                cout << "Enter Sensor ID to search: ";
                if (!(cin >> id)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid ID!\n";
                    continue;
                }
                findSensorByID(root, id);
            } else if (choice == 3) {
                int id;
                cout << "Enter Sensor ID to delete: ";
                if (!(cin >> id)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid ID!\n";
                    continue;
                }
                bool deleted = false;
                root = deleteNode(root, id, deleted);
                cout << (deleted ? "Sensor deleted.\n" : "Sensor ID not found to delete\n");
            } else if (choice == 4) {
                if (root == NULL) cout << "BST is empty.\n";
                else DisplayBSTInorder(root);
            } else if (choice == 5) {
                if (root == NULL) cout << "BST is empty.\n";
                else DisplayBSTPreorder(root);
            } else if (choice != 0) {
                cout << "Invalid Choice!\n";
            }
        } while (choice != 0);
    }
}


int main() {
    int choice;
    do {
        cout << "\n====================================\n"
             << "   Air Quality Monitoring Desk\n"
             << "====================================\n"
             << "1. Queue (Circular)\n"
             << "2. Stack\n"
             << "3. Linked List\n"
             << "4. BST\n"
             << "0. Exit\n"
             << "Choose a module: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
        }
        switch (choice) {
            case 1: QueueModule::menu(); break;
            case 2: StackModule::menu(); break;
            case 3: LinkedListModule::menu(); break;
            case 4: BSTModule::menu(); break;
            case 0:
                StackModule::clearStack();
                LinkedListModule::clearList();
                BSTModule::clearBST(BSTModule::root);
                BSTModule::root = NULL;
                cout << "Program ended.\n";
                break;
            default:
                cout << "Invalid Choice!\n";
        }
    } while (choice != 0);

    return 0;
}
