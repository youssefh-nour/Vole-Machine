#ifndef MEMORY_H
#define MEMORY_H

#include <iostream>
using namespace std;

class Memory {
private:
    char unsigned cells[256];
public:
    unsigned char get_celladdress(int address);
    void set_celladdress(int address, unsigned char value);
    void clear();
};

#endif