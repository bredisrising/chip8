#include "instructions.hpp"
#include <iostream>

using namespace std;

void jump(uint16_t mem_address, uint16_t* PC) {
    (*PC) = mem_address; 

    cout << "jump: " << showbase << hex << mem_address << endl;
}

void return_subroutine(uint16_t* stack, uint8_t* SP, uint16_t* PC) {
    (*PC) = stack[*SP]; 
    SP -= 1;
}

void call_subroutine(uint16_t* stack, uint8_t* SP, uint16_t* PC, uint16_t location) {
    SP += 1;
    stack[*SP] = *PC;
    (*PC) = location;

    cout << "call_subroutine: " << showbase << hex << location << endl;
}


void clear_display(uint32_t* pixels, int n) {
    for (int i = 0; i < n; i++) {
        pixels[i] = 0xFF000000;
    }

    cout << "clear_display" << endl;
}

void display_sprite(uint32_t* pixels, int x, int y, uint8_t* memory, int n, uint16_t I) {
    for (int i = 0; i < n; i++) {
        int index = (y + i) * 32 + x;
        pixels[index] = (memory[I + i] & 1) ^ pixels[index];
        pixels[index+1] = ((memory[I + i] >> 1) & 1) ^ pixels[index+1];
        pixels[index+2] = ((memory[I + i] >> 2) & 1) ^ pixels[index+2];
        pixels[index+3] = ((memory[I + i] >> 3) & 1) ^ pixels[index+3];
        pixels[index+4] = ((memory[I + i] >> 4) & 1) ^ pixels[index+4];
        pixels[index+5] = ((memory[I + i] >> 5) & 1) ^ pixels[index+5];
        pixels[index+6] = ((memory[I + i] >> 6) & 1) ^ pixels[index+6];
        pixels[index+7] = ((memory[I + i] >> 7) & 1) ^ pixels[index+7];
    }
}
