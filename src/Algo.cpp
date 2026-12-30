#include "Algo.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

// Linear search
int Algo::linearSearch(const vector<Record>& records,
                       const string& serial)
{
    for (int i = 0; i < (int)records.size(); i++)
    {
        if (records[i].getSerial() == serial)
            return i;
    }

    return -1;
}

// Binary search
int Algo::binarySearch(const vector<Record>& records,
                       const string& serial)
{
    int low = 0;
    int high = (int)records.size() - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (records[mid].getSerial() == serial)
            return mid;

        if (records[mid].getSerial() < serial)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

// Insertion sort
void Algo::insertionSort(vector<Record>& records)
{
    for (int i = 1; i < (int)records.size(); i++)
    {
        Record key = records[i];
        int j = i - 1;

        while (j >= 0 &&
               records[j].getSerial() > key.getSerial())
        {
            records[j + 1] = records[j];
            j--;
        }

        records[j + 1] = key;
    }
}

// Merge sort helper
void mergeRecords(vector<Record>& records,
                  int left, int mid, int right)
{
    vector<Record> temp;
    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right)
    {
        if (records[i].getSerial() <= records[j].getSerial())
            temp.push_back(records[i++]);
        else
            temp.push_back(records[j++]);
    }

    while (i <= mid)
        temp.push_back(records[i++]);

    while (j <= right)
        temp.push_back(records[j++]);

    for (int k = 0; k < (int)temp.size(); k++)
        records[left + k] = temp[k];
}

// Merge sort recursive function
void mergeDivide(vector<Record>& records, int left, int right)
{
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    mergeDivide(records, left, mid);
    mergeDivide(records, mid + 1, right);

    mergeRecords(records, left, mid, right);
}

// Merge sort
void Algo::mergeSort(vector<Record>& records)
{
    if (!records.empty())
        mergeDivide(records, 0, (int)records.size() - 1);
}

// Quick sort partition
int partitionRecords(vector<Record>& records,
                     int low, int high)
{
    string pivot = records[high].getSerial();
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (records[j].getSerial() <= pivot)
        {
            i++;
            swap(records[i], records[j]);
        }
    }

    swap(records[i + 1], records[high]);
    return i + 1;
}

// Quick sort recursive function
void quickDivide(vector<Record>& records, int low, int high)
{
    if (low < high)
    {
        int pivot = partitionRecords(records, low, high);

        quickDivide(records, low, pivot - 1);
        quickDivide(records, pivot + 1, high);
    }
}

// Quick sort
void Algo::quickSort(vector<Record>& records)
{
    if (!records.empty())
        quickDivide(records, 0, (int)records.size() - 1);
}

// Default sorting method
void Algo::sortBySerial(vector<Record>& records)
{
    mergeSort(records);
}

// Batch rejection report
void Algo::showBatchReport(const vector<Record>& records)
{
    cout << "\n===== BATCH REJECTION REPORT =====\n";

    for (int i = 0; i < (int)records.size(); i++)
    {
        string batch = records[i].getBatch();
        bool alreadyShown = false;

        for (int k = 0; k < i; k++)
        {
            if (records[k].getBatch() == batch)
                alreadyShown = true;
        }

        if (alreadyShown)
            continue;

        int total = 0;
        int rejected = 0;

        for (const Record& r : records)
        {
            if (r.getBatch() == batch)
            {
                total++;

                if (r.getStatus() == "REJECTED")
                    rejected++;
            }
        }

        double rate = total == 0 ? 0 :
                      rejected * 100.0 / total;

        cout << batch << " | Total: " << total
             << " | Rejected: " << rejected
             << " | Rate: " << fixed << setprecision(2)
             << rate << "%\n";
    }
}

// Machine performance report
void Algo::showMachineReport(const vector<Record>& records)
{
    cout << "\n===== MACHINE PERFORMANCE =====\n";

    vector<string> machines;

    for (const Record& r : records)
    {
        bool found = false;

        for (const string& m : machines)
        {
            if (m == r.getMachine())
                found = true;
        }

        if (!found)
            machines.push_back(r.getMachine());
    }

    double worstRate = -1;
    string worstMachine = "";

    for (const string& machine : machines)
    {
        int total = 0;
        int rejected = 0;

        for (const Record& r : records)
        {
            if (r.getMachine() == machine)
            {
                total++;

                if (r.getStatus() == "REJECTED")
                    rejected++;
            }
        }

        double rate = rejected * 100.0 / total;

        cout << machine << " | Total: " << total
             << " | Rejected: " << rejected
             << " | Rate: " << fixed << setprecision(2)
             << rate << "%\n";

        if (rate > worstRate)
        {
            worstRate = rate;
            worstMachine = machine;
        }
    }

    if (!worstMachine.empty())
        cout << "\nWorst-performing machine: "
             << worstMachine << endl;
}

// Top 10 diameter deviations
void Algo::showTopDeviations(const vector<Record>& records)
{
    vector<Record> temp = records;

    for (int i = 0; i < (int)temp.size() - 1; i++)
    {
        int maxIndex = i;

        for (int j = i + 1; j < (int)temp.size(); j++)
        {
            if (temp[j].getDeviation() >
                temp[maxIndex].getDeviation())
            {
                maxIndex = j;
            }
        }

        swap(temp[i], temp[maxIndex]);
    }

    cout << "\n===== TOP 10 DEVIATIONS =====\n";

    int limit = temp.size() < 10 ? (int)temp.size() : 10;

    for (int i = 0; i < limit; i++)
    {
        cout << temp[i].getSerial()
             << " | Diameter: "
             << fixed << setprecision(3)
             << temp[i].getDiameter() / 1000.0
             << " mm | Deviation: "
             << temp[i].getDeviation() / 1000.0
             << " mm | Status: "
             << temp[i].getStatus() << endl;
    }
}

// Overall quality report
void Algo::showQualityReport(const vector<Record>& records)
{
    int accepted = 0;
    int reinspection = 0;
    int rejected = 0;

    for (const Record& r : records)
    {
        string status = r.getStatus();

        if (status == "ACCEPTED")
            accepted++;
        else if (status == "REINSPECTION")
            reinspection++;
        else
            rejected++;
    }

    cout << "\n===== QUALITY REPORT =====\n";
    cout << "Total records: " << records.size() << endl;
    cout << "Accepted: " << accepted << endl;
    cout << "Reinspection: " << reinspection << endl;
    cout << "Rejected: " << rejected << endl;
}
