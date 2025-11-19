# Charging Station Uptime Calculator

This project implements a C++ program to calculate uptime percentages for stations in an EV charging network.  

It reads formatted input files, processes charger availability reports, merges time intervals, and outputs station uptime percentages according to the Electric Era coding challenge specification.

---

# 📌 Project Overview

The program performs three core tasks:

1. **Parse Input File**
   - Reads `[Stations]` and `[Charger Availability Reports]` sections
   - Maps stations → chargers
   - Maps chargers → availability time ranges

2. **Merge Time Intervals**
   - Uses an interval merging algorithm to combine overlapping/adjacent time ranges
   - Supports both:
     - **Total reporting time** (all intervals)
     - **Available time** (only `up = true` intervals)

3. **Calculate Uptime Percentage**
   - Formula:  
     ```
     uptime = floor( (available_time / total_time) × 100 )
     ```
   - Total time = union of *all* intervals for the station  
   - Available time = union of *only UP* intervals

---

# 📂 File Structure

Project Root/
├── solve.h # Data structures & function declarations
├── solve.cpp # Core algorithm implementation
├── main.cpp # Program entry point
├── test_solve.cpp # Unit tests
├── input_1.txt # Test input 1
├── input_2.txt # Test input 2
├── input_1_expected_stdout.txt # Expected output 1
├── input_2_expected_stdout.txt # Expected output 2
└── README.md # Project documentation

---

# ⚙️ Compilation Instructions

### ✔ Environment Requirements
- C++11-compatible compiler  
  (`g++ 4.8.1+`, `clang++ 3.3+`)
- Linux (amd64) — recommended  
- Windows (MinGW) — supported

### ✔ Compile Main Program

```bash
g++ -std=c++11 -o station_uptime main.cpp solve.cpp
```

### ✔ Compile Unit Tests
```bash
g++ -std=c++11 -o test_solve test_solve.cpp solve.cpp
```

### ▶️ Execution Instructions
#### ✔ Run Main Program
```bash
./station_uptime <input_file_path>
```

#### Example:

```bash
./station_uptime input_1.txt
```
#### ✔ Run Unit Tests
```bash
./test_solve
```
### 🧪 Unit Testing Specification
#### 1. Time Range Merging Tests (testMergeTimeRanges)

Non-overlapping intervals

Overlapping intervals

Mixed available/unavailable intervals

#### 2. Uptime Percentage Tests (testCalculateUptimePercentage)

100% uptime

0% uptime

50% uptime (partial availability)

#### 3. Input Parsing Tests (testParseInput)

Valid format

Mapping correctness

Section boundary parsing

### 📊 Test Case Validation
#### input_1.txt

Station 0 → chargers 1001 & 1002 → uptime 100%

Station 1 → charger 1003 → uptime 0%

Station 2 → charger 1004 → uptime 75%

#### input_2.txt

Station 0 → charger 0 → uptime 66%

Station 1 → charger 1 → uptime 100%

Results match expected outputs.

### ✔ Algorithm Correctness Verification
#### Key Decisions

Total reporting time = union of all charger intervals

Available time = union of all charger intervals where up = true

Uptime = floored integer percentage

Overlap handling = standard interval merge algorithm

Edge Cases Handled

Empty input → 0%

Invalid format → "ERROR"

Missing file → "ERROR"

Invalid time ranges → "ERROR"

### ⚡ Performance Analysis
#### Time Complexity
##### Step Complexity
Input parsing: O(n)
Interval merging: O(n log n)
Uptime calculation: O(n)
#### Space Complexity

O(n) for storing parsed records.

#### Scalability

Handles large datasets

Sorting dominates runtime

Could support streaming-based improvements for very large inputs

### 🧰 Error Handling Strategy

The program detects and reports:

1. Wrong command-line arguments

2. File open failures

3. Malformed input

4. Invalid time ranges

5. Missing required sections

On failure:
```vbnet
ERROR
```

### 🧪 Integration Test Script

A helper script run_tests.sh:
```bash
#!/bin/bash

echo "=== Starting Complete Test Suite ==="

echo "1. Compiling programs..."
g++ -std=c++11 -o station_uptime main.cpp solve.cpp
g++ -std=c++11 -o test_solve test_solve.cpp solve.cpp

echo "2. Running unit tests..."
./test_solve

echo "3. Running integration tests..."
echo "Testing input_1.txt:"
./station_uptime input_1.txt
echo "Expected output:"
cat input_1_expected_stdout.txt

echo "Testing input_2.txt:"
./station_uptime input_2.txt
echo "Expected output:"
cat input_2_expected_stdout.txt

echo "4. Verifying output accuracy..."
./station_uptime input_1.txt > output_1.txt
./station_uptime input_2.txt > output_2.txt

echo "5. Cleaning up..."
rm -f output_1.txt output_2.txt station_uptime test_solve

echo "=== Test Suite Complete ==="
```