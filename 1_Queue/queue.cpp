#pragma once
#include <iostream>
using namespace std;

struct AirQualityReading
{
    int sensorID;
    float reading;
};

struct Queue
{
    static const int n = 100;
    AirQualityReading Arr[n];
    int front = -1, rear = -1;

    void enqueue(AirQualityReading val)
    {
        if (isfull())
            cout << "Queue Overflow" << endl;
        else
        {
            if (isempty())
            {
                front = 0;
                rear = 0;
            }
            else
                rear = (rear + 1) % n;

            Arr[rear] = val;
        }
    }

    AirQualityReading dequeue()
    {
        if (isempty())
        {
            cout << "Queue Underflow" << endl;
            AirQualityReading empty = {-1, 0};
            return empty;
        }

        AirQualityReading val = Arr[front];

        if (front == rear)
        {
            front = -1;
            rear = -1;
        }
        else
            front = (front + 1) % n;

        return val;
    }

    bool isempty()
    {
        return front == -1;
    }

    bool isfull()
    {
        return (rear + 1) % n == front;
    }

    void peek()
    {
        if (isempty())
            cout << "Queue is empty" << endl;
        else
            cout << Arr[front].sensorID << " "
                 << Arr[front].reading << endl;
    }

    void getrear()
    {
        if (isempty())
            cout << "Queue is empty" << endl;
        else
            cout << Arr[rear].sensorID << " "
                 << Arr[rear].reading << endl;
    }

    int size()
    {
        if (isempty())
            return 0;
        if (rear >= front)
            return rear - front + 1;
        else
            return n - front + rear + 1;
    }

    void display()
    {
        if (isempty())
            cout << "Queue is empty" << endl;
        else
        {
            int i = front;
            while (true)
            {
                cout << "Sensor ID: " << Arr[i].sensorID
                     << " Reading: " << Arr[i].reading << endl;

                if (i == rear)
                    break;

                i = (i + 1) % n;
            }
        }
    }
};