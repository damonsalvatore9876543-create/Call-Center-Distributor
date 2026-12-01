# Call Center Call Distributor

A console-based call center simulator written in C++ that demonstrates **queue** and **heap (priority queue)** data structures implemented from scratch, without using the C++ Standard Template Library.

## Overview

The program models a small call center with a fixed number of agents. Incoming calls are stored in one of two waiting structures depending on their type, and are handed to agents according to priority rules:

- **Regular calls** are stored in a FIFO queue — the longest-waiting caller is served first.
- **Urgent calls** are stored in a max-heap — urgent calls are always served before regular calls.

When an agent becomes free, the dispatcher takes the next urgent call if any exist; otherwise it takes the oldest regular call.

## Data Structures

All structures are built manually on fixed-size arrays.

### Queue (regular calls)
A simple array-based queue.

| Operation | Implementation | Complexity |
|---|---|---|
| `enqueue` | append at the tail | O(1) |
| `dequeue` | remove the head, shift remaining elements left | O(n) |

### Binary Max-Heap (urgent calls)
A heap stored in an array, where the children of index `i` live at `2i + 1` and `2i + 2`.

| Operation | Implementation | Complexity |
|---|---|---|
| `pushUrgent` | insert at the end, sift up toward the root | O(log n) |
| `popUrgent` | take the root, move the last element to the root, sift down | O(log n) |

Ordering is decided by `comesFirst()`: higher urgency wins, and when two calls have the same urgency the smaller call ID wins. This makes the heap stable in practice, so equally urgent callers are served in the order they arrived.

### Supporting structures
- `agents[]` — a fixed array of agent records, each holding a busy flag and the call currently being handled.
- `completedCalls[]` — a log of every finished call, used for the statistics report.

## Call Record

Each call stores:

| Field | Meaning |
|---|---|
| `id` | unique sequential call number |
| `name` | caller name |
| `urgency` | 1 for urgent calls, 0 for regular calls |
| `arrivalTime` | logical time the call entered the system |
| `startTime` | logical time an agent picked it up |
| `agentNumber` | the agent who handled it |

Time is tracked with a logical counter (`currentTime`) that advances on every event rather than using real clock time. Waiting time for a call is `startTime - arrivalTime`.

## Features

1. **Add regular call** — queued in FIFO order.
2. **Add urgent call** — pushed into the priority heap.
3. **Assign the next call to a free agent** — finds the first free agent, then serves urgent calls before regular ones.
4. **Finish a call** — frees the chosen agent and moves the call into the completed log.
5. **Show waiting calls** — lists urgent calls in priority order and regular calls in arrival order.
6. **Show agents** — displays which agents are free and which call each busy agent is on.
7. **Show completed calls** — prints a history of handled calls with their waiting times and the average waiting time across all completed calls.

Input is validated: menu choices and agent numbers must fall inside the allowed range, non-numeric input is rejected and re-prompted, and caller names cannot be empty.

> Note: listing urgent calls in priority order drains the heap to read it, so the function takes a backup of the array first and restores it afterwards. This keeps the heap intact after display.

## Configuration

Two constants at the top of the file control the limits:

```cpp
const int MAX_CALLS = 100;   // maximum calls the system can track
const int NUM_AGENTS = 7;    // number of agents in the call center
```

## Build and Run

```bash
g++ -o callcenter dsaproject2.cpp
./callcenter
```

Or with any C++ compiler of your choice:

```bash
clang++ -std=c++17 -o callcenter dsaproject2.cpp
./callcenter
```

## Sample Session

```
===== CALL CENTER DISTRIBUTOR =====
There are 7 agents.

----- MENU -----
1. Add regular call
2. Add urgent call
3. Assign the next call to a free agent
4. Finish a call
5. Show waiting calls
6. Show agents
7. Show completed calls
0. Exit
Your choice: 1
Caller name: Ahmed
  Call #1 added to the REGULAR queue.

Your choice: 2
Caller name: Sara
  Call #2 added to the URGENT heap.

Your choice: 3
  Call #2 given to Agent 1.

Your choice: 3
  Call #1 given to Agent 2.

Your choice: 4
Agent no.: 1
  Agent 1 finished call #2.
```

Call #2 is served first even though call #1 arrived earlier, because urgent calls take priority.

## Project Structure

```
.
├── dsaproject2.cpp    # complete program
└── README.md
```

## Possible Extensions

- Replace the O(n) `dequeue` shift with a circular buffer for O(1) removal.
- Allow multiple urgency levels so the heap orders by real severity instead of a single urgent flag.
- Track call duration and report agent workload statistics.
- Persist the completed-call log to a file between runs.
