#include "Package.h"
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

// Holds the timing numbers for one scheduler
struct BenchResult{
    string name;
    int count;
    double insertMs;
    double findMs;
    double updateMs;
    double popMs;
    double totalMs;
};

// 1. Read packages from CSV (format: pkgID,priority,pendingDeps,built)
int loadCSV(const string& path, Package* arr, int maxRows){
    ifstream in(path);
    if (!in.is_open()){
        cout << "Cannot open " << path << endl;
        return 0;
    }

    string line;
    getline(in, line); // skip header line

    int n = 0;
    int id, prio, deps, builtInt;
    char comma;

    while (n < maxRows && (in >> id >> comma >> prio >> comma >> deps >> comma >> builtInt)){
        arr[n] = Package(id, prio, deps, builtInt != 0);
        n++;
    }
    return n;
}

// 2. Save one row of results to benchmarks/results.csv
void saveResultCSV(const string& outPath, const BenchResult& r){
    ifstream check(outPath);
    bool exists = check.good();
    check.close();

    ofstream out(outPath, ios::app);
    if (!exists){
        out << "scheduler,count,insert_ms,find_ms,update_ms,pop_ms,total_ms\n";
    }
    out << r.name << "," << r.count << ","
        << r.insertMs << "," << r.findMs << ","
        << r.updateMs << "," << r.popMs << ","
        << r.totalMs << "\n";
}

// Helper: convert clock ticks to milliseconds
double toMs(clock_t start, clock_t end){
    return (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
}

// 3. Run the 4 tests on ONE scheduler
template <typename Scheduler>
BenchResult benchOne(const string& name, Package* data, int n){
    Scheduler s;
    BenchResult r = {name, n, 0, 0, 0, 0, 0};

    // Insert
    clock_t t0 = clock();
    for (int i = 0; i < n; i++) s.insertPackage(data[i]);
    clock_t t1 = clock();

    // Find (sample every 10th item so it doesn't take forever)
    clock_t t2 = clock();
    for (int i = 0; i < n; i += 10) s.findByID(data[i].pkgID);
    clock_t t3 = clock();

    // Update priority
    clock_t t4 = clock();
    for (int i = 0; i < n; i += 10) s.updatePriority(data[i].pkgID, data[i].priority);
    clock_t t5 = clock();

    // Pop everything
    Package p;
    clock_t t6 = clock();
    while (!s.isEmpty()) s.popNextBuild(p);
    clock_t t7 = clock();

    r.insertMs = toMs(t0, t1);
    r.findMs   = toMs(t2, t3);
    r.updateMs = toMs(t4, t5);
    r.popMs    = toMs(t6, t7);
    r.totalMs  = r.insertMs + r.findMs + r.updateMs + r.popMs;
    return r;
}
