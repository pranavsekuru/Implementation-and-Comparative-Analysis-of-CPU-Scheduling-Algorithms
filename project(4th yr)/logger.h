#ifndef LOGGER_H
#define LOGGER_H

#include <string>

void logResult(
    const std::string& algorithm,
    int processCount,
    float avgWaiting,
    float avgTurnaround
);

#endif
void compareResults();
void logRRResult(
    int timeQuantum,
    int processCount,
    float avgWaiting,
    float avgTurnaround
);
