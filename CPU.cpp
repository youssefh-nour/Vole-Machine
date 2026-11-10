#include "CPU.h"
#include "Memory.h"
#include "Instruction.h"

CPU::CPU() {
    program_counter = 0;
    halted = false;
}

void CPU::set_pc(int pc) {
    program_counter = pc;
}

int CPU::get_pc() const {
    return program_counter;
}

void CPU::set_halted(bool h) {
    halted = h;
}

bool CPU::is_halted() const {
    return halted;
}

Registers& CPU::get_registers() {
    return registers;
}

ALU& CPU::get_alu() {
    return alu;
}

void CPU::fetch(Memory& memory) {
}

Instruction* CPU::decode(Memory& memory) {
    unsigned char first_byte = memory.get_celladdress(program_counter);
    unsigned char second_byte = memory.get_celladdress(program_counter + 1);

    int opcode = (first_byte >> 4) & 0x0F;

    if (opcode == 12 && (first_byte & 0x0F) == 0) {
        return new Halt();
    } else if (opcode == 0) {
        return new Halt();
    } else if (opcode == 1) {
        int reg = first_byte & 0x0F;
        int addr = second_byte;
        return new Load(reg, addr, false);
    } else if (opcode == 2) {
        int reg = first_byte & 0x0F;
        int val = second_byte;
        return new Load(reg, val, true);
    } else if (opcode == 3) {
        int reg = first_byte & 0x0F;
        int addr = second_byte;
        return new Store(reg, addr);
    } else if (opcode == 4) {
        int src_reg = (second_byte >> 4) & 0x0F; 
        int dest_reg = second_byte & 0x0F;
        return new Move(dest_reg, src_reg);
    } else if (opcode == 5) {
        int dest_reg = first_byte & 0x0F;
        int reg1 = (second_byte >> 4) & 0x0F;
        int reg2 = second_byte & 0x0F;
        return new Add(dest_reg, reg1, reg2);
    } else if (opcode == 7) {
        int dest_reg = first_byte & 0x0F;
        int reg1 = (second_byte >> 4) & 0x0F;
        int reg2 = second_byte & 0x0F;
        return new Or(dest_reg, reg1, reg2);
    } else if (opcode == 8) {
        int dest_reg = first_byte & 0x0F;
        int reg1 = (second_byte >> 4) & 0x0F;
        int reg2 = second_byte & 0x0F;
        return new And(dest_reg, reg1, reg2);
    } else if (opcode == 9) {
        int dest_reg = first_byte & 0x0F;
        int reg1 = (second_byte >> 4) & 0x0F;
        int reg2 = second_byte & 0x0F;
        return new Xor(dest_reg, reg1, reg2);
    } else if (opcode == 10) {
        int reg_index = first_byte & 0x0F;
        int steps = second_byte & 0x0F;
        return new Rotate(reg_index, steps);
    } else if (opcode == 11) {
        int reg_index = first_byte & 0x0F;
        int target_address = second_byte;
        return new JumpEq(reg_index, target_address);
    } else if (opcode == 6) {
        int dest_reg = first_byte & 0x0F;
        int reg1 = (second_byte >> 4) & 0x0F;
        int reg2 = second_byte & 0x0F;
        return new AddFloat(dest_reg, reg1, reg2);
    }

    return nullptr;
}

void CPU::execute(Instruction* instr, Memory& memory) {
    if (instr != nullptr) {
        instr->execute(*this, memory);
    }
}