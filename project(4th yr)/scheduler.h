#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>

using namespace std;

/*
 Structure to represent a process
*/
struct Process {
    int pid;        // Process ID
    int arrival;    // Arrival Time
    int burst;      // Burst Time
};

/*
 CPU Scheduling Algorithms
*/
void fcfs();        // First Come First Serve
void sjf();         // Shortest Job First
void roundRobin();  // Round Robin

#endif
