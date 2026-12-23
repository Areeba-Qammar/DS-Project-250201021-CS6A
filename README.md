# Virtual Memory Management System with LRU Page Eviction

- **Student:** Areeba Qamar (250201021)
- **Section:** CS6A
- **Course:** Data Structures (Fall 2026)

## Problem Statement
Memory has a limited number of frames. When it is full and a new page is needed, the system must remove the page that was used least recently (LRU). This project solves that problem with three data structures written from scratch and compares their time and memory use.

## Data Structures Compared
C is the number of frames (capacity).

| Tier | Structure | Find page | Find LRU page |
|---|---|---|---|
| 1 | Unsorted Array | O(C) | O(C) |
| 2 | Doubly Linked List (recency order) | O(C) | O(1) |
| 3 | AVL Tree (keyed by page number) | O(log C) | O(log C) |

## Folders
- `src` - data structures, tests and main program
- `data_scripts` - trace generator and a 200-record sample
- `benchmarks` - results (CSV), graphs and the plotting script
- `report` - technical report (PDF)

## How to Run
Run all commands from the main project folder.

1. Generate the traces:
```
python data_scripts/generate_traces.py
```
2. Compile and run:
```
g++ -O2 src/main.cpp -o main.exe
.\main.exe
```
3. Choose option 7 to run the full benchmark and save the CSV files.
4. Draw the graphs (needs matplotlib):
```
python benchmarks/plot_results.py
```

To run the tests for one tier:
```
g++ src/test_tier3.cpp -o test_tier3.exe
.\test_tier3.exe
```

## Benchmark Summary
Average of 5 runs.

**Time in ms, capacity = 1000**

| N | Array | DLL | AVL |
|---|---|---|---|
| 10,000 | 8.22 | 8.34 | 1.91 |
| 25,000 | 17.77 | 17.33 | 4.94 |
| 50,000 | 30.66 | 30.96 | 7.88 |
| 100,000 | 57.62 | 59.81 | 14.59 |

**Time in ms, N = 100,000**

| Capacity | Array | DLL | AVL |
|---|---|---|---|
| 10 | 3.06 | 7.54 | 18.31 |
| 100 | 26.47 | 17.49 | 24.03 |
| 250 | 46.06 | 27.24 | 23.26 |
| 1000 | 58.11 | 58.77 | 14.05 |
| 4000 | 137.26 | 252.84 | 11.64 |

The AVL tree is the fastest from 250 frames upwards. The array is fastest at 10 frames and the linked list at 50 and 100. The AVL tree uses about twice as much memory as the other two.

![Time vs capacity](benchmarks/time_vs_capacity.png)
