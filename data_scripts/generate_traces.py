import os
import random

# Creates one trace file with `num_records` lines
def create_trace(filename, num_records, seed_value):
    random.seed(seed_value)
    total_pages = 5000
    hot_window = 400
    phase_size = num_records // 5  # Shift hot pages 5 times across the file

    file = open(filename, "w")
    file.write("operation,page_id\n")

    for i in range(num_records):
        # Shift the hot page range as the program moves to a new phase
        phase = i // phase_size
        hot_start = (phase * 250) % (total_pages - hot_window)
        hot_end = hot_start + hot_window

        # 80% chance to pick a hot page, 20% chance to pick any random page
        if random.randint(1, 100) <= 80:
            page_id = random.randint(hot_start, hot_end)
        else:
            page_id = random.randint(1, total_pages)

        # 70% Read (R), 30% Write (W)
        if random.randint(1, 100) <= 70:
            op = "R"
        else:
            op = "W"

        file.write(op + "," + str(page_id) + "\n")

    file.close()
    print("Created:", filename, "(", num_records, "records )")

# Make sure the output folder exists
os.makedirs("data_scripts/generated", exist_ok=True)

# 1. Small sample file (this one gets pushed to GitHub)
create_trace("data_scripts/sample_trace.csv", 200, 42)

# 2. Full benchmark files (kept locally on your laptop, ignored by .gitignore)
create_trace("data_scripts/generated/trace_10k.csv", 10000, 43)
create_trace("data_scripts/generated/trace_25k.csv", 25000, 44)
create_trace("data_scripts/generated/trace_50k.csv", 50000, 45)
create_trace("data_scripts/generated/trace_100k.csv", 100000, 46)