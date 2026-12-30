#ifndef RECORD_H
#define RECORD_H

#include <string>
using namespace std;

class Record
{
private:
    string serial;
    string batch;
    int diameterUm;
    int lengthUm;
    int roughnessHundredthsUm;
    string machine;

public:
    Record();

    Record(string s, string b, int d,
           int l, int r, string m);

    string getSerial() const;
    string getBatch() const;
    int getDiameter() const;
    int getLength() const;
    int getRoughness() const;
    string getMachine() const;

    int getDeviation() const;
    string getStatus() const;
};

#endif