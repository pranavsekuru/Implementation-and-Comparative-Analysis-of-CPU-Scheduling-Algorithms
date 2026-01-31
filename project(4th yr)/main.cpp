#include <iostream>
#include "scheduler.h"
#include "memory.h"
#include "logger.h"
#include "automation.h"



using namespace std;

int main() {
    int choice;

    while (true) {
        cout << "\n===== OPERATING SYSTEM SIMULATOR =====\n";
        cout << "1. FCFS Scheduling\n";
        cout << "2. SJF Scheduling\n";
        cout << "3. Round Robin Scheduling\n";
        cout << "4. Memory Allocation - First Fit\n";
        cout << "5. Memory Allocation - Best Fit\n";
        cout << "6. Compare Algorithms\n";
        cout << "7. Exit\n";
        cout << "8. Auto-Run Performance Tests\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                fcfs();
                break;
            case 2:
                sjf();
                break;
            case 3:
                roundRobin();
                break;
            case 4:
                firstFit();
                break;
            case 5:
                bestFit();
                break;
            case 6:
                compareResults();
                break;
            case 7:
                cout << "Exiting...\n";
                return 0;   
            case 8:
                runAutomation();
                cout << "Automation tests completed.\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    }
}
