# Air Quality Monitoring Desk

A C++ console program that manages air quality sensors and their readings. It was built to practice four data structures: queue, stack, linked list and binary search tree.

## What it does

- Sensors are registered with an ID, a location and an air quality value.
- Readings are added to a waiting line and reviewed one at a time, oldest first.
- A reading of 150 or more creates an alert. Alerts are kept so the last one can be shown or undone.
- Sensors can be searched by ID, updated or deleted.
- Sensors can be shown in registration order or sorted by ID.

## How the data structures are used

| Structure          | File            | Purpose                                                  |
| ------------------ | --------------- | -------------------------------------------------------- |
| Queue (circular)   | `Queue.h`       | Readings waiting for review (first in, first out)        |
| Stack              | `Stack.h`       | Acknowledged alerts, last one on top                     |
| Linked list        | `LinkedList.h`  | Sensor records in registration order                     |
| Binary search tree | `BST.h`         | Finds a sensor by ID and shows sensors sorted by ID      |

`main.cpp` contains the menu and connects the four parts together.

## Build and run

Requires a C++11 compiler or newer (for example g++).

Run the commands from the main folder of the repository. The folder names contain spaces, so keep the quotes.

Windows (PowerShell):

```
g++ "MAIN CODE/main.cpp" -o "MAIN CODE/main"
& "MAIN CODE\main.exe"
```

Linux and macOS:

```
g++ "MAIN CODE/main.cpp" -o main
./main
```

Only `main.cpp` is compiled. The header files are included automatically.

## Menu

Type the option number and press Enter. When the program asks for data, type the values on one line separated by spaces.

| Option | Action                                              | Input                          |
| ------ | --------------------------------------------------- | ------------------------------ |
| 1      | Add a new reading (the sensor must be registered)   | `SensorID Reading`             |
| 2      | Review the next reading, create an alert if needed  |                                |
| 3      | Show the waiting readings                           |                                |
| 4      | Show the alerts, newest first                       |                                |
| 5      | Undo the last alert (pop)                           |                                |
| 6      | Show the last alert (peek)                          |                                |
| 7      | Register a sensor                                   | `ID Location AirQuality`       |
| 8      | Delete a sensor                                     | `ID`                           |
| 9      | Search a sensor by ID (BST)                         | `ID`                           |
| 10     | Update a sensor                                     | `ID NewLocation NewAirQuality` |
| 11     | Show the sensors in registration order              |                                |
| 12     | Show the sensors sorted by ID (BST)                 |                                |
| 13     | Exit                                                |                                |

Example:

```
Enter your choice: 7
Enter Sensor ID, Location, Air Quality: 5 Cairo 40
Sensor registered.

Enter your choice: 1
Enter Sensor ID and Reading: 5 200

Enter your choice: 2
Reviewing sensor 5, reading 200
Alert for sensor 5 pushed to stack.

Enter your choice: 4
Alerts (top to bottom):
Sensor 5 - Danger level at Cairo
```

## Rules

- A sensor ID must be a positive number and cannot be used twice.
- Air quality and readings cannot be negative.
- A reading can only be added for a registered sensor.
- A reading of 150 or more creates an alert, a lower reading is reported as normal.
- Registering, deleting and updating a sensor change both the linked list and the BST.
- If a sensor is deleted while its reading is still waiting, the reading is discarded when it is reviewed.
- The waiting line holds up to 100 readings. When it is full the program prints `Queue Overflow`.
- Wrong input (letters instead of numbers, empty structures, unknown IDs) shows a message and returns to the menu.

## Project files

```
MAIN CODE/main.cpp          menu and program logic
1_Queue/Queue.h             circular queue of readings
2_Stack/Stack.h             stack of alerts
3_Linked List/LinkedList.h  list of sensors
4_BST/BST.h                 binary search tree of sensors
Tests/test_cases.md         test cases with expected results
Screenshots/                screenshots of the program running
docs/code_diagram.png       diagram of how the parts work together
```

## Code Diagram

![Code diagram](docs/code_diagram.png)

## Known limitations

- The BST is not balanced. If IDs are added in increasing order it works like a linked list.
- The waiting line holds only 100 readings.
- The data is kept in memory only and is lost when the program closes.
- The location is read as one word, so `Nasr_City` works but `Nasr City` does not.
- Each sensor is stored twice (linked list and BST), so every change is applied to both.

## Tests

The test cases are in `Tests/test_cases.md`. They are run by hand in the order of the groups. Each group has a screenshot in the `Screenshots` folder.
