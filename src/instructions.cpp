#include "config.hpp"
#include "instructions.hpp"
#include <iostream>

using namespace std;

// IMPLEMENTED



// 00E0 - CLS
void clear_display(instruction_args &args) {
    for (int i = 0; i < NUM_PIXELS; i++) {
        args.pixels[i] = 0xFF000000;
    }
    args.PC += 2;
}

// 00EE - RET
void return_subroutine(instruction_args &args) {
    args.SP -= 1;
    args.PC = args.stack[args.SP]; 
}

// 1nnn - JP addr
void jump(instruction_args &args) {
    uint16_t mem_addr = args.opcode & 0xFFF;
    args.PC = mem_addr;
}

// 2nnn - CALL addr
void call_subroutine(instruction_args &args) {
    uint16_t location = args.opcode & 0x0FFF;
    args.stack[args.SP] = args.PC;
    args.SP += 1;
    args.PC = location;
}

// 3xkk - SE Vx, byte
void skip_next(instruction_args &args) {
    uint8_t kk = args.opcode & 0x00FF;

    if (kk == args.V[(args.opcode & 0x0F00) >> 8]) {
        args.PC += 2;
    }

    args.PC += 2;
}

// 4xkk - SE Vx, byte
void not_skip_next(instruction_args &args) {
    uint8_t kk = args.opcode & 0x00FF;

    if (kk != args.V[(args.opcode & 0x0F00) >> 8]) {
        args.PC += 2;
    }

    args.PC += 2;
}

// 5xy0 - SE Vx, Vy 
void skip_if_cmp_v(instruction_args &args) {
    uint8_t x = (args.opcode & 0x0F00) >> 8;
    uint8_t y = (args.opcode & 0x00F0) >> 4;

    if (args.V[x] == args.V[y]) {
        args.PC += 2;
    }

    args.PC += 2;
}


// 6xkk - LD Vx, byte
void set_vx(instruction_args &args) {
    uint8_t x = (args.opcode >> 8) & 0xF;
    args.V[x] = args.opcode & 0x00FF;
    args.PC += 2;
}

// 7xkk - ADD Vx, byte
void add_to_vx(instruction_args &args) {
    uint8_t x = (args.opcode & 0x0F00) >> 8;
    args.V[x] = args.V[x] + (args.opcode & 0xFF);

    args.PC += 2;
}

// 8xy0 - LD Vx, Vy
void copy_vy_to_vx(instruction_args &args) {
    uint8_t x = (args.opcode >> 8) & 0xF;
    uint8_t y = (args.opcode >> 4) & 0xF;

    args.V[x] = args.V[y];

    args.PC += 2;
}

// 8xy1 - OR
void or_v(instruction_args &args) {
    uint8_t x = (args.opcode & 0x0F00) >> 8;
    uint8_t y = (args.opcode & 0x00F0) >> 4;

    args.V[x] = args.V[x] | args.V[y];

    args.PC += 2;
}

// 8xy2 - AND
void and_v(instruction_args &args) {
    uint8_t x = (args.opcode & 0x0F00) >> 8;
    uint8_t y = (args.opcode & 0x00F0) >> 4;

    args.V[x] = args.V[x] & args.V[y];

    args.PC += 2;
}

// 8xy3 XOR Vx, Vy
void xor_v(instruction_args &args) {
    uint8_t x = (args.opcode & 0x0F00) >> 8;
    uint8_t y = (args.opcode & 0x00F0) >> 4;

    args.V[x] = args.V[x] ^ args.V[y];

    args.PC += 2;
}

// 8xy4 - ADD Vx, Vy
void add_v(instruction_args &args) {
    uint8_t x = (args.opcode & 0x0F00) >> 8;
    uint8_t y = (args.opcode & 0x00F0) >> 4;

    uint16_t sum = args.V[x] + args.V[y];
    
    args.V[x] = sum & 0xFF;
    args.V[15] = (sum > 0xFF) ? 1 : 0;

    args.PC += 2;
}

// 8xy5 - SUB Vx, Vy
void sub_v(instruction_args &args) {
    uint8_t x = (args.opcode & 0x0F00) >> 8;
    uint8_t y = (args.opcode & 0x00F0) >> 4;

    uint8_t Vx = args.V[x];
    uint8_t Vy = args.V[y];

    if (Vx > Vy) {
        args.V[15] = 1;
    } else {
        args.V[15] = 0;
    }

    args.V[x] = (Vx - Vy) & 0xFF;

    args.PC += 2;
}

// 8xy6 - SHR Vx {, Vy}
void shift_right_vx(instruction_args &args) {
    uint8_t x = (args.opcode & 0xF00) >> 8;  
    args.V[15] = args.V[x] & 0xF;
    args.V[x] = args.V[x] >> 1;
    args.PC += 2;
}

// 8xy7 - SUBN Vx, Vy
void reverse_sub_v(instruction_args &args) {
    uint8_t x = (args.opcode & 0x0F00) >> 8;
    uint8_t y = (args.opcode & 0x00F0) >> 4;

    uint8_t Vx = args.V[x];
    uint8_t Vy = args.V[y];

    if (Vy > Vx) {
        args.V[15] = 1;
    } else {
        args.V[15] = 0;
    }

    args.V[x] = (Vy - Vx) & 0xFF;

    args.PC += 2;
}

// 8xyE - SHL Vx {, Vy}
void shift_left_vx(instruction_args &args) {
    uint8_t x = (args.opcode >> 0x0F00) >> 8;
    args.V[15] =  args.V[x] & (0xF << 7);
    args.V[x] = args.V[x] << 1;
    args.PC += 2;
}

// 9xy0 - SNE Vx, Vy
void skip_next_if_not_vx_vy(instruction_args &args) {
    uint8_t vx = args.V[(args.opcode >> 8) & 0xF];
    uint8_t vy = args.V[(args.opcode >> 4) & 0xF];

    if (vx != vy) {
        args.PC += 2;
    }

    args.PC += 2;
}



// Annn - LD I, addr
void set_i(instruction_args &args) {
    args.I = args.opcode & 0x0FFF;
    args.PC += 2;
}

// Bnnn - JP V0, addr
void jump_to_location_plus(instruction_args &args) {
    uint16_t location = args.opcode & 0xFFF;
    location = location + args.V[0];

    args.PC = location;
}

// Cxkk - RND Vx, byte


// Dxyn - DRW, Vx, Vy, nibble
// TODO:
// wrapping and clipping 
void display_sprite(instruction_args &args) {
    int x = args.V[(args.opcode >> 8) & 0xF];
    int y = args.V[(args.opcode >> 4) & 0xF];
    int n = args.opcode & 0x000F;    

    for (int i = 0; i < n; i++) {
        int index = (y + i) * DISPLAY_WIDTH + x;

        for (int j = 0; j < 8; j++) {

            if ((((args.memory[args.I + i] >> (7 - j)) & 1) & args.pixels[index + j]) == 0x1) {
                args.V[15] = 1;
            }

            args.pixels[index + j] = ((args.memory[args.I + i] >> (7 - j)) & 1) ^ args.pixels[index + j];
        }
    }

    args.PC += 2;
}

// Fx07- LD Vx, DT
void set_vx_to_dt(instruction_args &args) {
    uint8_t x = (args.opcode >> 8) & 0xF;
    args.V[x] = args.DT; 

    args.PC += 2;
}

// Fx0A - LD Vx, K
void store_key_in_vx(instruction_args &args) {

}

// Fx1E - ADD I, Vx
void add_i_vx(instruction_args &args) {
    uint8_t x = (args.opcode >> 8) & 0xF;
    args.I = args.I + args.V[x];

    args.PC += 2;
}

// Fx29 - LD F, Vx
void set_i_sprite_loc(instruction_args &args) {
    uint8_t x = (args.opcode >> 8) & 0xF;
    uint16_t digit = args.V[x];
    args.I = digit * 5;

    args.PC += 2;
}

