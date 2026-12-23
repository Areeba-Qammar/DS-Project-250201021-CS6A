import csv
import matplotlib.pyplot as plt

NAMES = ["Array", "DLL", "AVL"]
LABELS = ["Unsorted Array", "Doubly Linked List", "AVL Tree"]
COLORS = ["#2a78d6", "#eb6834", "#1baf7a"]
MARKERS = ["o", "s", "^"]
# The array line is thicker so it can still be seen when the list is on top of it
LINE_WIDTHS = [5, 2, 2]
MARKER_SIZES = [11, 6, 7]


# Reads one CSV file and returns all rows
def read_csv(filename):
    file = open(filename)
    rows = list(csv.DictReader(file))
    file.close()
    return rows


# Draws one line per data structure and saves the graph as a PNG
def make_graph(rows, x_column, y_column, title, x_label, y_label, output, log_scale):
    plt.figure(figsize=(7, 4.5))

    for i in range(3):
        x = []
        y = []
        for row in rows:
            if row["structure"] == NAMES[i]:
                x.append(int(row[x_column]))
                y.append(float(row[y_column]))
        plt.plot(x, y, color=COLORS[i], marker=MARKERS[i], markersize=MARKER_SIZES[i],
                 linewidth=LINE_WIDTHS[i], label=LABELS[i])

    if log_scale:
        plt.xscale("log")
        plt.yscale("log")
        plt.gca().yaxis.set_major_formatter("{x:g}")
    else:
        highest = max(float(row[y_column]) for row in rows)
        plt.ylim(0, highest * 1.15)

    # Show the exact x values that were tested (x is the same for all three)
    plt.xticks(x, [f"{value:,}" for value in x])
    plt.minorticks_off()

    plt.title(title)
    plt.xlabel(x_label)
    plt.ylabel(y_label)
    plt.grid(True, color="#e5e5e5")
    plt.gca().set_axisbelow(True)
    plt.gca().spines["top"].set_visible(False)
    plt.gca().spines["right"].set_visible(False)
    plt.legend()
    plt.tight_layout()
    plt.savefig(output, dpi=200)
    plt.close()
    print("Saved:", output)


size_rows = read_csv("benchmarks/results.csv")
capacity_rows = read_csv("benchmarks/capacity_results.csv")

make_graph(size_rows, "n", "time_ms",
           "Execution time vs number of requests (capacity = 1000)",
           "Number of requests (N)", "Time (ms)",
           "benchmarks/time_vs_n.png", False)

make_graph(size_rows, "n", "peak_ram_mb",
           "Peak RAM vs number of requests (capacity = 1000)",
           "Number of requests (N)", "Peak RAM (MB)",
           "benchmarks/ram_vs_n.png", False)

make_graph(capacity_rows, "capacity", "time_ms",
           "Execution time vs capacity (N = 100,000, log scale)",
           "Capacity (number of frames)", "Time (ms)",
           "benchmarks/time_vs_capacity.png", True)

make_graph(capacity_rows, "capacity", "structure_kb",
           "Structure size vs capacity (N = 100,000, log scale)",
           "Capacity (number of frames)", "Structure size (KB)",
           "benchmarks/size_vs_capacity.png", True)
