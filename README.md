# Virtual Memory Management System with LRU Page Eviction

- **Student:** Areeba Qamar (250201021)
- **Section:** CS6A
- **Course:** Data Structures (Fall 2026)

## Overview
Comparative empirical study of three from-scratch data structures implementing an LRU Page Replacement Policy:
1. **Tier 1 (Baseline):** Unsorted Array
2. **Tier 2 (Intermediate):** Doubly Linked List (recency-ordered)
3. **Tier 3 (Optimized):** Augmented AVL Tree (keyed by page number with subtree `min_timestamp`)