#include "CSV.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <unordered_set>
#include <cmath>
#include <limits>

using namespace std;

// Convert decimal text into an integer value
bool csvConvertDecimal(string value, int decimals, int& result)
{
    if (value.empty())
        return false;

    stringstream ss(value);
    double number;

    ss >> number;

    if (!ss || !ss.eof() || !isfinite(number) || number < 0)
        return false;

    double multiplier = (decimals == 3) ? 1000.0 : 100.0;
    double scaled = number * multiplier;

    if (scaled > numeric_limits<int>::max())
        return false;

    result = static_cast<int>(round(scaled));
    return true;
}

// Convert integer value back into decimal text
string csvFormatDecimal(int value, int decimals)
{
    double number = static_cast<double>(value);

    if (decimals == 3)
        number /= 1000.0;
    else
        number /= 100.0;

    stringstream ss;
    ss << fixed << setprecision(decimals) << number;

    return ss.str();
}

// Load CSV file
bool CSV::load(const string& filename, Manager& manager)
{
    ifstream file(filename);

    if (!file)
    {
        cout << "Unable to open file.\n";
        return false;
    }

    string line;
    getline(file, line);

    int loaded = 0;
    int skipped = 0;

    unordered_set<string> serials;

    for (const Record& r : manager.getRecords())
        serials.insert(r.getSerial());

    while (getline(file, line))
    {
        if (line.empty())
            continue;

        stringstream ss(line);

        string serial, batch, diameter, length;
        string roughness, machine;

        getline(ss, serial, ',');
        getline(ss, batch, ',');
        getline(ss, diameter, ',');
        getline(ss, length, ',');
        getline(ss, roughness, ',');
        getline(ss, machine, ',');

        int d, l, r;

        if (serial.empty() || batch.empty() || machine.empty() ||
            !csvConvertDecimal(diameter, 3, d) ||
            !csvConvertDecimal(length, 3, l) ||
            !csvConvertDecimal(roughness, 2, r) ||
            serials.count(serial))
        {
            skipped++;
            continue;
        }

        manager.addRecord(Record(serial, batch, d, l, r, machine));

        serials.insert(serial);
        loaded++;
    }

    cout << "Loaded: " << loaded
         << " | Skipped: " << skipped << "\n";

    return true;
}

// Save records into CSV file
bool CSV::save(const string& filename, const Manager& manager)
{
    ofstream file(filename);

    if (!file)
    {
        cout << "Unable to save file.\n";
        return false;
    }

    file << "serial,batch,diameter_mm,length_mm,roughness_um,machine\n";

    for (const Record& r : manager.getRecords())
    {
        file << r.getSerial() << ","
             << r.getBatch() << ","
             << csvFormatDecimal(r.getDiameter(), 3) << ","
             << csvFormatDecimal(r.getLength(), 3) << ","
             << csvFormatDecimal(r.getRoughness(), 2) << ","
             << r.getMachine() << "\n";
    }

    cout << "File saved successfully.\n";
    return true;
}
