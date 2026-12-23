#include <iostream>
#include "ArrayLRU.h"
using namespace std;

int main() {
    cout << "--- Test 1: Capacity = 3 ---\n";
    ArrayLRU cache(3);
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
    ArrayLRU tiny(1);
    tiny.accessPage(5, 'R', evicted);
    tiny.accessPage(5, 'W', evicted); // Repeated hit + marks page 5 dirty
    tiny.display();
    tiny.accessPage(9, 'R', evicted); // Evicts dirty page 5 -> writeBacks becomes 1
    cout << "Evicted from capacity-1 cache: " << evicted << "\n";
    cout << "Hits: " << tiny.getHits()
         << ", Misses: " << tiny.getMisses()
         << ", Evictions: " << tiny.getEvictions()
         << ", WriteBacks: " << tiny.getWriteBacks() << "\n";

    return 0;
}