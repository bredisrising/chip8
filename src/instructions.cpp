#include "instructions.hpp"

void jump(uint8_t mem_address, uint16_t* PC) {
    (*PC) = mem_address; 
}
