#include <iostream>
#include <string>
using namespace std;

struct Reading {
    int sensorId;
    double value;
    string timestamp;
    string status;
};

const int MAX = 100;
Reading items[MAX]; 
int count = 0; 

bool badInput() {
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input.\n";
        return true;
    }
    return false;
}

void enqueue(Reading r) {
    items[count] = r;
    count++;
}

// شيل أول عنصر وزحّف الباقي خطوة لقدام
void removeFirst() {
    for (int i = 0; i < count - 1; i++) {
        items[i] = items[i + 1];
    }
    count--;
}

int main() {
    cout << "\n+==============================================+\n"
         << "|  Air Quality Monitoring Desk  (#75)          |\n"
         << "|  Readings Awaiting Review     [Queue]        |\n"
         << "+==============================================+\n";

    int choice = -1;
    Reading r;

    while (choice != 0) {
        cout << "\n1. Add new reading (enqueue)\n"
             << "2. Review next reading (dequeue)\n"
             << "3. Peek next reading\n"
             << "4. Display all pending readings\n"
             << "5. Show count\n"
             << "0. Exit\n"
             << "Choice: ";
        cin >> choice;
        if (badInput()) {
            choice = -1;
            continue;
        }

        if (choice == 1) {
            cout << "Sensor ID: ";
            cin >> r.sensorId;
            if (badInput()) continue;

            cout << "AQI value: ";
            cin >> r.value;
            if (badInput()) continue;

            cout << "Time: ";
            cin.ignore();
            getline(cin, r.timestamp);
            r.status = "pending";

            if (r.value < 0) {
                cout << "AQI can't be negative.\n";
            } else if (count == MAX) {
                cout << "Queue is full.\n";
            } else {
                enqueue(r);
                cout << "Reading added.\n";
            }
        }
        else if (choice == 2) {
            if (count == 0) {
                cout << "No readings to review.\n";
            } else {
                r = items[0];
                r.status = "reviewed";
                removeFirst();
                cout << "Reviewed sensor " << r.sensorId
                     << " AQI " << r.value
                     << " [" << r.status << "]\n";
            }
        }
        else if (choice == 3) {
            if (count == 0) {
                cout << "Queue is empty.\n";
            } else {
                cout << "Next: sensor " << items[0].sensorId
                     << " AQI " << items[0].value << endl;
            }
        }
        else if (choice == 4) {
            if (count == 0) {
                cout << "Queue is empty\n";
            } else {
                for (int i = 0; i < count; i++) {
                    cout << items[i].sensorId << " | " << items[i].value << " | "
                         << items[i].timestamp << " | " << items[i].status << endl;
                }
            }
        }
        else if (choice == 5) {
            cout << "Count: " << count << endl;
        }
        else if (choice != 0) {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}

