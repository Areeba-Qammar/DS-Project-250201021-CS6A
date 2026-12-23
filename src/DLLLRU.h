#ifndef DLL_LRU_H
#define DLL_LRU_H

#include <iostream>
using namespace std;

// Doubly linked list node representing one page frame
struct DLLNode {
    int pageId;
    bool isDirty;
    DLLNode* prev;
    DLLNode* next;
};

class DLLLRU {
private:
    DLLNode* head;       // Most Recently Used (MRU) page
    DLLNode* tail;       // Least Recently Used (LRU) page
    int capacity;        // Maximum number of frames allowed
    int size;            // Current number of pages in memory

    long long hits;
    long long misses;
    long long evictions;
    long long writeBacks;

    // Helper: move an existing node to the front (MRU position) in O(1)
    void moveToHead(DLLNode* node) {
        if (node == head) {
            return; // Already at the front
        }

        // Step 1: Detach node from its current position
        node->prev->next = node->next;
        if (node == tail) {
            tail = node->prev;
        } else {
            node->next->prev = node->prev;
        }

        // Step 2: Insert node at the head
        node->prev = NULL;
        node->next = head;
        head->prev = node;
        head = node;
    }

    // Helper: insert a brand-new node at the front (MRU position) in O(1)
    void insertAtHead(int pageId, bool dirty) {
        DLLNode* newNode = new DLLNode;
        newNode->pageId = pageId;
        newNode->isDirty = dirty;
        newNode->prev = NULL;
        newNode->next = head;

        if (head == NULL) {
            // List was empty
            head = newNode;
            tail = newNode;
        } else {
            head->prev = newNode;
            head = newNode;
        }
        size++;
    }

    // Helper: remove the tail node (LRU page) in O(1)
    void removeTail(int& evictedPage) {
        if (tail == NULL) {
            return;
        }

        DLLNode* victim = tail;
        evictedPage = victim->pageId;
        evictions++;

        // Check dirty bit BEFORE deleting the node
        if (victim->isDirty) {
            writeBacks++;
        }

        if (head == tail) {
            // Edge case: capacity == 1 (only one node in the list)
            head = NULL;
            tail = NULL;
        } else {
            tail = tail->prev;
            tail->next = NULL;
        }

        delete victim;
        size--;
    }

public:
    // Constructor
    DLLLRU(int cap) {
        if (cap < 1) cap = 1;
        capacity = cap;
        head = NULL;
        tail = NULL;
        size = 0;
        hits = 0;
        misses = 0;
        evictions = 0;
        writeBacks = 0;
    }

    // Destructor: free all remaining nodes so there are no memory leaks
    ~DLLLRU() {
        DLLNode* current = head;
        while (current != NULL) {
            DLLNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    // Access a page (returns true on HIT, false on MISS)
    bool accessPage(int pageId, char op, int& evictedPage) {
        evictedPage = -1;

        // Step 1: Search from MRU (head) toward LRU (tail)
        DLLNode* current = head;
        while (current != NULL) {
            if (current->pageId == pageId) {
                hits++;
                if (op == 'W') {
                    current->isDirty = true;
                }
                moveToHead(current);
                return true; // Cache HIT
            }
            current = current->next;
        }

        // Step 2: Page not found -> Cache MISS (Page Fault)
        misses++;

        // Step 3: If cache is full, evict LRU page from the tail in O(1)
        if (size == capacity) {
            removeTail(evictedPage);
        }

        // Step 4: Insert the new page at the head (MRU)
        insertAtHead(pageId, (op == 'W'));
        return false;
    }

    // Display cache from MRU (head) to LRU (tail)
    void display() {
        if (head == NULL) {
            cout << "Cache is empty.\n";
            return;
        }
        cout << "DLL Cache (" << size << "/" << capacity << ") [MRU -> LRU]: ";
        DLLNode* current = head;
        while (current != NULL) {
            cout << "[P" << current->pageId;
            if (current->isDirty) {
                cout << " dirty";
            }
            cout << "] ";
            current = current->next;
        }
        cout << "\n";
    }

    // Getters (identical interface to ArrayLRU)
    long long getHits() { return hits; }
    long long getMisses() { return misses; }
    long long getEvictions() { return evictions; }
    long long getWriteBacks() { return writeBacks; }
    int getSize() { return size; }

    size_t getMemoryBytes() {
        return sizeof(DLLLRU) + (sizeof(DLLNode) * size);
    }
};

#endif