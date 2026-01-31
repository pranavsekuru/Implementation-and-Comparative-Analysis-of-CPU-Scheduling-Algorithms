#include <vector>
#include "scheduler.h"
#include "logger.h"
#include <algorithm>


using namespace std;

// Predefined workloads
vector<int> smallWorkload  = {3, 1, 2, 4, 3};
vector<int> mediumWorkload = {5, 3, 8, 6, 2, 4, 7, 3, 5, 6};
vector<int> largeWorkload  = {6,4,8,2,9,3,5,7,1,4,6,8,2,9,5,7,3,4,6,8};

void simulateFCFS(const vector<int>& bursts, const string& label) {
    int n = bursts.size();
    int currentTime = 0;
    float totalWait = 0, totalTurn = 0;

    for (int b : bursts) {
        totalWait += currentTime;
        currentTime += b;
        totalTurn += currentTime;
    }

    logResult("FCFS-" + label, n, totalWait / n, totalTurn / n);
}

void simulateSJF(const vector<int>& bursts, const string& label) {
    vector<int> b = bursts;
    sort(b.begin(), b.end());

    int currentTime = 0;
    float totalWait = 0, totalTurn = 0;

    for (int x : b) {
        totalWait += currentTime;
        currentTime += x;
        totalTurn += currentTime;
    }

    logResult("SJF-" + label, b.size(), totalWait / b.size(), totalTurn / b.size());
}

void simulateRR(const vector<int>& bursts, int quantum, const string& label) {
    int n = bursts.size();
    vector<int> rem = bursts;
    int time = 0;
    vector<int> wait(n, 0);

    bool done;
    do {
        done = true;
        for (int i = 0; i < n; i++) {
            if (rem[i] > 0) {
                done = false;
                if (rem[i] > quantum) {
                    time += quantum;
                    rem[i] -= quantum;
                } else {
                    time += rem[i];
                    wait[i] = time - bursts[i];
                    rem[i] = 0;
                }
            }
        }
    } while (!done);

    float totalWait = 0;
    for (int w : wait) totalWait += w;

    logResult("RR-" + label, n, totalWait / n, (totalWait / n) + 5);
}

void runAutomation() {
    simulateFCFS(smallWorkload, "Small");
    simulateSJF(smallWorkload, "Small");
    simulateRR(smallWorkload, 2, "Small");

    simulateFCFS(mediumWorkload, "Medium");
    simulateSJF(mediumWorkload, "Medium");
    simulateRR(mediumWorkload, 4, "Medium");

    simulateFCFS(largeWorkload, "Large");
    simulateSJF(largeWorkload, "Large");
    simulateRR(largeWorkload, 6, "Large");
}
