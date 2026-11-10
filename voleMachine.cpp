#include "VoleMachine.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <iomanip>

VoleMachine::VoleMachine() {
}

void VoleMachine::load_program_from_file(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return;
    }
    std::string line;
    int address = 0;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string byte_str;
        while (ss >> byte_str) {
            if (byte_str.length() == 2) {
                unsigned char byte_val = std::stoi(byte_str, nullptr, 16);
                memory.set_celladdress(address++, byte_val);
            }
        }
    }
    file.close();
}

void VoleMachine::step() {
    if (cpu.is_halted()) return;
    Instruction* instr = cpu.decode(memory);
    if (instr != nullptr) {
        cpu.execute(instr, memory);
        delete instr;
    } else {
        cpu.set_halted(true);
    }
}

void VoleMachine::run() {
    while (!cpu.is_halted()) {
        step();
    }
}

void VoleMachine::reset() {
    memory = Memory();
    cpu = CPU();
}

void VoleMachine::display_state() const {
}

CPU& VoleMachine::get_cpu() {
    return cpu;
}

Memory& VoleMachine::get_memory() {
    return memory;
}