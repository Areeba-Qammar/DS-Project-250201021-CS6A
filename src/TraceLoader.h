#ifndef TRACE_LOADER_H
#define TRACE_LOADER_H

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// One line of the CSV file, for example: R,412
struct Request {
    char op; // 'R' or 'W'
    int pageId;
};

// Reads a trace file into a dynamic array
class TraceLoader {
private:
    Request* requests;
    int count;

public:
    TraceLoader() {
        requests = NULL;
        count = 0;
    }

    ~TraceLoader() {
        delete[] requests;
    }

    // Returns true if the file was loaded
    bool load(string filename) {
        ifstream file(filename);
        if (!file) {
            cout << "Could not open " << filename << "\n";
            cout << "Run this first: python data_scripts/generate_traces.py\n";
            return false;
        }

        // First pass: count the lines so we know the array size
        string line;
        getline(file, line); // skip the header line
        int lines = 0;
        while (getline(file, line)) {
            lines++;
        }

        // Remove the old trace and make space for the new one
        delete[] requests;
        requests = new Request[lines];
        count = 0;

        // Second pass: go back to the start and read the data
        file.clear();
        file.seekg(0);
        getline(file, line); // skip the header line again

        char op, comma;
        int pageId;
        while (count < lines && file >> op >> comma >> pageId) {
            requests[count].op = op;
            requests[count].pageId = pageId;
            count++;
        }
        return true;
    }

    int getCount() { return count; }
    Request getRequest(int i) { return requests[i]; }
};

#endif