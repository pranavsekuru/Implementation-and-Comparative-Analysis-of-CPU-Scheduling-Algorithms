#include <iostream>
#include "scheduler.h"
#include "logger.h"

using namespace std;

void fcfs() {
    int n;
    cout << "\nEnter number of processes: ";
    cin >> n;

    vector<Process> p(n);

    // Input process details
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        cout << "Enter Arrival Time for P" << p[i].pid << ": ";
        cin >> p[i].arrival;
        cout << "Enter Burst Time for P" << p[i].pid << ": ";
        cin >> p[i].burst;
    }

    int currentTime = 0;
    float totalWaiting = 0, totalTurnaround = 0;

    cout << "\nPID\tArrival\tBurst\tWaiting\tTurnaround\n";

    for (int i = 0; i < n; i++) {
        int waiting = max(0, currentTime - p[i].arrival);
        int turnaround = waiting + p[i].burst;

        currentTime += p[i].burst;

        totalWaiting += waiting;
        totalTurnaround += turnaround;

        cout << "P" << p[i].pid << "\t"
             << p[i].arrival << "\t"
             << p[i].burst << "\t"
             << waiting << "\t"
             << turnaround << endl;
    }

    cout << "\nAverage Waiting Time: "
         << totalWaiting / n << endl;

    cout << "Average Turnaround Time: "
         << totalTurnaround / n << endl;

    logResult("FCFS", n, totalWaiting / n, totalTurnaround / n);

}
#include <algorithm>

void sjf() {
    int n;
    cout << "\nEnter number of processes: ";
    cin >> n;

    vector<Process> p(n);

    // Input burst time only (simple SJF)
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        p[i].arrival = 0; // assuming all arrive at time 0
        cout << "Enter Burst Time for P" << p[i].pid << ": ";
        cin >> p[i].burst;
    }

    // Sort processes based on burst time
    sort(p.begin(), p.end(), [](Process a, Process b) {
        return a.burst < b.burst;
    });

    int currentTime = 0;
    float totalWaiting = 0, totalTurnaround = 0;

    cout << "\nPID\tBurst\tWaiting\tTurnaround\n";

    for (int i = 0; i < n; i++) {
        int waiting = currentTime;
        int turnaround = waiting + p[i].burst;

        currentTime += p[i].burst;

        totalWaiting += waiting;
        totalTurnaround += turnaround;

        cout << "P" << p[i].pid << "\t"
             << p[i].burst << "\t"
             << waiting << "\t"
             << turnaround << endl;
    }

    cout << "\nAverage Waiting Time: "
         << totalWaiting / n << endl;

    cout << "Average Turnaround Time: "
         << totalTurnaround / n << endl;

    logResult("SJF", n, totalWaiting / n, totalTurnaround / n);
}
#include <queue>


void roundRobin() {
    int n, timeQuantum;
    cout << "\nEnter number of processes: ";
    cin >> n;

    cout << "Enter Time Quantum: ";
    cin >> timeQuantum;

    vector<Process> p(n);
    vector<int> remainingTime(n);

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        cout << "Enter Burst Time for P" << p[i].pid << ": ";
        cin >> p[i].burst;
        remainingTime[i] = p[i].burst;
    }

    queue<int> q;
    for (int i = 0; i < n; i++) {
        q.push(i);
    }

    int currentTime = 0;
    vector<int> waiting(n, 0);
    vector<int> turnaround(n, 0);

    while (!q.empty()) {
        int i = q.front();
        q.pop();

        if (remainingTime[i] > timeQuantum) {
            currentTime += timeQuantum;
            remainingTime[i] -= timeQuantum;
            q.push(i);
        } else {
            currentTime += remainingTime[i];
            turnaround[i] = currentTime;
            waiting[i] = turnaround[i] - p[i].burst;
            remainingTime[i] = 0;
        }
    }

    cout << "\nPID\tBurst\tWaiting\tTurnaround\n";

    float totalWaiting = 0, totalTurnaround = 0;

    for (int i = 0; i < n; i++) {
        cout << "P" << p[i].pid << "\t"
             << p[i].burst << "\t"
             << waiting[i] << "\t"
             << turnaround[i] << endl;

        totalWaiting += waiting[i];
        totalTurnaround += turnaround[i];
    }

    cout << "\nAverage Waiting Time: "
         << totalWaiting / n << endl;

    cout << "Average Turnaround Time: "
         << totalTurnaround / n << endl;
    logResult("Round Robin", n, totalWaiting / n, totalTurnaround / n);
    logRRResult(timeQuantum, n,
            totalWaiting / n,
            totalTurnaround / n);

}
