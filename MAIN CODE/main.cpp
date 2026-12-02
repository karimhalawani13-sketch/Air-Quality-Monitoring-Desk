#include <iostream>
#include <string>

using namespace std;

// ===================== 1. Queue Module =====================
namespace QueueModule {
    struct AirQualityReading {
        int sensorID;
        float reading;
    };

    const int n = 100;
    AirQualityReading queue[n];
    int front = -1, rear = -1;

    bool isempty() { return front == -1 || front > rear; }
    bool isfull() { return rear == n - 1; }
    int size() { return isempty() ? 0 : rear - front + 1; }

    void enqueue() {
        if (isfull()) {
            cout << "Queue Overflow\n";
            return;
        }
        AirQualityReading val;
        cout << "Enter Sensor ID and Reading: ";
        if (!(cin >> val.sensorID >> val.reading)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input!\n";
            return;
        }
        if (front == -1) front = 0;
        queue[++rear] = val;
    }

    void dequeue() {
        if (isempty()) {
            cout << "Queue Underflow\n";
            return;
        }
        cout << queue[front].sensorID << " " << queue[front].reading << "\n";
        if (++front > rear) front = rear = -1;
    }

    void display() {
        if (isempty()) {
            cout << "Queue is empty\n";
            return;
        }
        for (int i = front; i <= rear; i++) {
            cout << "Sensor ID: " << queue[i].sensorID
                 << " Reading: " << queue[i].reading << "\n";
        }
    }

    void menu() {
        int choice;
        do {
            cout << "\n--- Queue Menu ---\n"
                 << "1. Enqueue a reading\n"
                 << "2. Dequeue a reading\n"
                 << "3. Display the queue\n"
                 << "4. Check if empty\n"
                 << "5. Check if full\n"
                 << "6. Display size\n"
                 << "0. Back to main menu\n"
                 << "Enter your choice: ";
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(1000, '\n');
                choice = -1;
            }

            switch (choice) {
                case 1: enqueue(); break;
                case 2: dequeue(); break;
                case 3: display(); break;
                case 4: cout << (isempty() ? "Queue is empty\n" : "Queue is not empty\n"); break;
                case 5: cout << (isfull() ? "Queue is full\n" : "Queue is not full\n"); break;
                case 6: cout << "Queue size is: " << size() << "\n"; break;
                case 0: break;
                default: cout << "Invalid Choice\n";
            }
        } while (choice != 0);
    }
}

// ===================== 2. Stack Module =====================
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
            cout << "Sensor " << ptr->data.sensorId << " - " << ptr->data.message << "\n";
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
                 << "0. Back to main menu\n"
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
                case 2: pop(); break;
                case 3:
                    a = peek();
                    if (a.sensorId != -1) {
                        cout << "Last alert: Sensor " << a.sensorId << " - " << a.message << "\n";
                    }
                    break;
                case 4: display(); break;
                case 5: cout << (isEmpty() ? "Stack is empty.\n" : "Stack is not empty.\n"); break;
                case 6: cout << "Current size of stack: " << size() << "\n"; break;
                case 0: break;
                default: cout << "Invalid Choice! Please try again.\n";
            }
        } while (choice != 0);
    }
}

// ===================== 3. Linked List Module =====================
namespace LinkedListModule {
    struct Sensor {
        int id;
        string location;
        double airQuality;
    };

    struct Node {
        Sensor data;
        Node* next;
    };

    Node* head = NULL;

    void insertAtEnd(const Sensor& s) {
        Node* newnode = new Node;
        newnode->data = s;
        newnode->next = NULL;
        if (head == NULL) {
            head = newnode;
            return;
        }
        Node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newnode;
    }

    bool deleteNode(int key) {
        if (head == NULL) return false;
        if (head->data.id == key) {
            Node* temp = head;
            head = head->next;
            delete temp;
            return true;
        }
        Node* temp = head;
        while (temp->next != NULL && temp->next->data.id != key) {
            temp = temp->next;
        }
        if (temp->next != NULL) {
            Node* del = temp->next;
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
        Node* temp = head;
        while (temp != NULL) {
            cout << "ID: " << temp->data.id
                 << " Location: " << temp->data.location
                 << " Air Quality: " << temp->data.airQuality << "\n";
            temp = temp->next;
        }
    }

    void clearList() {
        while (head != NULL) {
            Node* temp = head;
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
                 << "0. Back to main menu\n"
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
                    cout << "Invalid Air Quality value!\n";
                    continue;
                }
                insertAtEnd(s);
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
                cout << (deleteNode(key) ? "Sensor deleted.\n" : "Sensor not found.\n");
            } else if (choice == 3) {
                display();
            } else if (choice != 0) {
                cout << "Invalid Choice\n";
            }
        } while (choice != 0);
    }
}

// ===================== Main Program =====================
int main() {
    int choice;
    do {
        cout << "\n====================================\n"
             << "   Air Quality Monitoring Desk\n"
             << "====================================\n"
             << "1. Queue\n"
             << "2. Stack\n"
             << "3. Linked List\n"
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
            case 0:
                StackModule::clearStack();
                LinkedListModule::clearList();
                cout << "Program ended.\n";
                break;
            default: cout << "Invalid Choice\n";
        }
    } while (choice != 0);

    return 0;
}
