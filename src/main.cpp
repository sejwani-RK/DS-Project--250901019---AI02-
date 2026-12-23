#include "Package.h"
#include <iostream>
#include <string>

using namespace std;

// Declarations from Benchmark.cpp (so main.cpp knows they exist)
struct BenchResult {
    string name;
    int count;
    double insertMs;
    double findMs;
    double updateMs;
    double popMs;
    double totalMs;
};

int loadCSV(const string& path, Package* arr, int maxRows);
void saveResultCSV(const string& outPath, const BenchResult& r);

template <typename Scheduler>
BenchResult benchOne(const string& name, Package* data, int n);

// Scheduler classes defined in src/*Scheduler.cpp
class LinkedlistScheduler;
class AVLTreeScheduler;
class MinHeapScheduler;

static void printResult(const BenchResult& r) {
    cout << r.name
         << " | n=" << r.count
         << " | insert=" << r.insertMs << " ms"
         << " | find=" << r.findMs << " ms"
         << " | update=" << r.updateMs << " ms"
         << " | pop=" << r.popMs << " ms"
         << " | total=" << r.totalMs << " ms\n";
}

int main() {
    const string inputCSV = "data_scripts/sample_packages.csv";
    const string outputCSV = "benchmarks/results.csv";
    const int MAX_ROWS = 100000;

    Package* packages = new Package[MAX_ROWS];
    int loaded = loadCSV(inputCSV, packages, MAX_ROWS);

    if (loaded == 0) {
        cout << "No packages loaded. Check " << inputCSV << "\n";
        delete[] packages;
        return 1;
    }

    cout << "Loaded " << loaded << " packages from " << inputCSV << "\n\n";

    BenchResult llRes   = benchOne<LinkedlistScheduler>("LinkedList", packages, loaded);
    BenchResult avlRes  = benchOne<AVLTreeScheduler>("AVLTree", packages, loaded);
    BenchResult heapRes = benchOne<MinHeapScheduler>("MinHeap", packages, loaded);

    printResult(llRes);
    printResult(avlRes);
    printResult(heapRes);

    saveResultCSV(outputCSV, llRes);
    saveResultCSV(outputCSV, avlRes);
    saveResultCSV(outputCSV, heapRes);

    cout << "\nSaved results to " << outputCSV << "\n";

    delete[] packages;
    return 0;
}
