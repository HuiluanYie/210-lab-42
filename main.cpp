// COMSC-210 | Lab 42 | Huiluan Yie
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <unordered_map>
using namespace std;

const int W1 = 10, W2 = 30;

struct Task {
    int id;
    string name;
    int minutes;
};

// Function prototypes
void display(const vector<Task> &);
void add_task(vector<Task> &, queue<Task> &, unordered_map<int, Task> &);
void complete_task(queue<Task> &, stack<Task> &);
void reopen_task(queue<Task> &, stack<Task> &);
int remaining_time(queue<Task>);
void search(const unordered_map<int, Task> &, int);
int get_int();

int main() {
    // Variable declaration
    int choice;
    vector<Task> tasks;
    Task t;
    queue<Task> waiting;
    stack<Task> completed;
    unordered_map<int, Task> table;
    
    // File input
    ifstream fin("tasks.txt");
    if (!fin) {
        cout << "Failed to open file\n";
        return -1;
    }

    while (fin >> t.id)
    {
        fin.ignore();
        getline(fin, t.name);
        fin >> t.minutes;
        tasks.push_back(t);
    }
    
    fin.close();

    // fill up the waiting queue and hash table
    for (Task task : tasks) {
        waiting.push(task);
        table[task.id] = task;
    }
    do
    {
        // menu
        cout << "\n========== TASK MANAGER ==========\n";
        cout << "[1] View all tasks\n";
        cout << "[2] Add a task\n";
        cout << "[3] Search for a task by ID\n";
        cout << "[4] Complete the next task\n";
        cout << "[5] Reopen the most recently completed task\n";
        cout << "[6] Calculate remaining time needed\n";
        cout << "[7] Exit\n";
        cout << "Choice --> ";
        choice = get_int();

        switch (choice)
        {
        case 1:
            display(tasks);
            break;

        case 2:
            add_task(tasks, waiting, table);
            break;
        
        case 3:
            int i;
            cout << "Enter the task ID to search for: ";
            i = get_int();
            search(table, i);
            break;

        case 4:
            complete_task(waiting, completed);
            break;

        case 5:
            reopen_task(waiting, completed);
            break;
        
        case 6:
            int r;
            r = remaining_time(waiting);
            cout << "\nEstimated time needed for remaining tasks: " << r << " minutes.\n";
            break;

        case 7:
            cout << "Exiting.\n";
            break;
        
        default:
            cout << "Invalid choice.\n";
            break;
        }
    } while (choice != 7);

    return 0;
}

// Function definitions
void display(const vector<Task> & tasks) {
    // display() displays every task in the vector
    // arguments: the vector of tasks
    // returns: none
    cout << endl;
    cout << left << setw(W1) << "ID" << setw(W2) << "Task" << "Minutes\n";

    cout << "--------------------------------------------------\n";

    for (Task task : tasks) {
        cout << setw(W1) << task.id << setw(W2) << task.name << task.minutes << endl;
    }
}

void add_task(vector<Task> & tasks, queue<Task> & waiting, unordered_map<int, Task> & table) {
    // add_task() adds a task
    // arguments: the vector of tasks, and the queue of waiting tasks
    // returns: none
    Task t;
    bool valid;
    
    // get ID
    do
    {
        cout << "Enter task ID: ";
        t.id = get_int();
        valid = true;
        for (Task task : tasks) {// input validation
            if (task.id == t.id) {
                cout << "That task ID already exists.\n";
                valid = false;
            }
        }
    } while (!valid);

    // get name
    cout << "Enter task name: ";
    cin.ignore();
    getline(cin, t.name);

    // get time
    do
    {
        cout << "Enter time to finish the task(in min): ";
        t.minutes = get_int();
        if (t.minutes < 0) {
            cout << "Invalid time.\n";
        }
    } while (t.minutes < 0);
    
    tasks.push_back(t);
    waiting.push(t);
    table[t.id] = t;
}

void complete_task(queue<Task> &waiting, stack<Task> &completed) {
    // complete_task() completes the task at the front of the queue
    // arguments: the waiting queue and completed stack
    // returns: none
    if (waiting.empty()) {
        cout << "You finished all tasks for now.\n";
        return;
    }

    Task t = waiting.front();
    waiting.pop();
    completed.push(t);

    cout << "Completed: " << t.name << endl;
    cout << "Used time: " << t.minutes << " mins" << endl;
    cout << waiting.size() << " tasks remaining.\n";
}

void reopen_task(queue<Task> & waiting, stack<Task> & completed) {
    // reopen_task() reopens the most recently completed task
    // arguments: the waiting queue and completed stack
    // returns: none
    if (completed.empty()) {
        cout << "You haven't completed anything yet.\n";
        return;
    }

    Task t = completed.top();
    completed.pop();
    waiting.push(t);

    cout << "Reopened: " << t.name << endl;
    cout << waiting.size() << " tasks remaining.\n";
}

int remaining_time(queue<Task> waiting) {
    // remaining_time() calculates the time for waiting tasks
    // arguments: the waiting queue
    // returns: the total time
    int tot = 0;
    while (!waiting.empty())
    {
        tot += waiting.front().minutes;
        waiting.pop();
    }
    return tot;
}

void search(const unordered_map<int, Task> & table, int id) {
    // search() uses the hash table to find a task by ID
    // arguments: the task hash table, and the ID to find
    // returns: none
    auto t = table.find(id);
    if (t == table.end()) {
        cout << "Task " << id << " was not found.\n";
        return;
    }
    cout << "\nTask found:\n";
    cout << "ID: " << t->second.id << endl;
    cout << "Name: " << t->second.name << endl;
    cout << "Estimated time: " << t->second.minutes << " mins\n";
}

int get_int() {
    // get_int() get input from the user and validate it's an int
    // arguments: none
    // returns: a valid integer
    int v;
    cin >> v;

    while (cin.fail()) {
        cin.clear();
        cin.ignore(100, '\n');
        cout << "\nInvalid input. Enter an integer: ";
        cin >> v;
    }

    return v;
}