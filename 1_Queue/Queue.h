#pragma once
#include <iostream>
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
            cout << Arr[front].sensorID << " " << Arr[front].reading << endl;
    }
    void getrear() {
        if (isempty())
            cout << "Queue is empty\n";
        else
            cout << Arr[rear].sensorID << " " << Arr[rear].reading << endl;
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
        int i = front;
        while (true) {
            cout << "Sensor ID: " << Arr[i].sensorID << " Reading: " << Arr[i].reading << endl;
            if (i == rear)
                break;
            i = (i + 1) % n;
        }
    }
};

    
