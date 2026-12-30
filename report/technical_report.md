
# AUTOMOTIVE COMPONENT INSPECTION SYSTEM

## 1. Introduction

The Automotive Component Inspection System is a C++17 console-based application developed to inspect and manage automotive component measurement records.

The system checks component measurements against predefined quality limits and classifies each component into three categories:

- ACCEPTED
- REINSPECTION
- REJECTED

It also provides searching, sorting, batch analysis, machine performance analysis and quality reports.

### Objectives

- Store and manage inspection records.
- Classify components based on measurement limits.
- Search records using linear and binary search.
- Sort records using different sorting algorithms.
- Analyse batch and machine performance.
- Generate inspection quality reports.
- Compare algorithm performance using execution time.

## 2. System Requirements

### Software Requirements

- Programming Language: C++17
- Compiler: MinGW GCC
- IDE: Visual Studio Code
- Operating System: Windows
- Version Control: Git and GitHub

### Hardware Requirements

- Minimum 4 GB RAM
- Standard desktop or laptop processor
- Sufficient storage for datasets and program files

## 3. Inspection Specifications

The system uses the following measurement specifications.

| Measurement | Nominal Value | Allowed Limit |
|---|---:|---:|
| Diameter | 25.000 mm | ±0.050 mm |
| Length | 100.000 mm | ±0.100 mm |
| Roughness | - | Maximum 1.60 µm |

### Classification Rules

**ACCEPTED**

A component is accepted when:

- Diameter deviation is within 0.050 mm.
- Length is between 99.900 mm and 100.100 mm.
- Roughness is not greater than 1.60 µm.

**REINSPECTION**

A component requires reinspection when:

- Diameter deviation is greater than 0.050 mm and not greater than 0.070 mm.
- Length and roughness are within their limits.

**REJECTED**

A component is rejected when it does not satisfy the accepted or reinspection conditions.

### Assumptions

The nominal length, length tolerance, maximum roughness and reinspection deviation limit are treated as project assumptions where separate specifications were not provided.

## 4. Data Structures and Algorithms

### Data Structures Used

| Data Structure | Purpose |
|---|---|
| Class | Stores and manages inspection records |
| Vector | Stores multiple inspection records |
| String | Stores serial number, batch and machine details |
| Unordered Set | Checks duplicate serial numbers during CSV loading |

### Algorithms Used

| Algorithm | Purpose | Time Complexity |
|---|---|---|
| Linear Search | Searches records one by one | O(n) |
| Binary Search | Searches sorted records | O(log n) |
| Insertion Sort | Sorts records | O(n²) |
| Merge Sort | Sorts records efficiently | O(n log n) |
| Quick Sort | Sorts records using partitioning | Average O(n log n) |

## 5. Data Representation and CSV Handling

The system preserves decimal measurement values in the CSV files.

The CSV format is:

```csv
serial,batch,diameter_mm,length_mm,roughness_um,machine
SH-001,B01,25.000,100.000,1.20,M01
```

For efficient comparison, measurement values are converted into scaled integers internally.

### Conversion Examples

| Measurement | CSV Value | Internal Value |
|---|---:|---:|
| Diameter | 25.000 mm | 25000 µm |
| Diameter | 25.050 mm | 25050 µm |
| Length | 100.000 mm | 100000 µm |
| Length | 99.900 mm | 99900 µm |
| Roughness | 1.20 µm | 120 |

Diameter and length are multiplied by 1000.

Roughness is multiplied by 100.

This approach avoids direct floating-point comparisons during inspection classification.

The CSV loading function reads decimal values, converts them into scaled integers and checks for invalid or duplicate records.

### Dataset Details

| Dataset | Number of Records |
|---|---:|
| Small Dataset | 10 |
| Large Dataset | 10000 |
| Total | 10010 |

The supplied CSV measurement values are preserved without modification.

## 6. Testing and Validation

The system was tested using normal cases, boundary cases and algorithm operations.

### Test Results

| Test Category | Tests Passed |
|---|---:|
| Classification | 3 |
| Boundary Conditions | 5 |
| Manager Operations | 3 |
| Searching | 3 |
| Sorting | 3 |
| **Total** | **17** |

### Test Summary

- Total Tests: 17
- Passed: 17
- Failed: 0

### Boundary Testing

The following conditions were tested:

- Lower diameter limit: 24.950 mm.
- Upper diameter limit: 25.050 mm.
- Lower length limit: 99.900 mm.
- Upper length limit: 100.100 mm.
- Maximum roughness: 1.60 µm.

All 17 test cases passed successfully.

## 7. Performance Benchmarking

The sorting algorithms were tested with datasets of different sizes.

The benchmark measured execution time in milliseconds.

### Sorting Performance Results

| Records | Insertion Sort (ms) | Merge Sort (ms) | Quick Sort (ms) |
|---:|---:|---:|---:|
| 1000 | 68.185 | 3.366 | 2.353 |
| 10000 | 3598.885 | 61.350 | 35.418 |
| 100000 | Skipped | 675.862 | 444.437 |

Insertion Sort was skipped for 100000 records because of its high time complexity.

### Memory Usage

The following values represent estimated vector storage.

| Records | Estimated Memory |
|---:|---:|
| 1000 | 112 KB |
| 10000 | 1792 KB |
| 100000 | 14336 KB |

### Performance Analysis

- Insertion Sort performs well only with smaller datasets.
- Merge Sort provides consistent performance for larger datasets.
- Quick Sort achieved the lowest execution time in the recorded benchmark.
- Memory usage increases as the number of records increases.

Based on the recorded results, Quick Sort was faster than Merge Sort for the tested datasets.

## 8. Complexity Analysis

| Operation | Time Complexity |
|---|---|
| Add Record | O(1) average |
| Linear Search | O(n) |
| Binary Search | O(log n) |
| Insertion Sort | O(n²) |
| Merge Sort | O(n log n) |
| Quick Sort | Average O(n log n) |
| Batch Analysis | O(n) |
| Machine Analysis | Depends on implementation |

The vector is used to store records, while sorting and searching algorithms support efficient record management and retrieval.

## 9. Industrial Relevance

The Automotive Component Inspection System represents a basic quality-control process used in automotive manufacturing.

It helps to:

- Identify components that do not meet measurement specifications.
- Reduce manual inspection effort.
- Maintain inspection records.
- Identify batches with higher rejection rates.
- Compare machine performance.
- Support quality-control decisions.

Such a system can be extended for real manufacturing environments by integrating measurement devices and database storage.

## 10. Limitations and Future Enhancements

### Current Limitations

- The application is console-based.
- Records are stored using CSV files.
- Inspection limits are predefined.
- Benchmark results depend on the computer and execution environment.

### Future Enhancements

- Develop a graphical user interface.
- Integrate automatic measurement devices.
- Add database support.
- Generate automated PDF inspection reports.
- Provide graphical quality analysis dashboards.

## 11. Conclusion

The Automotive Component Inspection System was successfully developed using C++17.

The project demonstrates the practical application of data structures and algorithms in an automotive quality-inspection scenario.

The system supports record management, measurement classification, searching, sorting, batch analysis, machine performance analysis and quality reporting.

All 17 test cases passed successfully.

Performance benchmarking demonstrated the difference between sorting algorithms as dataset size increased.

Overall, the project provides a basic and practical example of how data structures and algorithms can support quality inspection in the automotive industry.
