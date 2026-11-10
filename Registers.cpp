#include "Registers.h"

unsigned char Registers::get_register(int index) {
    if (index < 0 || index >= 16) {
        cout << index << " is out of range" << endl;
        return 0;
    }
    return registers[index];
}

void Registers::set_register(int index, unsigned char value) {
    if (index < 0 || index >= 16) {
        cout << index << " is out of range" << endl;
        return;
    }
    registers[index] = value;
}

void Registers::clear() {
    for (int index = 0; index < 16; index++) {
        registers[index] = 0;
    }
}