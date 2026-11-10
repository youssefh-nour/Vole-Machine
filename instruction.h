#ifndef INSTRUCTION_H
#define INSTRUCTION_H

class CPU;
class Memory;

class Instruction {
protected:
    int opcode;
public:
    Instruction(int op);
    virtual ~Instruction();
    virtual void execute(CPU& cpu, Memory& memory) = 0; // تصحيح الـ memory% إلى Memory&
    int get_opcode() const;
};

class Load : public Instruction {
    int reg_index;
    int memory_address_or_value;
    bool is_immediate;
public:
    Load(int reg, int val_or_addr, bool immediate = false);
    void execute(CPU& cpu, Memory& memory) override;
};

class Store : public Instruction {
private:
    int reg_index;
    int memory_address;
public:
    Store(int reg, int addr);
    void execute(CPU& cpu, Memory& memory) override;
};

class Move : public Instruction {
private:
    int dest_reg;
    int src_reg;
public:
    Move(int dest, int src);
    void execute(CPU& cpu, Memory& memory) override;
};

class Add : public Instruction {
private:
    int dest_reg, reg1, reg2;
public:
    Add(int dest, int r1, int r2);
    void execute(CPU& cpu, Memory& memory) override;
};

class Or : public Instruction {
private:
    int dest_reg, reg1, reg2;
public:
    Or(int dest, int r1, int r2);
    void execute(CPU& cpu, Memory& memory) override;
};

class And : public Instruction {
private:
    int dest_reg, reg1, reg2;
public:
    And(int dest, int r1, int r2);
    void execute(CPU& cpu, Memory& memory) override;
};

class Xor : public Instruction {
private:
    int dest_reg, reg1, reg2;
public:
    Xor(int dest, int r1, int r2);
    void execute(CPU& cpu, Memory& memory) override;
};

class Rotate : public Instruction {
private:
    int reg_index;
    int steps;
public:
    Rotate(int reg, int s);
    void execute(CPU& cpu, Memory& memory) override;
};

class JumpEq : public Instruction {
private:
    int reg_index;
    int target_address;
public:
    JumpEq(int reg, int addr);
    void execute(CPU& cpu, Memory& memory) override;
};

class Halt : public Instruction {
public:
    Halt();
    void execute(CPU& cpu, Memory& memory) override;
};

class AddFloat : public Instruction {
private:
    int dest_reg, reg1, reg2;
public:
    AddFloat(int dest, int r1, int r2);
    void execute(CPU& cpu, Memory& memory) override;
};
#endif