#include <iostream>
#include "DLLLRU.h"
using namespace std;

int main() {
    cout << "--- Test 1: Capacity = 3 ---\n";
    DLLLRU cache(3);
    int evicted = -1;

    int pages[] = {10, 20, 30, 10, 40, 20};
    for (int i = 0; i < 6; i++) {
        bool hit = cache.accessPage(pages[i], 'R', evicted);
        cout << "Access " << pages[i] << " -> " << (hit ? "HIT" : "MISS");
        if (evicted != -1) cout << " (Evicted " << evicted << ")";
        cout << "\n";
        cache.display();
    }

    cout << "\n--- Test 2: Hit on Head, Middle, and Tail ---\n";
    DLLLRU list(3);
    list.accessPage(1, 'R', evicted);
    list.accessPage(2, 'R', evicted);
    list.accessPage(3, 'R', evicted);
    list.display();                   // [P3] [P2] [P1]
    list.accessPage(3, 'R', evicted); // Head hit -> stays [P3] [P2] [P1]
    list.display();
    list.accessPage(2, 'R', evicted); // Middle hit -> [P2] [P3] [P1]
    list.display();
    list.accessPage(1, 'R', evicted); // Tail hit -> [P1] [P2] [P3]
    list.display();

    cout << "\n--- Test 3: Edge Case Capacity = 1 + Dirty Write-Back ---\n";
    DLLLRU tiny(1);
    tiny.accessPage(5, 'R', evicted);
    tiny.accessPage(5, 'W', evicted); // Repeated hit, marks page 5 dirty
    tiny.display();
    tiny.accessPage(9, 'R', evicted); // Evicts dirty page 5 -> writeBacks = 1
    cout << "Evicted from capacity-1 cache: " << evicted << "\n";
    cout << "Hits: " << tiny.getHits()
         << ", Misses: " << tiny.getMisses()
         << ", Evictions: " << tiny.getEvictions()
         << ", WriteBacks: " << tiny.getWriteBacks() << "\n";

    return 0;
}