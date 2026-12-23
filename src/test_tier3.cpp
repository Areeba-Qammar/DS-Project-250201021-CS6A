#include <iostream>
#include <string>
#include <cstdlib>
#include "ArrayLRU.h"
#include "DLLLRU.h"
#include "AVLLRU.h"
using namespace std;

// Insert three pages and show the tree. The root should always become P20.
void testRotation(string name, int a, int b, int c) {
    AVLLRU tree(3);
    int evicted = -1;
    tree.accessPage(a, 'R', evicted);
    tree.accessPage(b, 'R', evicted);
    tree.accessPage(c, 'R', evicted);
    cout << name << " (" << a << ", " << b << ", " << c << ") -> ";
    tree.display();
}

int main() {
    cout << "--- Test 1: Capacity = 3 ---\n";
    AVLLRU cache(3);
    int evicted = -1;

    int pages[] = {10, 20, 30, 10, 40, 20};
    for (int i = 0; i < 6; i++) {
        bool hit = cache.accessPage(pages[i], 'R', evicted);
        cout << "Access " << pages[i] << " -> " << (hit ? "HIT" : "MISS");
        if (evicted != -1) cout << " (Evicted " << evicted << ")";
        cout << "\n";
        cache.display();
    }

    cout << "\n--- Test 2: Edge Case Capacity = 1 + Dirty Write-Back ---\n";
    AVLLRU tiny(1);
    tiny.accessPage(5, 'R', evicted);
    tiny.accessPage(5, 'W', evicted);
    tiny.display();
    tiny.accessPage(9, 'R', evicted);
    cout << "Evicted from capacity-1 cache: " << evicted << "\n";
    cout << "Hits: " << tiny.getHits()
         << ", Misses: " << tiny.getMisses()
         << ", Evictions: " << tiny.getEvictions()
         << ", WriteBacks: " << tiny.getWriteBacks() << "\n";

    cout << "\n--- Test 3: All four rotations (root should be P20, height 2) ---\n";
    testRotation("LL", 30, 20, 10);
    testRotation("RR", 10, 20, 30);
    testRotation("LR", 30, 10, 20);
    testRotation("RL", 10, 30, 20);

    cout << "\n--- Test 4: 3-Way Cross-Verification (2,000 Ops, Cap = 20) ---\n";
    ArrayLRU arr(20);
    DLLLRU dll(20);
    AVLLRU avl(20);

    srand(42);
    int mismatches = 0;
    for (int i = 0; i < 2000; i++) {
        int pid = (rand() % 60) + 1;
        char op = (rand() % 10 < 7) ? 'R' : 'W';

        int ev1 = -1, ev2 = -1, ev3 = -1;
        bool h1 = arr.accessPage(pid, op, ev1);
        bool h2 = dll.accessPage(pid, op, ev2);
        bool h3 = avl.accessPage(pid, op, ev3);

        if (h1 != h2 || h2 != h3 || ev1 != ev2 || ev2 != ev3) {
            mismatches++;
        }
    }

    cout << "Mismatches across all 3 structures: " << mismatches << "\n";
    cout << "Array -> Hits: " << arr.getHits() << ", Misses: " << arr.getMisses()
         << ", Evictions: " << arr.getEvictions() << ", WriteBacks: " << arr.getWriteBacks() << "\n";
    cout << "DLL   -> Hits: " << dll.getHits() << ", Misses: " << dll.getMisses()
         << ", Evictions: " << dll.getEvictions() << ", WriteBacks: " << dll.getWriteBacks() << "\n";
    cout << "AVL   -> Hits: " << avl.getHits() << ", Misses: " << avl.getMisses()
         << ", Evictions: " << avl.getEvictions() << ", WriteBacks: " << avl.getWriteBacks() << "\n";

    return 0;
}