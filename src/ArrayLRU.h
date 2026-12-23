#ifndef ARRAY_LRU_H
#define ARRAY_LRU_H

#include <iostream>
using namespace std;

// Represents one page frame stored in memory
struct PageEntry {
    int pageId;
    long long lastUsed;
    bool isDirty; // true if the page was written to ('W')
};

class ArrayLRU {
private:
    PageEntry* frames;   // Dynamic unsorted array of page frames
    int capacity;        // Maximum number of frames allowed
    int size;            // Current number of pages in memory
    long long timer;     // Logical clock that increases on every access

    long long hits;
    long long misses;
    long long evictions;
    long long writeBacks; // Counts dirty pages written back to disk on eviction

public:
    // Constructor: allocate array and reset counters
    ArrayLRU(int cap) {
        if (cap < 1) cap = 1; // Safety check for capacity edge case
        capacity = cap;
        frames = new PageEntry[capacity];
        size = 0;
        timer = 0;
        hits = 0;
        misses = 0;
        evictions = 0;
        writeBacks = 0;
    }

    // Destructor: free memory so there are no leaks
    ~ArrayLRU() {
        delete[] frames;
    }

    // Access a page (returns true on HIT, false on MISS)
    // If a page is evicted, its ID is saved in evictedPage (otherwise -1)
    bool accessPage(int pageId, char op, int& evictedPage) {
        timer++;
        evictedPage = -1;

        // Step 1: Linear search to check if page is already in memory
        for (int i = 0; i < size; i++) {
            if (frames[i].pageId == pageId) {
                hits++;
                frames[i].lastUsed = timer;
                if (op == 'W') {
                    frames[i].isDirty = true;
                }
                return true; // Cache HIT
            }
        }

        // Step 2: Page not found -> Cache MISS (Page Fault)
        misses++;

        // Step 3: If there is free space, insert at the end of the array
        if (size < capacity) {
            frames[size].pageId = pageId;
            frames[size].lastUsed = timer;
            frames[size].isDirty = (op == 'W');
            size++;
            return false;
        }

        // Step 4: Memory is full -> Find the Least Recently Used (smallest lastUsed)
        int lruIndex = 0;
        for (int i = 1; i < size; i++) {
            if (frames[i].lastUsed < frames[lruIndex].lastUsed) {
                lruIndex = i;
            }
        }

        // Evict the LRU page and check dirty bit BEFORE overwriting the slot
        evictedPage = frames[lruIndex].pageId;
        evictions++;
        if (frames[lruIndex].isDirty) {
            writeBacks++;
        }

        // Overwrite the evicted slot with the new page
        frames[lruIndex].pageId = pageId;
        frames[lruIndex].lastUsed = timer;
        frames[lruIndex].isDirty = (op == 'W');

        return false;
    }

    // Display current frames in memory (for Viva live demo)
    void display() {
        if (size == 0) {
            cout << "Cache is empty.\n";
            return;
        }
        cout << "Array Cache (" << size << "/" << capacity << "): ";
        for (int i = 0; i < size; i++) {
            cout << "[P" << frames[i].pageId << " t=" << frames[i].lastUsed;
            if (frames[i].isDirty) {
                cout << " dirty";
            }
            cout << "] ";
        }
        cout << "\n";
    }

    // Getters for benchmarking and stats
    long long getHits() { return hits; }
    long long getMisses() { return misses; }
    long long getEvictions() { return evictions; }
    long long getWriteBacks() { return writeBacks; }
    int getSize() { return size; }

    // Estimate memory used in bytes
    size_t getMemoryBytes() {
        return sizeof(ArrayLRU) + (sizeof(PageEntry) * capacity);
    }
};

#endif