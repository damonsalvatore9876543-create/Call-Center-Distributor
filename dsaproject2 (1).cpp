#include <iostream>
#include <string>
using namespace std;

const int MAX_CALLS = 100;
const int NUM_AGENTS = 7;

struct Call {
    int id = 0;
    string name = "";
    int urgency = 0;
    int arrivalTime = 0;
    int startTime = 0;
    int agentNumber = 0;
};

struct Agent {
    bool busy = false;
    Call call;
};



Call regularQueue[MAX_CALLS];
int regularCount = 0;

Call urgentHeap[MAX_CALLS];
int urgentCount = 0;

Agent agents[NUM_AGENTS];

Call completedCalls[MAX_CALLS];
int completedCount = 0;

int nextId = 1;
int currentTime = 0;

void enqueue(Call c) {
    regularQueue[regularCount] = c;
    regularCount++;
}

Call dequeue() {
    Call first = regularQueue[0];
    for (int i = 0; i < regularCount - 1; i++) {
        regularQueue[i] = regularQueue[i + 1];
    }
    regularCount--;
    return first;
}

bool comesFirst(Call a, Call b) {
    if (a.urgency != b.urgency) {
        return a.urgency > b.urgency;
    }
    return a.id < b.id;
}

void pushUrgent(Call c) {
    urgentHeap[urgentCount] = c;
    int i = urgentCount;
    urgentCount++;

    while (i > 0) {
        int parent = (i - 1) / 2;
        if (comesFirst(urgentHeap[i], urgentHeap[parent])) {
            Call temp = urgentHeap[i];
            urgentHeap[i] = urgentHeap[parent];
            urgentHeap[parent] = temp;
            i = parent;
        } else {
            break;
        }
    }
}

Call popUrgent() {
    Call top = urgentHeap[0];
    urgentCount--;
    urgentHeap[0] = urgentHeap[urgentCount];

    int i = 0;
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int best = i;

        if (left < urgentCount && comesFirst(urgentHeap[left], urgentHeap[best])) {
            best = left;
        }
        if (right < urgentCount && comesFirst(urgentHeap[right], urgentHeap[best])) {
            best = right;
        }
        if (best == i) {
            break;
        }

        Call temp = urgentHeap[i];
        urgentHeap[i] = urgentHeap[best];
        urgentHeap[best] = temp;
        i = best;
    }
    return top;
}

int readNumber(string message, int low, int high) {
    int number;
    while (true) {
        cout << message;
        cin >> number;
        if (cin.fail()) {
            cin.clear();
            number = low - 1;
        }
        cin.ignore(1000, '\n');

        if (number >= low && number <= high) {
            return number;
        }
        cout << "  Please enter a number from " << low << " to " << high << ".\n";
    }
}

string readText(string message) {
    string text = "";
    while (text == "") {
        cout << message;
        getline(cin, text);
        if (text == "") {
            cout << "  This cannot be empty.\n";
        }
    }
    return text;
}

void addCall(bool isUrgent) {
    if (nextId > MAX_CALLS) {
        cout << "  Call limit reached.\n";
        return;
    }

    Call c;
    c.id = nextId;
    nextId++;
    c.name = readText("Caller name: ");
    // Urgent calls use a fixed priority; no urgency level is requested.
    c.urgency = isUrgent ? 1 : 0;
    c.arrivalTime = currentTime;
    currentTime++;

    if (isUrgent) {
        pushUrgent(c);
        cout << "  Call #" << c.id << " added to the URGENT heap.\n";
    } else {
        enqueue(c);
        cout << "  Call #" << c.id << " added to the REGULAR queue.\n";
    }
}


int findFreeAgent() {
    for (int i = 0; i < NUM_AGENTS; i++) {
        if (agents[i].busy == false) {
            return i;
        }
    }
    return -1;
}

void assignCall() {
    int a = findFreeAgent();
    if (a == -1) {
        cout << "  All agents are busy.\n";
        return;
    }
    if (urgentCount == 0 && regularCount == 0) {
        cout << "  No calls are waiting.\n";
        return;
    }

    Call c;
    if (urgentCount > 0) {
        c = popUrgent();
    } else {
        c = dequeue();
    }

    c.startTime = currentTime;
    currentTime++;
    c.agentNumber = a + 1;
    agents[a].busy = true;
    agents[a].call = c;

    cout << "  Call #" << c.id << " given to Agent " << c.agentNumber << ".\n";
}

void finishCall() {
    int number = readNumber("Agent no.: ", 1, NUM_AGENTS);
    int a = number - 1;

    if (agents[a].busy == false) {
        cout << "  Agent " << number << " has no call right now.\n";
        return;
    }

    completedCalls[completedCount] = agents[a].call;
    completedCount++;
    cout << "  Agent " << number << " finished call #" << agents[a].call.id << ".\n";
    agents[a].busy = false;
    currentTime++;
}


void printCall(Call c) {
    cout << "  #" << c.id << " | " << c.name << "\n";
}

void showWaitingCalls() {
    cout << "\n--- Urgent calls (most urgent first) ---\n";
    if (urgentCount == 0) {
        cout << "  none\n";
    } else {

        Call backup[MAX_CALLS];
        int backupCount = urgentCount;
        for (int i = 0; i < urgentCount; i++) {
            backup[i] = urgentHeap[i];
        }

        while (urgentCount > 0) {
            printCall(popUrgent());
        }

        for (int i = 0; i < backupCount; i++) {
            urgentHeap[i] = backup[i];
        }
        urgentCount = backupCount;
    }

    cout << "--- Regular calls (oldest first) ---\n";
    if (regularCount == 0) {
        cout << "  none\n";
    }
    for (int i = 0; i < regularCount; i++) {
        printCall(regularQueue[i]);
    }
}

void showAgents() {
    cout << "\n--- Agents ---\n";
    for (int i = 0; i < NUM_AGENTS; i++) {
        cout << "  Agent " << i + 1 << ": ";
        if (agents[i].busy) {
            cout << "busy with call #" << agents[i].call.id
                 << " (" << agents[i].call.name << ")\n";
        } else {
            cout << "free\n";
        }
    }
}

void showCompletedCalls() {
    cout << "\n--- Completed calls ---\n";
    if (completedCount == 0) {
        cout << "  none\n";
        return;
    }

    double totalWait = 0;
    for (int i = 0; i < completedCount; i++) {
        Call c = completedCalls[i];
        int wait = c.startTime - c.arrivalTime;
        totalWait = totalWait + wait;

        string type = "Regular";
        if (c.urgency > 0) {
            type = "Urgent";
        }
        cout << "  #" << c.id << " | " << c.name << " | " << type
             << " | Agent " << c.agentNumber << " | waited " << wait << "\n";
    }
    cout << "  Average waiting time: " << totalWait / completedCount << "\n";
}


int main() {
    cout << "===== CALL CENTER DISTRIBUTOR =====\n";
    cout << "There are " << NUM_AGENTS << " agents.\n";

    int choice = -1;
    while (choice != 0) {
        cout << "\n----- MENU -----\n";
        cout << "1. Add regular call\n";
        cout << "2. Add urgent call\n";
        cout << "3. Assign the next call to a free agent\n";
        cout << "4. Finish a call\n";
        cout << "5. Show waiting calls\n";
        cout << "6. Show agents\n";
        cout << "7. Show completed calls\n";
        cout << "0. Exit\n";
        choice = readNumber("Your choice: ", 0, 7);

        if (choice == 1) {
            addCall(false);
        } else if (choice == 2) {
            addCall(true);
        } else if (choice == 3) {
            assignCall();
        } else if (choice == 4) {
            finishCall();
        } else if (choice == 5) {
            showWaitingCalls();
        } else if (choice == 6) {
            showAgents();
        } else if (choice == 7) {
            showCompletedCalls();
        }
    }

    cout << "Closing now.\n";
    return 0;
}
