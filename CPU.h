#ifndef CPU_H
#define CPU_H

#include "Registers.h"
#include "ALU.h"

class Memory;
class Instruction;

class CPU {
private:
    Registers registers;
    int program_counter;
    bool halted;
    ALU alu;

public:
    CPU();
    void set_pc(int pc);
    int get_pc() const;
    void set_halted(bool h);
    bool is_halted() const;
    Registers& get_registers();
    ALU& get_alu();
    void fetch(Memory& memory);
    Instruction* decode(Memory& memory);
    void execute(Instruction* instr, Memory& memory);
};

#endif