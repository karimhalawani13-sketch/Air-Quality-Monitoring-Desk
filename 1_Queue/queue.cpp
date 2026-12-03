#include <iostream>
using namespace std;

struct AirQualityReading
{
int sensorID ; float reading;
};
const int n = 100;
AirQualityReading queue[n];
int front = -1, rear = -1;

void enqueue()
{
AirQualityReading val;
if (rear == n - 1)
cout << "Queue Overflow" << endl;
else
{
if (front == -1)
front = 0;
cout << "Enter Sensor ID and Reading: ";
cin >> val.sensorID >> val.reading;
rear++;
queue[rear] = val;
}
}

void dequeue()
{
if (front == -1 || front > rear)
cout << "Queue Underflow" << endl;
else
{
cout << queue[front].sensorID << " "
<< queue[front].reading << endl;
front++;
}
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
cout << queue[front].sensorID << " "
<< queue[front].reading << endl;
}

void getrear()
{
if (isempty())
cout << "Queue is empty" << endl;
else
cout << queue[rear].sensorID << " "
<< queue[rear].reading << endl;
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
cout << "Sensor ID: " << queue[i].sensorID << " Reading: " << queue[i].reading << endl;
}
}
}

int main()
{
int choice;

do
{
<<<<<<< HEAD
    cout << "\nAir Quality Monitoring Desk" << endl;
    cout << "1. enqueue a reading" << endl;
    cout << "2. dequeue a reading" << endl;
    cout << "3. Display the queue" << endl;
    cout << "4. Check if empty" << endl;
    cout << "5. Check if full" << endl;
    cout << "6. Display size" << endl;
    cout << "7. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
=======
cout << "\nAir Quality Monitoring Desk" << endl;
cout << "1. Insert a reading" << endl;
cout << "2. Delete a reading" << endl;
cout << "3. Display the queue" << endl;
cout << "4. Check if empty" << endl;
cout << "5. Check if full" << endl;
cout << "6. Display size" << endl;
cout << "7. Exit" << endl;
cout << "Enter your choice: ";
cin >> choice;
>>>>>>> ca92a0d6c74219a03e494741756b888489937cee

switch (choice)
{
case 1:
    enqueue();
    break;

case 2:
    dequeue();
    break;

case 3:
    display();
    break;

case 4:
    if (isempty())
        cout << "Queue is empty" << endl;
    else
        cout << "Queue is not empty" << endl;
    break;

case 5:
    if (isfull())
        cout << "Queue is full" << endl;
    else
        cout << "Queue is not full" << endl;
    break;

case 6:
    cout << "Queue size is: " << size() << endl;
    break;

case 7:
    cout << "Program ended" << endl;
    break;

default:
    cout << "Invalid Choice" << endl;
}
} while (choice != 7);

//new queue
return 0;
}

