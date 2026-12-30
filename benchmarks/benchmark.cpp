
#include "../include/Algo.h"

#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <random>
#include <algorithm>
using namespace std;

// Generate benchmark records
vector<Record> createRecords(int count)
{
    vector<Record> records;
    mt19937 generator(42);

    for (int i = 1; i <= count; i++)
    {
        records.push_back(
            Record("SH-" + to_string(i),
                   "BATCH-01",
                   25025,
                   100000,
                   120,
                   "M-01")
        );
    }

    // Shuffle records using Fisher-Yates method
    for (int i = count - 1; i > 0; i--)
    {
        int j = generator() % (i + 1);
        swap(records[i], records[j]);
    }

    return records;
}

// Measure sorting time
double measureTime(vector<Record>& records, int choice)
{
    auto start = chrono::steady_clock::now();

    if (choice == 1)
        Algo::insertionSort(records);
    else if (choice == 2)
        Algo::mergeSort(records);
    else if (choice == 3)
        Algo::quickSort(records);

    auto end = chrono::steady_clock::now();

    return chrono::duration<double, milli>(end - start).count();
}

// Check sorting result
bool isSorted(const vector<Record>& records)
{
    for (int i = 1; i < (int)records.size(); i++)
    {
        if (records[i - 1].getSerial() >
            records[i].getSerial())
            return false;
    }

    return true;
}

// Run one sorting test
void runTest(const vector<Record>& original, int method)
{
    vector<Record> records = original;

    double time = measureTime(records, method);

    if (isSorted(records))
        cout << fixed << setprecision(3) << time << " ms";
    else
        cout << "FAILED";
}


int main()
{
    int sizes[] = {1000, 10000, 100000};

    cout << "\n===== SORTING PERFORMANCE BENCHMARK =====\n\n";

    cout << left
         << setw(15) << "Records"
         << setw(18) << "Insertion"
         << setw(18) << "Merge"
         << setw(18) << "Quick" << "\n";

    cout << string(69, '-') << "\n";

    for (int size : sizes)
    {
        vector<Record> records = createRecords(size);

        vector<Record> insertion = records;
        vector<Record> merge = records;
        vector<Record> quick = records;

        cout << left << setw(15) << size;

        if (size <= 10000)
        {
            double t1 = measureTime(insertion, 1);
            cout << fixed << setprecision(3)
                 << setw(18) << t1;
        }
        else
        {
            cout << setw(18) << "Skipped";
        }

        double t2 = measureTime(merge, 2);
        double t3 = measureTime(quick, 3);

        cout << fixed << setprecision(3)
             << setw(18) << t2
             << setw(18) << t3 << "\n";

        size_t memory = records.capacity() * sizeof(Record);

        cout << "Estimated vector storage: "
             << fixed << setprecision(2)
             << memory / 1024.0 << " KB\n\n";
    }

    cout << "Benchmark completed.\n";

    return 0;
}
