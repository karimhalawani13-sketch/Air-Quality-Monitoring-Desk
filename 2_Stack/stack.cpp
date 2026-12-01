#include <iostream>
#include <string>
using namespace std;

struct Alert {
    int sensorId;
    string message;
};
struct Node {
    Alert data;
    struct Node *next;
};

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

int main() {
    int choice;
    Alert a;

    do {
        cout << "\n--- Stack Menu ---\n";
        cout << "1. Push an alert\n";
        cout << "2. Pop an alert\n";
        cout << "3. Show last alert (peek)\n";
        cout << "4. Display the stack\n";
        cout << "5. Check if stack is empty\n";
        cout << "6. Size of the stack\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
    cin.clear();
    cin.ignore(1000, '\n');
    choice = 0;  //! el switch hyroo7 3ala el default
} 
        switch (choice) {
        case 1 :               
    cout << "Sensor id: ";
    if (!(cin >> a.sensorId)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid sensor id!" << endl;
        break;   //! yerga3 lel menu men gheir ma y3mel push
    }
    cout << "Message: ";
    cin >> a.message;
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
                if (isEmpty())
                    cout << "Stack is empty." << endl;
                else
                    cout << "Stack is not empty." << endl;
                break;
            case 6:
                cout << "Current size of stack: " << size() << endl;
                break;
            case 7:
            clearStack();
                cout << "Exiting program." << endl;
                break;
            default:
                cout << "Invalid Choice! Please try again." << endl;
        }
    } while (choice != 7);
    return 0;
}
