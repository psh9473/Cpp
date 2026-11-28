#pragma once
#include <atomic>

// Runs the racy version and returns the final counter value
int runRacyCounter(int numThreads, int incrementsPerThread);

// Runs the fixed version (mutex or atomic) and returns the final counter value
int runSafeCounter(int numThreads, int incrementsPerThread);
