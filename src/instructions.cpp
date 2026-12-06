#include "config.hpp"
#include "instructions.hpp"
#include <iostream>

using namespace std;

void jump(uint16_t mem_address, uint16_t* PC) {
    cout << "jump: " << showbase << hex << mem_address << endl;
    (*PC) = mem_address; 

}

void return_subroutine(uint16_t* stack, uint8_t* SP, uint16_t* PC) {
    cout << "return_subroutine: " << endl;
    (*PC) = stack[*SP]; 
    SP -= 1;
}

void call_subroutine(uint16_t* stack, uint8_t* SP, uint16_t* PC, uint16_t location) {
    cout << "call_subroutine: " << showbase << hex << location << endl;
    SP += 1;
    stack[*SP] = *PC;
    (*PC) = location;

}


void clear_display(uint32_t* pixels, int n) {
    cout << "clear_display" << endl;
    for (int i = 0; i < n; i++) {
        pixels[i] = 0xFF000000;
    }

}

void display_sprite(uint32_t* pixels, int x, int y, uint8_t* memory, int n, uint16_t I) {
    cout << "display_sprite" << endl;
    for (int i = 0; i < n; i++) {
        int index = (y + i) * DISPLAY_WIDTH + x;

        for (int j = 0; j < 8; j++) {
            pixels[index + j] = ((memory[I + i] >> j) & 1) ^ pixels[index + j];
        }
    }
}
