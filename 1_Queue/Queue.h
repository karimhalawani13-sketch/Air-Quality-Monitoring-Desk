#pragma once
#include <iostream>
using namespace std;

struct AirQualityReading
{
int sensorID ; float reading;
};
struct Queue{
static const int n = 100;
AirQualityReading Arr[n];
int front = -1, rear = -1;

void enqueue(AirQualityReading val)
{

if (rear == n - 1)
cout << "Queue Overflow" << endl;
else
{
if (front == -1)
front = 0; 
rear++;
Arr[rear] = val;
}
}

AirQualityReading dequeue()
{
if (front == -1 || front > rear)
{
cout << "Queue Underflow" << endl;
AirQualityReading empty = {-1 , 0};
return empty ;
}
return Arr[front++] ;
}

bool isempty()
{
if (front == -1 || front > rear)
return true;
else
return false;
}

bool isfull()
{
if (rear == n - 1)
return true;
else
return false;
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
else
return rear - front + 1;
}

void display()
{
if (isempty())
cout << "Queue is empty" << endl;
else
{
for (int i = front; i <= rear; i++)
{
cout << "Sensor ID: " << Arr[i].sensorID << " Reading: " << Arr[i].reading << endl;
}
}
}

};