#pragma once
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
struct Stack{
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

};