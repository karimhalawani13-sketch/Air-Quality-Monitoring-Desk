#include<iostream>
#include<string>
using namespace std;
struct Sensor { 
    int id; string location; double airQuality; 
};
struct node { 
    Sensor data; struct node *next; 
};
struct node *head = NULL;
void InsertAtEnd(Sensor s) {
    struct node *newnode;
    newnode = new node; 
    newnode->data = s;
    newnode->next = NULL;
    if (head == NULL) {
        head = newnode;
        return;
    }
    struct node *temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newnode;
}
void DeleteNode(int key) {
    if (head == NULL) return;
    if (head->data.id == key) {
        struct node *temp = head;
        head = head->next;
        delete temp;
        return;
    }
    struct node *temp = head;
    while (temp->next != NULL && temp->next->data.id != key) {
        temp = temp->next;
    }
    if (temp->next != NULL) {
        struct node *del = temp->next;
        temp->next = temp->next->next;
        delete del;
    }
}
void display() {
    struct node *temp = head;
    while (temp != NULL) {
        cout << "ID: " << temp->data.id
             << " Location: " << temp->data.location
             << " Air Quality: " << temp->data.airQuality
             << endl;
        temp = temp->next;
    }
}
int main() {
    Sensor s1 = {101, "Cairo", 42.5};
    Sensor s2 = {102, "Alexandria", 28.0};
    Sensor s3 = {103, "Giza", 55.2};

    InsertAtEnd(s1);
    InsertAtEnd(s2);
    InsertAtEnd(s3);
    display();
    DeleteNode(102);
    display();
    return 0;
}

