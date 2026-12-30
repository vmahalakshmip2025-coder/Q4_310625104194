
#include "Record.h"
#include <cstdlib>

// Default constructor
Record::Record()
{
    serial = "";
    batch = "";
    diameterUm = 0;
    lengthUm = 0;
    roughnessHundredthsUm = 0;
    machine = "";
}

// Parameterized constructor
Record::Record(string s, string b, int d,
               int l, int r, string m)
{
    serial = s;
    batch = b;
    diameterUm = d;
    lengthUm = l;
    roughnessHundredthsUm = r;
    machine = m;
}

// Getter functions
string Record::getSerial() const { return serial; }
string Record::getBatch() const { return batch; }
int Record::getDiameter() const { return diameterUm; }
int Record::getLength() const { return lengthUm; }
int Record::getRoughness() const { return roughnessHundredthsUm; }
string Record::getMachine() const { return machine; }

// Calculate diameter deviation
int Record::getDeviation() const
{
    return abs(diameterUm - 25000);
}

// Classify inspection result
string Record::getStatus() const
{
    int deviation = getDeviation();

    bool lengthOK =
        (lengthUm >= 99900 && lengthUm <= 100100);

    bool roughnessOK =
        (roughnessHundredthsUm <= 160);

    if (deviation <= 50 && lengthOK && roughnessOK)
        return "ACCEPTED";

    if (deviation > 50 && deviation <= 70 &&
        lengthOK && roughnessOK)
        return "REINSPECTION";

    return "REJECTED";
}
