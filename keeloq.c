#include "keeloq.h"

#define KEELOQ_NLF 0x3A5C742E

uint32_t keeloq_encrypt(uint32_t data, uint64_t key) {
    uint32_t x = data;
    for (uint16_t i = 0; i < 528; i++) {
        uint8_t bit_index = ((x >> 31) & 1) << 4 |
                            ((x >> 26) & 1) << 3 |
                            ((x >> 20) & 1) << 2 |
                            ((x >> 9)  & 1) << 1 |
                            ((x >> 1)  & 1);
        
        uint8_t nlf_bit = (KEELOQ_NLF >> bit_index) & 1;
        uint8_t key_bit = (key >> (i % 64)) & 1;
        
        uint8_t new_bit = nlf_bit ^ key_bit ^ (x & 1) ^ ((x >> 16) & 1);
        x = (x >> 1) | ((uint32_t)new_bit << 31);
    }
    return x;
}

