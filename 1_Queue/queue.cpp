#include <iostream>
#include <iomanip>
using namespace std;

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

int main() {
    Queue q;
    int ch;
    Reading r;
    do {
        cout << "\n===== Sensor Queue Menu =====\n";
        cout << "1. Enqueue\n";
        cout << "2. Dequeue\n";
        cout << "3. Front\n";
        cout << "4. Rear\n";
        cout << "5. Display\n";
        cout << "6. Size\n";
        cout << "7. Status\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> ch;
        if (ch == 1) {
            if (q.isfull()) {
                cout << "Queue Overflow\n";
            } else {
                cout << "Sensor ID: "; cin >> r.sensorID;
                cout << "Reading: ";   cin >> r.reading;
                q.enqueue(r);
            }
        } else if (ch == 2) {
            r = q.dequeue();
            if (r.sensorID != -1)
                cout << "Dequeued: " << r.sensorID << " (" << r.reading << ")\n";
        } else if (ch == 3) q.peek();
        else if (ch == 4) q.getrear();
        else if (ch == 5) q.DisplayQueue();
        else if (ch == 6) cout << "Size: " << q.QueueSize() << endl;
        else if (ch == 7) cout << "Empty: " << (q.isempty() ? "Yes" : "No")
                               << " | Full: " << (q.isfull() ? "Yes" : "No") << endl;
        else if (ch != 0) cout << "Invalid choice!\n";
    } while (ch != 0);
    return 0;
}