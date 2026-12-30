# Automotive Component Inspection System

## 1. Project Overview

The Automotive Component Inspection System is a C++17 console application developed to inspect and classify automotive components based on their measurements.

Each component is classified into one of three categories:

- **ACCEPTED** – Meets all quality requirements.
- **REINSPECTION** – Requires another inspection.
- **REJECTED** – Does not meet the quality requirements.

## 2. Features

- Add and display inspection records.
- Load and save records using CSV files.
- Search records using Linear Search and Binary Search.
- Sort records using Insertion Sort, Merge Sort and Quick Sort.
- Generate batch rejection reports.
- Identify the worst-performing machine.
- Display the top 10 measurement deviations.
- Manage the reinspection queue.
- Generate quality reports.
- Run test cases and performance benchmarks.

## 3. Technologies Used

- Programming Language: C++17
- Compiler: MinGW G++
- Editor: Visual Studio Code
- Data Storage: CSV files
- Version Control: Git and GitHub

## 4. Project Structure

```text
Q4_Inspection/
│
├── benchmarks/
│   └── benchmark.cpp
│
├── data/
│   ├── small.csv
│   └── large.csv
│
├── include/
│   ├── Algo.h
│   ├── CSV.h
│   ├── Manager.h
│   ├── Menu.h
│   └── Record.h
│
├── report/
│   ├── graphs/
│   │   ├── algorithm_complexity.png
│   │   ├── sorting_performance.png
│   │   └── memory_usage.png
│   └── technical_report.md
│
├── src/
│   ├── Algo.cpp
│   ├── CSV.cpp
│   ├── Main.cpp
│   ├── Manager.cpp
│   ├── Menu.cpp
│   └── Record.cpp
│
├── tests/
│   └── test.cpp
│
└── README.md
```

## 5. Inspection Specifications

| Measurement | Quality Limit |
|---|---|
| Diameter | 25.000 ± 0.050 mm |
| Length | 100.000 ± 0.100 mm |
| Roughness | Maximum 1.60 µm |

The length tolerance and reinspection range are assumed specifications.

Measurement values are stored internally as scaled integers to improve comparison accuracy. CSV values remain in decimal format.

## 6. How to Compile and Run

Open the project folder in the terminal.

**Compile the main application:**

```bash
g++ src/*.cpp -Iinclude -o inspection.exe
```

**Run the application:**

```bash
./inspection.exe
```

## 7. Testing

The test program checks inspection classification, searching, sorting and other important operations.

**Compile tests:**

```bash
g++ tests/test.cpp src/Record.cpp src/Manager.cpp src/Algo.cpp -Iinclude -o test.exe
```

**Run tests:**

```bash
./test.exe
```

**Test Results:**

- Passed: 17
- Failed: 0

## 8. Performance Benchmarking

The application compares Insertion Sort, Merge Sort and Quick Sort using different dataset sizes.

**Compile the benchmark**

```bash
g++ benchmarks/benchmark.cpp src/Record.cpp src/Algo.cpp -Iinclude -o benchmark.exe
```

**Run the benchmark:**

```bash
./benchmark.exe
```

**Benchmark Results:**

| Records | Insertion Sort (ms) | Merge Sort (ms) | Quick Sort (ms) |
|--------:|---:|---:|---:|
| 1,000 | 68.185 | 3.366 | 2.353 |
| 10,000 | 3598.885 | 61.350 | 35.418 |
| 100,000 | Skipped | 675.862 | 444.437 |

Insertion Sort was skipped for 100,000 records because of its high execution time.

## 9. Dataset

Two CSV datasets are included:

- `small.csv` – 10 inspection records.
- `large.csv` – 10,000 inspection records.

The application supports loading and saving inspection records through CSV files.

## 10. Technical Documentation

The `report/` folder contains:

- `technical_report.md` – Project explanation, algorithms, testing and benchmark results.
- `graphs/` – Algorithm complexity, sorting performance and memory usage graphs.

---

**Project:** Automotive Component Inspection System  
**Language:** C++17  
**Project Type:** Data Structures and Algorithms