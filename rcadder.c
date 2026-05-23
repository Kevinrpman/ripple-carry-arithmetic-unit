#include "rcadder.h"

void bitAdd(BitResult* result, unsigned int bit_a, unsigned int bit_b, unsigned int carry_in) {
    bool a_bit = bit_a != 0;
    bool b_bit = bit_b != 0;
    bool in_bit = carry_in != 0;
    result->sum = a_bit ^ b_bit ^ in_bit;
    result->carry = (a_bit & b_bit) | (in_bit & (a_bit ^ b_bit));
}

void bitSub(BitResult* result, unsigned int bit_a, unsigned int bit_b, unsigned int borrow_in) {
    bool a_bit = bit_a != 0;
    bool b_bit = bit_b != 0;
    bool in_bit = borrow_in != 0;
    result->sum = a_bit ^ b_bit ^ in_bit;
    result->carry = ((!a_bit) & (b_bit | in_bit)) | (b_bit & in_bit);
}

void rippleCarryAdd(BitResult* results, unsigned int width, unsigned int a, unsigned int b) {
    unsigned int index = width;
    unsigned int mask = 1u;
    bool carry = false;
    while (index > 0) {
        --index;
        bitAdd(&results[index], a & mask, b & mask, carry);
        carry = results[index].carry;
        mask <<= 1;
    }
}

void rippleCarrySubtract(BitResult* results, unsigned int width, unsigned int a, unsigned int b) {
    unsigned int index = width;
    unsigned int mask = 1u;
    bool borrow = false;
    while (index > 0) {
        --index;
        bitSub(&results[index], a & mask, b & mask, borrow);
        borrow = results[index].carry;
        mask <<= 1;
    }
}

void addIntoResult(BitResult* results, unsigned int width, unsigned int value) {
    unsigned int index = width;
    unsigned int mask = 1u;
    bool carry = false;
    while (index > 0) {
        --index;
        bitAdd(&results[index], results[index].sum, value & mask, carry);
        carry = results[index].carry;
        mask <<= 1;
    }
}

void rippleMultiply(BitResult* results, unsigned int width, unsigned int a, unsigned int b) {
    unsigned int clear_index = width;
    while (clear_index > 0) {
        --clear_index;
        results[clear_index].sum = false;
        results[clear_index].carry = false;
    }

    unsigned int index = width;
    unsigned int value = a;
    unsigned int multiplier = b;
    while (index > 0) {
        --index;
        if ((multiplier & 1u) != 0) {
            addIntoResult(results, width, value);
        }
        value <<= 1;
        multiplier >>= 1;
    }
}
