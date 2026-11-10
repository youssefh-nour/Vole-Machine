#include "ALU.h"

unsigned char ALU::bitwise_or(unsigned char a, unsigned char b) {
    return a | b;
}

unsigned char ALU::bitwise_and(unsigned char a, unsigned char b) {
    return a & b;
}

unsigned char ALU::bitwise_xor(unsigned char a, unsigned char b) {
    return a ^ b;
}

unsigned char ALU::add_twos_complement(unsigned char a, unsigned char b) {
    return a + b;
}

unsigned char ALU::add_float(unsigned char a, unsigned char b) {
    if (a == 0) return b;
    if (b == 0) return a;

    // 8-bit float: bit 7 = sign, bits 6-4 = exponent (excess-4), bits 3-0 = mantissa
    int signA = (a >> 7) & 1,  expA = ((a >> 4) & 0x07) - 4,  mantA = a & 0x0F;
    int signB = (b >> 7) & 1,  expB = ((b >> 4) & 0x07) - 4,  mantB = b & 0x0F;

    // Align exponents by shifting the mantissa of the smaller exponent to the right
    int valA = mantA, valB = mantB, commonExp;
    int expDiff = expA - expB;
    if (expDiff >= 0) {
        valB >>= expDiff;
        commonExp = expA;
    } else {
        valA >>= -expDiff;
        commonExp = expB;
    }

    // Apply signs and perform addition
    if (signA) valA = -valA;
    if (signB) valB = -valB;
    int sum = valA + valB;

    if (sum == 0) return 0;

    int resultSign = (sum < 0) ? 1 : 0;
    if (sum < 0) sum = -sum;

    // Normalize: mantissa should be in the range [8, 15] (binary 0.1xxx)
    while (sum < 8 && commonExp > -4) {
        sum <<= 1;
        commonExp--;
    }
    while (sum > 15) {
        sum >>= 1;
        commonExp++;
    }

    // Clamp exponent to valid storable range [-4, 3]
    if (commonExp < -4) return 0;
    if (commonExp > 3) commonExp = 3;

    int storedExp = commonExp + 4;
    return (unsigned char)((resultSign << 7) | (storedExp << 4) | (sum & 0x0F));
}

unsigned char ALU::rotate_right(unsigned char value, int steps) {
    steps = steps % 8;
    return (value >> steps) | (value << (8 - steps));
}