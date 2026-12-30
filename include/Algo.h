
#ifndef ALGO_H
#define ALGO_H

#include <vector>
#include <string>
#include "Record.h"

using namespace std;

class Algo
{
public:
    // Searching
    static int linearSearch(const vector<Record>& records,
                            const string& serial);

    static int binarySearch(const vector<Record>& records,
                            const string& serial);

    // Sorting
    static void sortBySerial(vector<Record>& records);

    static void insertionSort(vector<Record>& records);

    static void mergeSort(vector<Record>& records);

    static void quickSort(vector<Record>& records);

    // Reports
    static void showBatchReport(const vector<Record>& records);

    static void showMachineReport(const vector<Record>& records);

    static void showTopDeviations(const vector<Record>& records);

    static void showQualityReport(const vector<Record>& records);
};

#endif
