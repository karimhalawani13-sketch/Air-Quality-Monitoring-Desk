#pragma once
#include<iostream>
#include<string>
using namespace std;
struct Sensor { 
    int id; string location; double airQuality; 
};
struct node { 
    Sensor data; struct node *next; 
};
struct LinkedList {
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
    if (head == NULL)
     {
        cout << "List is Empty." << endl; 
    return;  }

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
        else {
            cout << "Sensor not found."<<endl;
        }
    
}

struct node* SearchNode(int key) {
struct node *temp = head;
while (temp != NULL) {
if (temp->data.id == key) 
return temp;
temp = temp->next;
}
return NULL;
}

void UpdateNode(int key, string loc, double aq) {
    struct node *n = SearchNode(key);
    if (n == NULL) {
  cout << "Sensor not found." << endl; return; }
    n->data.location = loc;
    n->data.airQuality = aq;
}

int size() {
        int count = 0;
        struct node *temp = head;
        while (temp != NULL) 
        { count++;
        temp = temp->next; 
        }
        return count;
    }

void display() {
    if (head == NULL)
    {
        cout <<"No sensors registered."<<endl;
        return;
    }
    struct node *temp = head;
    while (temp != NULL) {
        cout << "ID: " << temp->data.id
             << " Location: " << temp->data.location
             << " Air Quality: " << temp->data.airQuality
             << endl;
        temp = temp->next;
    }
}

void ClearList()
 {
    while (head != NULL){
        struct node *temp = head;
        head = head->next;
        delete temp ;
        
    }
 }


};