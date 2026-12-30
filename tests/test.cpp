
#include "../include/Record.h"
#include "../include/Manager.h"
#include "../include/Algo.h"

#include <iostream>
#include <vector>

using namespace std;

int passed = 0;
int failed = 0;

// Check test result
void check(string testName, bool condition)
{
    if (condition)
    {
        cout << "[PASS] " << testName << endl;
        passed++;
    }
    else
    {
        cout << "[FAIL] " << testName << endl;
        failed++;
    }
}

int main()
{
    cout << "\n===== AUTOMOTIVE INSPECTION TESTS =====\n";

    // Classification tests
    Record r1("SH-001", "B01", 25000,
              100000, 120, "M01");

    Record r2("SH-002", "B01", 25060,
              100000, 120, "M01");

    Record r3("SH-003", "B01", 25100,
              100000, 120, "M01");

    check("Accepted record", r1.getStatus() == "ACCEPTED");
    check("Reinspection record", r2.getStatus() == "REINSPECTION");
    check("Rejected record", r3.getStatus() == "REJECTED");

    // Diameter boundary tests
    Record r4("SH-004", "B01", 24950,
              100000, 120, "M01");

    Record r5("SH-005", "B01", 25050,
              100000, 120, "M01");

    check("Lower diameter limit", r4.getStatus() == "ACCEPTED");
    check("Upper diameter limit", r5.getStatus() == "ACCEPTED");

    // Length boundary tests
    Record r6("SH-006", "B01", 25000,
              99900, 120, "M01");

    Record r7("SH-007", "B01", 25000,
              100100, 120, "M01");

    check("Lower length limit", r6.getStatus() == "ACCEPTED");
    check("Upper length limit", r7.getStatus() == "ACCEPTED");

    // Roughness boundary test
    Record r8("SH-008", "B01", 25000,
              100000, 160, "M01");

    check("Maximum roughness limit",
          r8.getStatus() == "ACCEPTED");

    // Manager tests
    Manager manager;

    check("Initially empty", manager.getCount() == 0);

    manager.addRecord(r1);
    manager.addRecord(r2);

    check("Add records", manager.getCount() == 2);

    // Search tests
    vector<Record> records = manager.getRecords();

    check("Linear search",
          Algo::linearSearch(records, "SH-001") == 0);

    Algo::sortBySerial(records);

    check("Binary search",
          Algo::binarySearch(records, "SH-002") != -1);

    check("Search missing record",
          Algo::linearSearch(records, "SH-999") == -1);

    // Sorting tests
    vector<Record> insertionRecords = manager.getRecords();
    vector<Record> mergeRecords = manager.getRecords();
    vector<Record> quickRecords = manager.getRecords();

    insertionRecords.push_back(r3);
    mergeRecords.push_back(r3);
    quickRecords.push_back(r3);

    Algo::insertionSort(insertionRecords);
    Algo::mergeSort(mergeRecords);
    Algo::quickSort(quickRecords);

    check("Insertion sort",
          insertionRecords[0].getSerial() == "SH-001");

    check("Merge sort",
          mergeRecords[0].getSerial() == "SH-001");

    check("Quick sort",
          quickRecords[0].getSerial() == "SH-001");

    // Clear records
    manager.clearRecords();

    check("Clear records", manager.getCount() == 0);

    // Final result
    cout << "\n===== TEST SUMMARY =====\n";
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;
    cout << "Total: " << passed + failed << endl;

    return failed == 0 ? 0 : 1;
}
