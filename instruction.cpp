#include "Instruction.h"
#include "CPU.h"
#include "Memory.h"
#include "Registers.h"
#include "ALU.h"

Instruction::Instruction(int op) : opcode(op) {}
Instruction::~Instruction() {}
int Instruction::get_opcode() const { return opcode; }

Load::Load(int reg, int val_or_addr, bool immediate)
    : Instruction(immediate ? 2 : 1), reg_index(reg), memory_address_or_value(val_or_addr), is_immediate(immediate) {}

void Load::execute(CPU& cpu, Memory& memory) {
    if (is_immediate) {
        cpu.get_registers().set_register(reg_index, memory_address_or_value);
    } else {
        unsigned char value = memory.get_celladdress(memory_address_or_value);
        cpu.get_registers().set_register(reg_index, value);
    }
    cpu.set_pc(cpu.get_pc() + 2);
}

Store::Store(int reg, int addr) : Instruction(3), reg_index(reg), memory_address(addr) {}
void Store::execute(CPU& cpu, Memory& memory) {
    unsigned char value = cpu.get_registers().get_register(reg_index);
    memory.set_celladdress(memory_address, value);
    cpu.set_pc(cpu.get_pc() + 2);
}

Move::Move(int dest, int src) : Instruction(4), dest_reg(dest), src_reg(src) {}
void Move::execute(CPU& cpu, Memory& memory) {
    unsigned char value = cpu.get_registers().get_register(src_reg);
    cpu.get_registers().set_register(dest_reg, value);
    cpu.set_pc(cpu.get_pc() + 2);
}

Add::Add(int dest, int r1, int r2) : Instruction(5), dest_reg(dest), reg1(r1), reg2(r2) {}
void Add::execute(CPU& cpu, Memory& memory) {
    unsigned char val1 = cpu.get_registers().get_register(reg1);
    unsigned char val2 = cpu.get_registers().get_register(reg2);
    unsigned char result = cpu.get_alu().add_twos_complement(val1, val2);
    cpu.get_registers().set_register(dest_reg, result);
    cpu.set_pc(cpu.get_pc() + 2);
}

Or::Or(int dest, int r1, int r2) : Instruction(7), dest_reg(dest), reg1(r1), reg2(r2) {}
void Or::execute(CPU& cpu, Memory& memory) {
    unsigned char val1 = cpu.get_registers().get_register(reg1);
    unsigned char val2 = cpu.get_registers().get_register(reg2);
    unsigned char result = cpu.get_alu().bitwise_or(val1, val2);
    cpu.get_registers().set_register(dest_reg, result);
    cpu.set_pc(cpu.get_pc() + 2);
}

And::And(int dest, int r1, int r2) : Instruction(8), dest_reg(dest), reg1(r1), reg2(r2) {}
void And::execute(CPU& cpu, Memory& memory) {
    unsigned char val1 = cpu.get_registers().get_register(reg1);
    unsigned char val2 = cpu.get_registers().get_register(reg2);
    unsigned char result = cpu.get_alu().bitwise_and(val1, val2);
    cpu.get_registers().set_register(dest_reg, result);
    cpu.set_pc(cpu.get_pc() + 2);
}

Xor::Xor(int dest, int r1, int r2) : Instruction(9), dest_reg(dest), reg1(r1), reg2(r2) {}
void Xor::execute(CPU& cpu, Memory& memory) {
    unsigned char val1 = cpu.get_registers().get_register(reg1);
    unsigned char val2 = cpu.get_registers().get_register(reg2);
    unsigned char result = cpu.get_alu().bitwise_xor(val1, val2);
    cpu.get_registers().set_register(dest_reg, result);
    cpu.set_pc(cpu.get_pc() + 2);
}

Rotate::Rotate(int reg, int s) : Instruction(10), reg_index(reg), steps(s) {}
void Rotate::execute(CPU& cpu, Memory& memory) {
    unsigned char val = cpu.get_registers().get_register(reg_index);
    unsigned char result = cpu.get_alu().rotate_right(val, steps);
    cpu.get_registers().set_register(reg_index, result);
    cpu.set_pc(cpu.get_pc() + 2);
}

JumpEq::JumpEq(int reg, int addr) : Instruction(11), reg_index(reg), target_address(addr) {}
void JumpEq::execute(CPU& cpu, Memory& memory) {
    unsigned char val = cpu.get_registers().get_register(reg_index);
    unsigned char r0_val = cpu.get_registers().get_register(0);
    if (val == r0_val) {
        cpu.set_pc(target_address);
    } else {
        cpu.set_pc(cpu.get_pc() + 2);
    }
}

Halt::Halt() : Instruction(12) {}
void Halt::execute(CPU& cpu, Memory& memory) {
    cpu.set_halted(true);
}

AddFloat::AddFloat(int dest, int r1, int r2) : Instruction(6), dest_reg(dest), reg1(r1), reg2(r2) {}
void AddFloat::execute(CPU& cpu, Memory& memory) {
    unsigned char val1 = cpu.get_registers().get_register(reg1);
    unsigned char val2 = cpu.get_registers().get_register(reg2);
    unsigned char result = cpu.get_alu().add_float(val1, val2);
    cpu.get_registers().set_register(dest_reg, result);
    cpu.set_pc(cpu.get_pc() + 2);
}