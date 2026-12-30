#ifndef CSV_H
#define CSV_H

#include <string>
#include "Manager.h"

using namespace std;

class CSV
{
public:
    bool load(const string& filename, Manager& manager);

    bool save(const string& filename, const Manager& manager);
};

#endif
