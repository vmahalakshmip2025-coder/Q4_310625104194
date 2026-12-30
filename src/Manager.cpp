#include "Manager.h"

// Add a new record
void Manager::addRecord(const Record& record)
{
    records.push_back(record);
}

// Return records for modification
vector<Record>& Manager::getRecords()
{
    return records;
}

// Return records for reading only
const vector<Record>& Manager::getRecords() const
{
    return records;
}

// Clear all records
void Manager::clearRecords()
{
    records.clear();
}

// Return total number of records
int Manager::getCount() const
{
    return static_cast<int>(records.size());
}
