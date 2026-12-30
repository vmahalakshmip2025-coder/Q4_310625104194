#ifndef MANAGER_H
#define MANAGER_H

#include <vector>
#include "Record.h"

using namespace std;

class Manager
{
private:
    vector<Record> records;

public:
    void addRecord(const Record& record);

    vector<Record>& getRecords();

    const vector<Record>& getRecords() const;

    void clearRecords();

    int getCount() const;
};

#endif
