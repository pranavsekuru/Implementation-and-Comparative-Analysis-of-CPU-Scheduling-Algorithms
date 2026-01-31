#include <iostream>
#include <vector>
#include "memory.h"

using namespace std;

/*
 First Fit Memory Allocation
*/
void firstFit() {
    int m, n;

    cout << "\nEnter number of memory blocks: ";
    cin >> m;

    vector<int> blockSize(m);
    for (int i = 0; i < m; i++) {
        cout << "Enter size of block " << i + 1 << ": ";
        cin >> blockSize[i];
    }

    cout << "Enter number of processes: ";
    cin >> n;

    vector<int> processSize(n);
    for (int i = 0; i < n; i++) {
        cout << "Enter memory required for process " << i + 1 << ": ";
        cin >> processSize[i];
    }

    vector<int> allocation(n, -1);

    // First Fit logic
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (blockSize[j] >= processSize[i]) {
                allocation[i] = j;
                blockSize[j] -= processSize[i];
                break;
            }
        }
    }

    cout << "\nProcess\tSize\tBlock\n";
    for (int i = 0; i < n; i++) {
        cout << i + 1 << "\t"
             << processSize[i] << "\t";
        if (allocation[i] != -1)
            cout << allocation[i] + 1;
        else
            cout << "Not Allocated";
        cout << endl;
    }
}

/*
 Best Fit Memory Allocation
*/
void bestFit() {
    int m, n;

    cout << "\nEnter number of memory blocks: ";
    cin >> m;

    vector<int> blockSize(m);
    for (int i = 0; i < m; i++) {
        cout << "Enter size of block " << i + 1 << ": ";
        cin >> blockSize[i];
    }

    cout << "Enter number of processes: ";
    cin >> n;

    vector<int> processSize(n);
    for (int i = 0; i < n; i++) {
        cout << "Enter memory required for process " << i + 1 << ": ";
        cin >> processSize[i];
    }

    vector<int> allocation(n, -1);

    // Best Fit logic
    for (int i = 0; i < n; i++) {
        int bestIndex = -1;
        for (int j = 0; j < m; j++) {
            if (blockSize[j] >= processSize[i]) {
                if (bestIndex == -1 || blockSize[j] < blockSize[bestIndex]) {
                    bestIndex = j;
                }
            }
        }

        if (bestIndex != -1) {
            allocation[i] = bestIndex;
            blockSize[bestIndex] -= processSize[i];
        }
    }

    cout << "\nProcess\tSize\tBlock\n";
    for (int i = 0; i < n; i++) {
        cout << i + 1 << "\t"
             << processSize[i] << "\t";
        if (allocation[i] != -1)
            cout << allocation[i] + 1;
        else
            cout << "Not Allocated";
        cout << endl;
    }
}
            
