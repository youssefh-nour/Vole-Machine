#ifndef VOLE_MACHINE_H
#define VOLE_MACHINE_H

#include <string>
#include "Memory.h"
#include "CPU.h"
#include "Registers.h"
#include "ALU.h"
#include "Instruction.h"

class VoleMachine {
private:
    Memory memory;
    CPU cpu;

public:
    VoleMachine();

    void load_program_from_file(const std::string& filename);
    void step();
    void run();
    void reset();
    void display_state() const;

    CPU& get_cpu();
    Memory& get_memory();
};

#endif