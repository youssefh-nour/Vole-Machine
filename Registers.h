#ifndef REGISTERS_H
#define REGISTERS_H

#include <iostream>
using namespace std;

class Registers {
private:
    unsigned char registers[16];
public:
    unsigned char get_register(int index);
    void set_register(int index, unsigned char value);
    void clear();
};

#endif