#include <iostream>
using namespace std;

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
    cin >> val.sensorID >> val.reading;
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

int main() {
    int choice;
    do {
        cout << "\nAir Quality Monitoring Desk\n"
             << "1. Enqueue a reading\n"
             << "2. Dequeue a reading\n"
             << "3. Display the queue\n"
             << "4. Check if empty\n"
             << "5. Check if full\n"
             << "6. Display size\n"
             << "7. Exit\n"
             << "Enter your choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        switch (choice) {
            case 1: enqueue(); break;
            case 2: dequeue(); break;
            case 3: display(); break;
            case 4: cout << (isempty() ? "Queue is empty\n" : "Queue is not empty\n"); break;
            case 5: cout << (isfull() ? "Queue is full\n" : "Queue is not full\n"); break;
            case 6: cout << "Queue size is: " << size() << "\n"; break;
            case 7: cout << "Program ended\n"; break;
            default: cout << "Invalid Choice\n";
        }
    } while (choice != 7);
    return 0;
}