#include "../1_Queue/Queue.h"
#include "../2_Stack/Stack.h"
#include "../3_Linked List/LinkedList.h"   
// #include "../4_BST/BST.h"           

int main() {
    Queue q;
    Stack s;
    LinkedList sensors ;
    int choice;

    do {
        cout << "\n=== Air Quality Monitoring Desk ===\n";
        cout << "1. Add a new reading (Queue)\n";
        cout << "2. Review next reading (Queue -> Stack)\n";
        cout << "3. Display pending readings\n";
        cout << "4. Display acknowledged alerts (Stack)\n";
        cout << "5. Undo last acknowledged alert (pop)\n";
        cout << "6. Show last acknowledged alert (peek)\n";
       cout << "7. Register a sensor (Linked List)\n";       
        cout << "8. Delete a sensor\n";                       
        cout << "9. Search for a sensor\n";                   
        cout << "10. Update a sensor\n";                      
        cout << "11. Display all sensors\n";                  
        cout << "12. Exit\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        switch (choice) {
            case 1: {
                AirQualityReading r;
                cout << "Enter Sensor ID and Reading: ";
                if (!(cin >> r.sensorID >> r.reading)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid input!" << endl;
                    break;
                }
                if (r.sensorID <= 0 || r.reading < 0){
                    cout << "Sensor Id must be Positive and reading cannot be negative! " << endl;
                    break;
                }
                if (sensors.SearchNode(r.sensorID) == NULL) {
                    cout << "Sensor is not registered!" << endl;
                    break;
                }
                q.enqueue(r);
                break;
            }
            case 2: {
                AirQualityReading r = q.dequeue();
                if (r.sensorID == -1) break;
                cout << "Reviewing sensor " << r.sensorID << ", reading " << r.reading << endl;
                struct node* n = sensors.SearchNode(r.sensorID);
                if (n == NULL) {
                    cout << "Sensor no longer registered, reading discarded." << endl;
                    break;
                }
                n->data.airQuality = r.reading;
                if (r.reading >= 150) {
                    Alert a;
                    a.sensorId = r.sensorID;
                    a.message = "Danger level" + n->data.location;
                    s.push(a);
                } else {
                    cout << "Reading is normal, no alert." << endl;
                }
                break;
            }
            case 3: q.display(); break;
            case 4: s.display(); break;
            case 5: s.pop(); break;
            case 6: {
                Alert a = s.peek();
                if (a.sensorId != -1)
                    cout << "Last alert: Sensor " << a.sensorId << " - " << a.message << endl;
                break;
            }
            case 7:{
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
                if (sensors.SearchNode(sn.id) != NULL) {
                    cout << "Sensor ID already exists!" << endl;
                    break;
                }
                sensors.InsertAtEnd(sn);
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
                if (sensors.SearchNode(id) == NULL) {
                    cout << "Sensor not found." << endl;
                    break;
                }
                sensors.DeleteNode(id);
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
                struct node* n = sensors.SearchNode(id);
                if (n == NULL)
                    cout << "Sensor not found." << endl;
                else
                    cout << "ID: " << n->data.id << " Location: " << n->data.location
                         << " Air Quality: " << n->data.airQuality << endl;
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
                if (sensors.SearchNode(id) == NULL) {
                    cout << "Sensor not found." << endl;
                    break;
                }
                sensors.UpdateNode(id, loc, aq);
                cout << "Sensor updated." << endl;
                break;
            }
            case 11: sensors.display(); break;                 
            case 12:                                           
                s.clearStack();
                sensors.ClearList();                          
                cout << "Exiting program." << endl;
             break;
            default: cout << "Invalid Choice! Please try again." << endl;
        }
    } while (choice != 12);

    return 0;
}



