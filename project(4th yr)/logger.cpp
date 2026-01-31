#include <fstream>
#include <iostream>
#include "logger.h"

using namespace std;

void logResult(
    const std::string& algorithm,
    int processCount,
    float avgWaiting,
    float avgTurnaround
) {
    ofstream file("results.csv", ios::app);

    if (!file.is_open()) {
        cout << "Error opening results.csv\n";
        return;
    }

    file << algorithm << ","
         << processCount << ","
         << avgWaiting << ","
         << avgTurnaround << "\n";

    file.close();
}
#include <sstream>
#include <map>
#include <iomanip>

void compareResults() {
    ifstream file("results.csv");

    if (!file.is_open()) {
        cout << "No results found. Run simulations first.\n";
        return;
    }

    string line;
    map<string, pair<float, float>> data;
    map<string, int> count;

    while (getline(file, line)) {
        string algo;
        int processes;
        float wait, turn;

        stringstream ss(line);
        getline(ss, algo, ',');
        ss >> processes;
        ss.ignore();
        ss >> wait;
        ss.ignore();
        ss >> turn;

        data[algo].first += wait;
        data[algo].second += turn;
        count[algo]++;
    }

    cout << "\n===== ALGORITHM COMPARISON =====\n";
    cout << left << setw(15) << "Algorithm"
         << setw(20) << "Avg Waiting"
         << setw(20) << "Avg Turnaround" << endl;

    string bestWaitAlgo, bestTurnAlgo;
    float bestWait = 1e9, bestTurn = 1e9;

    for (auto &it : data) {
        float avgW = it.second.first / count[it.first];
        float avgT = it.second.second / count[it.first];

        cout << left << setw(15) << it.first
             << setw(20) << avgW
             << setw(20) << avgT << endl;

        if (avgW < bestWait) {
            bestWait = avgW;
            bestWaitAlgo = it.first;
        }
        if (avgT < bestTurn) {
            bestTurn = avgT;
            bestTurnAlgo = it.first;
        }
    }

    cout << "\nBest Algorithm (Waiting Time): " << bestWaitAlgo << endl;
    cout << "Best Algorithm (Turnaround): " << bestTurnAlgo << endl;

    file.close();
}
void logRRResult(int timeQuantum, int processCount,
                 float avgWaiting, float avgTurnaround) {

    ofstream file("rr_quantum_results.csv", ios::app);

    if (!file.is_open()) {
        cout << "Error opening rr_quantum_results.csv\n";
        return;
    }

    file << timeQuantum << ","
         << processCount << ","
         << avgWaiting << ","
         << avgTurnaround << "\n";

    file.close();
}
