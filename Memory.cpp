#include "Memory.h"

unsigned char Memory::get_celladdress(int address) {
    if (address < 0 || address >= 256) {
        cout << address << " is out of range" << endl;
        return 0;
    }
    return cells[address];
}

void Memory::set_celladdress(int address, unsigned char value) {
    if (address < 0 || address >= 256) {
        cout << address << " is out of range" << endl;
        return;
    }
    cells[address] = value;
}

void Memory::clear() {
    for (int address = 0; address < 256; address++) {
        cells[address] = 0;
    }
}