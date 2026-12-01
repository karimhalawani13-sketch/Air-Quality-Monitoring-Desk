#include <iostream>
#include "Queue.h"

using namespace std;

void printValue(const double& val) {
    cout << "AQI: " << val << endl;
}

void queueMenu(Queue<double>& q) {
    int choice = -1;
    double aqiValue;

    do {
        cout << "\n1. Add new reading (Enqueue)\n"
             << "2. Review next reading (Dequeue)\n"
             << "3. Peek next reading\n"
             << "4. Display all pending readings\n"
             << "5. Show count\n"
             << "0. Exit\n"
             << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter AQI value: ";
            cin >> aqiValue;

            if (aqiValue < 0) {
                cout << "AQI can't be negative.\n";
            } else {
                q.enqueue(aqiValue);
                cout << "Reading added.\n";
            }
        } 
        else if (choice == 2) {
            if (q.dequeue(aqiValue)) {
                cout << "Reviewed AQI: " << aqiValue << endl;
            } else {
                cout << "Queue is empty, no readings to review.\n";
            }
        } 
        else if (choice == 3) {
            if (q.peek(aqiValue)) {
                cout << "Next AQI to review: " << aqiValue << endl;
            } else {
                cout << "Queue is empty.\n";
            }
        } 
        else if (choice == 4) {
            if (q.isEmpty()) {
                cout << "Queue is empty.\n";
            } else {
                q.forEach(printValue);
            }
        } 
        else if (choice == 5) {
            cout << "Pending readings count: " << q.size() << endl;
        } 
        else if (choice != 0) {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

int main() {
    Queue<double> q;
    cout << "\n==============================================\n"
         << "  Air Quality Monitoring Desk (#75)\n"
         << "  Readings Awaiting Review [Queue]\n"
         << "==============================================\n";
    
    queueMenu(q);
    return 0;
}