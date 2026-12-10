#include "../1_Queue/Queue.h"
#include "../2_Stack/Stack.h"
#include "../3_Linked List/LinkedList.h"
#include "../4_BST/BST.h"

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
           