#include "MemoryUsage.h" // must stay first
#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <cstdlib>
#include "TraceLoader.h"
#include "ArrayLRU.h"
#include "DLLLRU.h"
#include "AVLLRU.h"
using namespace std;

const int RUNS = 5;               // each benchmark is repeated and averaged
const int BENCHMARK_CAPACITY = 1000;
const string SIZE_CSV = "benchmarks/results.csv";
const string CAPACITY_CSV = "benchmarks/capacity_results.csv";

// ---------- Benchmark part ----------

// Runs the full trace on one structure and adds one row to the CSV file.
// "template" lets the same function work for ArrayLRU, DLLLRU and AVLLRU,
// so all three are tested in exactly the same way.
template <class Cache>
void benchmarkOne(string name, TraceLoader& trace, int capacity, string csvFile) {
    double totalMs = 0;
    long long hits = 0, misses = 0, evictions = 0, writeBacks = 0;
    double structureKB = 0;

    for (int run = 0; run < RUNS; run++) {
        Cache cache(capacity); // new empty cache for every run
        int evicted;

        auto start = chrono::steady_clock::now();
        for (int i = 0; i < trace.getCount(); i++) {
            Request r = trace.getRequest(i);
            cache.accessPage(r.pageId, r.op, evicted);
        }
        auto end = chrono::steady_clock::now();

        chrono::duration<double, milli> time = end - start;
        totalMs += time.count();

        hits = cache.getHits();
        misses = cache.getMisses();
        evictions = cache.getEvictions();
        writeBacks = cache.getWriteBacks();
        structureKB = cache.getMemoryBytes() / 1024.0;
    }

    double avgMs = totalMs / RUNS;
    double peakMB = getPeakRamMB();

    ofstream file(csvFile, ios::app); // app = add to the end of the file
    file << name << "," << trace.getCount() << "," << capacity << ","
         << avgMs << "," << peakMB << "," << structureKB << ","
         << hits << "," << misses << "," << evictions << "," << writeBacks << "\n";

    cout << name << " | N = " << trace.getCount() << " | Capacity = " << capacity
         << " | Time = " << avgMs << " ms | Peak RAM = " << peakMB
         << " MB | Structure = " << structureKB << " KB\n";
}

// Peak RAM never goes down while a program is running. So each structure is
// tested in its own new process, otherwise they would all show the same peak.
void runInNewProcess(string program, string name, string traceFile, int capacity, string csvFile) {
    cout.flush();
    string command = "\"" + program + "\" bench " + name + " " + traceFile + " "
                     + to_string(capacity) + " " + csvFile;
#ifdef _WIN32
    command = "\"" + command + "\""; // Windows needs one extra pair of quotes
#endif
    if (system(command.c_str()) != 0) {
        cout << "Benchmark failed for " << name << "\n";
    }
}

// Creates the CSV file with only the header line
bool startCsv(string csvFile) {
    ofstream file(csvFile);
    if (!file) {
        cout << "Could not create " << csvFile << ". Close it if it is open in Excel,\n"
             << "and run the program from the main project folder.\n";
        return false;
    }
    file << "structure,n,capacity,time_ms,peak_ram_mb,structure_kb,hits,misses,evictions,write_backs\n";
    return true;
}

void runFullBenchmark(string program) {
    string names[] = {"Array", "DLL", "AVL"};
    string files[] = {
        "data_scripts/generated/trace_10k.csv",
        "data_scripts/generated/trace_25k.csv",
        "data_scripts/generated/trace_50k.csv",
        "data_scripts/generated/trace_100k.csv"
    };
    int capacities[] = {10, 50, 100, 250, 500, 1000, 2000, 4000};

    // Part 1: capacity stays the same, N changes
    cout << "\n--- Part 1: different dataset sizes ---\n";
    if (!startCsv(SIZE_CSV)) return;
    for (int f = 0; f < 4; f++) {
        for (int s = 0; s < 3; s++) {
            runInNewProcess(program, names[s], files[f], BENCHMARK_CAPACITY, SIZE_CSV);
        }
    }

    // Part 2: N stays at 100k, capacity changes (used to find the crossover point)
    cout << "\n--- Part 2: different capacities ---\n";
    if (!startCsv(CAPACITY_CSV)) return;
    for (int c = 0; c < 8; c++) {
        for (int s = 0; s < 3; s++) {
            runInNewProcess(program, names[s], files[3], capacities[c], CAPACITY_CSV);
        }
    }

    cout << "\nSaved: " << SIZE_CSV << " and " << CAPACITY_CSV << "\n";
}

// ---------- Interactive part ----------

// Reads a number safely. Exits the program if the input has ended.
int readNumber(string message) {
    int number;
    cout << message;
    while (!(cin >> number)) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number: ";
    }
    return number;
}

template <class Cache>
void showStats(string name, Cache& cache) {
    long long total = cache.getHits() + cache.getMisses();
    double hitRatio = 0;
    if (total > 0) {
        hitRatio = 100.0 * cache.getHits() / total;
    }
    cout << name << " -> Hits: " << cache.getHits() << ", Misses: " << cache.getMisses()
         << ", Evictions: " << cache.getEvictions() << ", WriteBacks: " << cache.getWriteBacks()
         << ", Hit ratio: " << hitRatio << "%\n";
}

template <class Cache>
void accessAndPrint(string name, Cache& cache, int pageId, char op) {
    int evicted;
    bool hit = cache.accessPage(pageId, op, evicted);
    cout << name << ": " << (hit ? "HIT" : "MISS");
    if (evicted != -1) {
        cout << " (Evicted " << evicted << ")";
    }
    cout << "\n";
}

void loadDataset(TraceLoader& trace) {
    cout << "1. Sample (200)\n2. 10k\n3. 25k\n4. 50k\n5. 100k\n";
    int choice = readNumber("Choose dataset: ");
    string file;
    if (choice == 1) file = "data_scripts/sample_trace.csv";
    else if (choice == 2) file = "data_scripts/generated/trace_10k.csv";
    else if (choice == 3) file = "data_scripts/generated/trace_25k.csv";
    else if (choice == 4) file = "data_scripts/generated/trace_50k.csv";
    else if (choice == 5) file = "data_scripts/generated/trace_100k.csv";
    else {
        cout << "Invalid choice.\n";
        return;
    }
    if (trace.load(file)) {
        cout << "Loaded " << trace.getCount() << " records.\n";
    }
}

// Live demo with one capacity. Returns the new capacity, or 0 to exit.
int runMenu(string program, TraceLoader& trace, int capacity) {
    ArrayLRU arr(capacity);
    DLLLRU dll(capacity);
    AVLLRU avl(capacity);

    while (true) {
        cout << "\n===== Virtual Memory Manager (capacity = " << capacity << ") =====\n";
        cout << "1. Load dataset\n";
        cout << "2. Run loaded dataset on all three\n";
        cout << "3. Access one page\n";
        cout << "4. Show memory\n";
        cout << "5. Show statistics\n";
        cout << "6. Change capacity (clears memory)\n";
        cout << "7. Run full benchmark and save CSV\n";
        cout << "0. Exit\n";
        int choice = readNumber("Enter choice: ");

        if (choice == 0) {
            return 0;
        } else if (choice == 1) {
            loadDataset(trace);
        } else if (choice == 2) {
            if (trace.getCount() == 0) {
                cout << "Load a dataset first (option 1).\n";
                continue;
            }
            int evicted;
            for (int i = 0; i < trace.getCount(); i++) {
                Request r = trace.getRequest(i);
                arr.accessPage(r.pageId, r.op, evicted);
                dll.accessPage(r.pageId, r.op, evicted);
                avl.accessPage(r.pageId, r.op, evicted);
            }
            cout << "Processed " << trace.getCount() << " requests.\n";
            showStats("Array", arr);
            showStats("DLL  ", dll);
            showStats("AVL  ", avl);
        } else if (choice == 3) {
            int pageId = readNumber("Page number: ");
            if (pageId < 0) {
                cout << "Page number cannot be negative.\n";
                continue;
            }
            char op;
            cout << "Read or Write (R/W): ";
            cin >> op;
            if (op == 'r') op = 'R';
            if (op == 'w') op = 'W';
            if (op != 'R' && op != 'W') {
                cout << "Please enter R or W.\n";
                continue;
            }
            accessAndPrint("Array", arr, pageId, op);
            accessAndPrint("DLL  ", dll, pageId, op);
            accessAndPrint("AVL  ", avl, pageId, op);
        } else if (choice == 4) {
            if (capacity > 50) {
                cout << "Capacity is too big to print. Use option 6 to set 50 or less.\n";
                continue;
            }
            arr.display();
            dll.display();
            avl.display();
        } else if (choice == 5) {
            showStats("Array", arr);
            showStats("DLL  ", dll);
            showStats("AVL  ", avl);
        } else if (choice == 6) {
            int newCapacity = readNumber("New capacity: ");
            if (newCapacity < 1 || newCapacity > 100000) {
                cout << "Capacity must be between 1 and 100000.\n";
                continue;
            }
            return newCapacity;
        } else if (choice == 7) {
            runFullBenchmark(program);
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

int main(int argc, char* argv[]) {
    // Benchmark mode, started by runInNewProcess():
    // program bench <structure> <trace file> <capacity> <csv file>
    if (argc == 6 && string(argv[1]) == "bench") {
        string name = argv[2];
        int capacity = atoi(argv[4]);
        TraceLoader trace;
        if (!trace.load(argv[3])) return 1;

        if (name == "Array") benchmarkOne<ArrayLRU>(name, trace, capacity, argv[5]);
        else if (name == "DLL") benchmarkOne<DLLLRU>(name, trace, capacity, argv[5]);
        else if (name == "AVL") benchmarkOne<AVLLRU>(name, trace, capacity, argv[5]);
        else return 1;
        return 0;
    }

    // Normal mode: show the menu
    TraceLoader trace;
    int capacity = 5; // small, so memory is easy to see in the demo
    while (capacity != 0) {
        capacity = runMenu(argv[0], trace, capacity);
    }
    cout << "Goodbye!\n";
    return 0;
}