#include <iostream>
#include <limits>
#include <string>
#include "Queue.h"

using namespace std;

struct Reading {
    int sensorId;
    double value;
    string timestamp;
    string status;
};

void printReading(const Reading& r) {
    cout << r.sensorId << " | " << r.value << " | "
         << r.timestamp << " | " << r.status << endl;
}

bool badInput() {
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input.\n";
        return true;
    }
    return false;
}

void displayPendingReadings(const Queue<Reading>& q) {
    if (q.isEmpty()) {
        cout << "Queue is empty\n";
        return;
    }
    q.forEach(printReading);
}

void queueMenu(Queue<Reading>& q) {
    int choice = -1;
    Reading r;
    do {
        cout << "\n1. Add new reading (enqueue)\n"
             << "2. Review next reading (dequeue)\n"
             << "3. Peek next reading\n"
             << "4. Display all pending readings\n"
             << "5. Show count\n"
             << "0. Exit\n"
             << "Choice: ";
        cin >> choice;
        if (badInput()) { choice = -1; continue; }

        if (choice == 1) {
            cout << "Sensor ID: ";
            cin >> r.sensorId;
            if (badInput()) continue;

            cout << "AQI value: ";
            cin >> r.value;
            if (badInput()) continue;

            cout << "Time: ";
            getline(cin >> ws, r.timestamp);
            r.status = "pending";

            if (r.value < 0) {
                cout << "AQI can't be negative.\n";
            } else {
                q.enqueue(r);
                cout << "Reading added.\n";
            }
        } else if (choice == 2) {
            if (q.dequeue(r)) {
                r.status = "reviewed";
                cout << "Reviewed sensor " << r.sensorId
                     << " AQI " << r.value
                     << " [" << r.status << "]\n";
            } else {
                cout << "No readings to review.\n";
            }
        } else if (choice == 3) {
            if (q.peek(r)) {
                cout << "Next: sensor " << r.sensorId
                     << " AQI " << r.value << endl;
            } else {
                cout << "Queue is empty.\n";
            }
        } else if (choice == 4) {
            displayPendingReadings(q);
        } else if (choice == 5) {
            cout << "Count: " << q.size() << endl;
        } else if (choice != 0) {
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

int main() {
    Queue<Reading> q;
    cout << "\n+==============================================+\n"
         << "|  Air Quality Monitoring Desk  (#75)          |\n"
         << "|  Readings Awaiting Review     [Queue]        |\n"
         << "+==============================================+\n";
    queueMenu(q);
    return 0;
}
