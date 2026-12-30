
#include "Menu.h"
#include "CSV.h"
#include "Algo.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <limits>
#include <chrono>
#include <stdexcept>
#include <cstdlib>

using namespace std;

// Convert decimal text into integer units
bool convertDecimal(string value, int decimals, int& result)
{
    if (value.empty())
        return false;

    stringstream ss(value);
    string whole, fraction;

    getline(ss, whole, '.');

    if (getline(ss, fraction))
    {
        if (fraction.size() > decimals)
            return false;
    }

    if (whole.empty())
        return false;

    long long number = 0;

    for (char c : whole)
    {
        if (c < '0' || c > '9')
            return false;

        number = number * 10 + (c - '0');
    }

    for (char c : fraction)
    {
        if (c < '0' || c > '9')
            return false;

        number = number * 10 + (c - '0');
    }

    for (int i = fraction.size(); i < decimals; i++)
        number *= 10;

    if (number > numeric_limits<int>::max())
        return false;

    result = static_cast<int>(number);
    return true;
}

// Convert integer units back into decimal text
string formatDecimal(int value, int decimals)
{
    int divisor = (decimals == 3) ? 1000 : 100;

    stringstream ss;
    ss << fixed << setprecision(decimals)
       << static_cast<double>(value) / divisor;

    return ss.str();
}

// Read a text value
string readText(string prompt)
{
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

// Read and validate a measurement
int readDecimal(string prompt, int decimals, bool allowZero = false)
{
    string value;
    int result;

    while (true)
    {
        cout << prompt;
        getline(cin, value);

        if (convertDecimal(value, decimals, result) &&
            (allowZero || result > 0))
            return result;

        cout << "Invalid decimal value. Try again.\n";
    }
}

// Display one record
void displayRecord(const Record& r)
{
    cout << left
         << setw(14) << r.getSerial()
         << setw(12) << r.getBatch()
         << setw(13) << formatDecimal(r.getDiameter(), 3)
         << setw(13) << formatDecimal(r.getLength(), 3)
         << setw(15) << formatDecimal(r.getRoughness(), 2)
         << setw(10) << r.getMachine()
         << r.getStatus() << endl;
}

// Display records in pages
void displayPages(const vector<Record>& records)
{
    if (records.empty())
    {
        cout << "No records available.\n";
        return;
    }

    int pageSize = 20;
    int total = (int)records.size();

    for (int start = 0; start < total; start += pageSize)
    {
        cout << "\n===== RECORDS =====\n";

        cout << left
             << setw(14) << "Serial"
             << setw(12) << "Batch"
             << setw(13) << "Diameter"
             << setw(13) << "Length"
             << setw(15) << "Roughness"
             << setw(10) << "Machine"
             << "Status\n";

        int end = start + pageSize;

        if (end > total)
            end = total;

        for (int i = start; i < end; i++)
            displayRecord(records[i]);

        cout << "\nShowing " << end << " of " << total << " records.\n";

        if (end < total)
        {
            cout << "Press Enter for next page...";
            cin.get();
        }
    }
}

// Add a new inspection record
void addNewRecord(Manager& manager)
{
    cout << "\n===== ADD INSPECTION RECORD =====\n";

    string serial = readText("Serial number: ");

    if (serial.empty())
    {
        cout << "Serial number cannot be empty.\n";
        return;
    }

    if (Algo::linearSearch(manager.getRecords(), serial) != -1)
    {
        cout << "Duplicate serial number.\n";
        return;
    }

    string batch = readText("Batch: ");

    int diameter = readDecimal("Diameter (mm): ", 3);
    int length = readDecimal("Length (mm): ", 3);
    int roughness = readDecimal("Roughness (um): ", 2, true);

    string machine = readText("Machine ID: ");

    if (batch.empty() || machine.empty())
    {
        cout << "Batch and machine cannot be empty.\n";
        return;
    }

    Record record(serial, batch, diameter,
                  length, roughness, machine);

    manager.addRecord(record);

    cout << "Record added successfully.\n";
    cout << "Inspection status: " << record.getStatus() << endl;
}

// Compare linear and binary search
void compareSearch(const vector<Record>& records)
{
    if (records.empty())
    {
        cout << "No records available.\n";
        return;
    }

    string serial = readText("Enter serial number to search: ");

    vector<Record> sortedRecords = records;
    Algo::sortBySerial(sortedRecords);

    const int repetitions = 1000;
    volatile int result = -1;

    auto start1 = chrono::steady_clock::now();

    for (int i = 0; i < repetitions; i++)
        result = Algo::linearSearch(records, serial);

    auto end1 = chrono::steady_clock::now();

    auto start2 = chrono::steady_clock::now();

    for (int i = 0; i < repetitions; i++)
        result = Algo::binarySearch(sortedRecords, serial);

    auto end2 = chrono::steady_clock::now();

    double linearTime =
        chrono::duration<double, milli>(end1 - start1).count();

    double binaryTime =
        chrono::duration<double, milli>(end2 - start2).count();

    cout << fixed << setprecision(4);
    cout << "Linear search: " << linearTime << " ms\n";
    cout << "Binary search: " << binaryTime << " ms\n";

    cout << "Linear search result: "
         << (Algo::linearSearch(records, serial) != -1
             ? "Found" : "Not found") << endl;

    cout << "Binary search result: "
         << (Algo::binarySearch(sortedRecords, serial) != -1
             ? "Found" : "Not found") << endl;
}

// Sort and display records
void sortAndDisplay(const vector<Record>& records)
{
    if (records.empty())
    {
        cout << "No records available.\n";
        return;
    }

    vector<Record> sortedRecords = records;

    cout << "\n1. Insertion Sort\n";
    cout << "2. Merge Sort\n";
    cout << "3. Quick Sort\n";
    cout << "Enter choice: ";

    string input;
    getline(cin, input);

    int choice;

    try
    {
        size_t pos;
        choice = stoi(input, &pos);

        if (pos != input.size())
            throw invalid_argument("Invalid choice");
    }
    catch (...)
    {
        cout << "Invalid choice.\n";
        return;
    }

    auto start = chrono::steady_clock::now();

    if (choice == 1)
        Algo::insertionSort(sortedRecords);
    else if (choice == 2)
        Algo::mergeSort(sortedRecords);
    else if (choice == 3)
        Algo::quickSort(sortedRecords);
    else
    {
        cout << "Invalid choice.\n";
        return;
    }

    auto end = chrono::steady_clock::now();

    double time =
        chrono::duration<double, milli>(end - start).count();

    cout << fixed << setprecision(4);
    cout << "Sorting time: " << time << " ms\n";

    displayPages(sortedRecords);
}

// Main menu
void Menu::display()
{
    CSV csv;
    int choice;

    do
    {
        cout << "\n===== AUTOMOTIVE COMPONENT INSPECTION =====\n";
        cout << "Records: " << manager.getCount() << endl;

        cout << "1. Add inspection record\n";
        cout << "2. Load records from CSV\n";
        cout << "3. Save records to CSV\n";
        cout << "4. Linear Search\n";
        cout << "5. Binary Search\n";
        cout << "6. Compare search timings\n";
        cout << "7. Sort records\n";
        cout << "8. Batch rejection report\n";
        cout << "9. Machine ranking\n";
        cout << "10. Top 10 deviations\n";
        cout << "11. Quality report\n";
        cout << "12. Display records (pages)\n";
        cout << "13. Clear all records\n";
        cout << "14. Exit\n";
        cout << "Enter choice: ";

        string input;
        getline(cin, input);

        try
        {
            size_t pos;
            choice = stoi(input, &pos);

            if (pos != input.size())
                throw invalid_argument("Invalid choice");
        }
        catch (...)
        {
            cout << "Please enter a valid menu number.\n";
            continue;
        }

        switch (choice)
        {
            case 1:
                addNewRecord(manager);
                break;

            case 2:
            {
                string filename = readText(
                    "Enter CSV filename (example: data/small.csv): ");

                csv.load(filename, manager);
                break;
            }

            case 3:
            {
                string filename = readText(
                    "Enter CSV filename to save: ");

                csv.save(filename, manager);
                break;
            }

            case 4:
            {
                string serial = readText("Enter serial number: ");

                int index = Algo::linearSearch(
                    manager.getRecords(), serial);

                if (index != -1)
                    displayRecord(manager.getRecords()[index]);
                else
                    cout << "Record not found.\n";

                break;
            }

            case 5:
            {
                string serial = readText("Enter serial number: ");

                vector<Record> sortedRecords = manager.getRecords();
                Algo::sortBySerial(sortedRecords);

                int index = Algo::binarySearch(sortedRecords, serial);

                if (index != -1)
                    displayRecord(sortedRecords[index]);
                else
                    cout << "Record not found.\n";

                break;
            }

            case 6:
                compareSearch(manager.getRecords());
                break;

            case 7:
                sortAndDisplay(manager.getRecords());
                break;

            case 8:
                Algo::showBatchReport(manager.getRecords());
                break;

            case 9:
                Algo::showMachineReport(manager.getRecords());
                break;

            case 10:
                Algo::showTopDeviations(manager.getRecords());
                break;

            case 11:
                Algo::showQualityReport(manager.getRecords());
                break;

            case 12:
                displayPages(manager.getRecords());
                break;

            case 13:
                manager.clearRecords();
                cout << "All records cleared.\n";
                break;

            case 14:
                cout << "Exiting program.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 14);
}
