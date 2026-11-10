#ifndef ALU_H
#define ALU_H

class ALU {
public:
    unsigned char bitwise_or(unsigned char a, unsigned char b);
    unsigned char bitwise_and(unsigned char a, unsigned char b);
    unsigned char bitwise_xor(unsigned char a, unsigned char b);
    unsigned char add_twos_complement(unsigned char a, unsigned char b);
    unsigned char add_float(unsigned char a, unsigned char b);
    unsigned char rotate_right(unsigned char value, int steps);
};

#endif