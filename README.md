# Air Quality Monitoring Desk

A C++ Data Structures project that simulates an **Air Quality Monitoring Desk** using four core data structures combined in [MAIN CODE/fullProject.cpp](MAIN%20CODE/fullProject.cpp):

- **Circular Queue** — buffers incoming sensor readings waiting to be reviewed (FIFO).
- **Stack** — stores acknowledged danger alerts (`reading >= 150`) in LIFO order for quick inspection and undo.
- **Singly Linked List** — maintains registered sensors in their original registration order.
- **Binary Search Tree (BST)** — indexes registered sensors by `id` for fast search, update, deletion, and sorted display.

---

## How the System Works

```mermaid
flowchart LR
    Reg["Register Sensor (Option 7)"] --> LL["Linked List (Registration Order)"]
    Reg --> BST["BST (Sorted & Fast Lookup by ID)"]
    Read["Add Reading (Option 1)"] -->|"Sensor exists in BST"| Q["Circular Queue (Pending Readings)"]
    Q -->|"Review Next Reading (Option 2)"| Upd["Update airQuality in BST & Linked List"]
    Upd -->|"reading >= 150"| S["Stack (Danger Alerts)"]
```

1. **Sensor Registration**: Every sensor (`id`, `location`, `airQuality`) is stored in both `LinkedList` (for registration order) and `BST` (for fast ID lookup and sorted output). Duplicate or non-positive IDs and negative air quality values are rejected.
2. **Incoming Readings**: Readings (`sensorID`, `reading`) are only accepted into `Queue` if the sensor is already registered in `BST`, `sensorID > 0`, and `reading >= 0`.
3. **Review & Alerting**: Reviewing a reading dequeues it from `Queue`, updates the sensor's `airQuality` in both `BST` and `LinkedList`, and if `reading >= 150`, pushes an `Alert` (`"Danger level at <location>"`) onto `Stack`.

---

## Project Structure

- [MAIN CODE/fullProject.cpp](MAIN%20CODE/fullProject.cpp) — Complete single-file implementation combining all four data structures and the interactive menu.
- [1_Queue/](1_Queue/) — Queue module (`Queue.h`, `queue.cpp`).
- [2_Stack/](2_Stack/) — Stack module (`Stack.h`, `stack.cpp`).
- [3_Linked List/](3_Linked%20List/) — Linked List module (`LinkedList.h`, `linked_list.cpp`).
- [4_BST/](4_BST/) — BST module (`BST.h`, `bst.cpp`).
- [testing.cpp](testing.cpp) — Modular test driver including the four headers.

---

## Data Structures Breakdown (`fullProject.cpp`)

### 1. Circular Queue (`Queue`)
- **Data type**: `struct Reading { int sensorID; float reading; };`
- **Storage**: Fixed-size circular array `Arr[100]` with `front = -1`, `rear = -1`.
- **Operations**:
  - `isempty()` — returns `true` when `front == -1` ($O(1)$).
  - `isfull()` — returns `true` when `(rear + 1) % n == front` ($O(1)$).
  - `enqueue(Reading val)` — inserts at `(rear + 1) % n`, handles overflow ($O(1)$).
  - `dequeue()` — removes and returns `Arr[front]`, resets `front = rear = -1` when the last element is removed, or returns `{-1, 0}` on underflow ($O(1)$).
  - `peek()` / `getrear()` — prints the front / rear reading ($O(1)$).
  - `QueueSize()` — calculates active element count across wrap-around ($O(1)$).
  - `DisplayQueue()` — prints all pending readings from `front` to `rear` ($O(k)$).

### 2. Stack (`Stack`)
- **Data type**: `struct Alert { int sensorId; string message; };`
- **Storage**: Singly linked nodes (`struct Node { Alert data; Node* next; };`) with `top = NULL`.
- **Operations**:
  - `isEmpty()` — checks `top == NULL` ($O(1)$).
  - `size()` — counts nodes from `top` ($O(k)$).
  - `push(Alert a)` — inserts a new alert at `top` ($O(1)$).
  - `pop()` — removes the latest alert from `top` (undo) with underflow check ($O(1)$).
  - `peek()` — returns `top->data`, or `{-1, ""}` if empty ($O(1)$).
  - `display()` — prints alerts from top to bottom ($O(k)$).
  - `clearStack()` — frees all allocated stack nodes on exit ($O(k)$).

### 3. Singly Linked List (`LinkedList`)
- **Data type**: `struct Sensor { int id; string location; double airQuality; };`
- **Storage**: Linked nodes (`struct node { Sensor data; node* next; };`) with `head = NULL`.
- **Operations**:
  - `InsertAtEnd(Sensor s)` — appends a sensor at the end to preserve registration order ($O(k)$).
  - `DeleteNode(int key)` — deletes a sensor by `id` ($O(k)$).
  - `SearchNode(int key)` — returns `node*` matching `id`, or `NULL` ($O(k)$).
  - `UpdateNode(int key, string loc, double aq)` — updates `location` and `airQuality` ($O(k)$).
  - `size()` / `display()` / `ClearList()` — counts, prints in registration order, and frees memory on exit ($O(k)$).

### 4. Binary Search Tree (`BST`)
- **Data type**: `struct TreeNode { Sensor data; TreeNode *left, *right; };` with `rootNode = NULL`, ordered by `Sensor.id`.
- **Operations**:
  - `insert(Sensor s)` / `insertNode(...)` — inserts by `id` and ignores duplicate IDs ($O(h)$).
  - `search(int id)` / `searchByID(...)` / `findSensorByID(...)` — binary search by `id` ($O(h)$).
  - `remove(int id)` / `deleteNode(...)` — handles leaf, single-child, and two-child cases using inorder successor (`getSuccessor`) ($O(h)$).
  - `display()` / `DisplayBSTInorder(...)` — prints sensors sorted in ascending order of `id` ($O(k)$).
  - `DisplayBSTPreorder(...)` — prints sensors in preorder traversal ($O(k)$).
  - `clear()` / `clearTree(...)` — post-order memory cleanup on exit ($O(k)$).

---

## Interactive Menu Options

| Option | Action | Data Structures Used |
|---|---|---|
| `1` | Add a new reading (`sensorID > 0`, `reading >= 0`, registered sensor only) | `BST` + `Queue` |
| `2` | Review next reading, update sensor AQI, push alert if `reading >= 150` | `Queue` + `BST` + `LinkedList` + `Stack` |
| `3` | Display pending readings | `Queue` |
| `4` | Display acknowledged alerts | `Stack` |
| `5` | Undo last acknowledged alert (`pop`) | `Stack` |
| `6` | Show last acknowledged alert (`peek`) | `Stack` |
| `7` | Register a new sensor (`id > 0`, `airQuality >= 0`, unique ID) | `LinkedList` + `BST` |
| `8` | Delete a sensor by ID | `LinkedList` + `BST` |
| `9` | Search for a sensor by ID | `BST` |
| `10` | Update sensor location and air quality | `BST` + `LinkedList` |
| `11` | Display sensors in registration order | `LinkedList` |
| `12` | Display sensors sorted by ID | `BST` |
| `13` | Free all dynamic memory (`clearStack`, `ClearList`, `clear`) and exit | `Stack` + `LinkedList` + `BST` |

---

## Compile & Run

```bash
g++ -std=c++17 "MAIN CODE/fullProject.cpp" -o fullProject
./fullProject
```
