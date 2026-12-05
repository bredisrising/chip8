#include <iostream>
#include <cstdint>
#include <fstream>

#include <SDL3/SDL.h>

#include "instructions.hpp"

using namespace std;

constexpr int MEMORY_SIZE = 4096;

constexpr int DISPLAY_WIDTH = 64;
constexpr int DISPLAY_HEIGHT = 32;

constexpr int DISPLAY_MULTIPLIER = 10;

constexpr int REAL_DISPLAY_WIDTH = DISPLAY_WIDTH * DISPLAY_MULTIPLIER;
constexpr int REAL_DISPLAY_HEIGHT = DISPLAY_HEIGHT * DISPLAY_MULTIPLIER;
constexpr int NUM_PIXELS = REAL_DISPLAY_WIDTH * REAL_DISPLAY_HEIGHT;


uint8_t memory[4096]; 
uint8_t V[16];

uint16_t I;

uint16_t PC = 0;
uint8_t SP = 0;

uint16_t stack[16];

uint32_t display_pixels[DISPLAY_WIDTH * DISPLAY_HEIGHT];

void cycle(Uint32* pixels) { 
    uint16_t opcode = (memory[PC] << 8) | memory[PC + 1];

    switch(opcode) {
        case 0x00E0:
            clear_display(pixels, NUM_PIXELS);
            PC += 2;
            return;
        case 0x00EE:
            return_subroutine(stack, &SP, &PC);
            PC += 2;
            return;
                
    }
    
    
    // jump
    if ((opcode & 0xF000) == 0x1000) {
        jump(opcode & 0x0FFF, &PC);
        return;
    } else if ((opcode & 0xF000) == 0x2000) {
        call_subroutine(stack, &SP, &PC, opcode & 0x0FFF);
        return;
    } else if ((opcode & 0xF000) == 0x6000) {
        V[opcode & 0x0F00] = opcode & 0x00FF; 
        PC += 2;
        return;
    } else if ((opcode & 0xF000) == 0xA000) {
        I = opcode & 0x0FFF;
        PC += 2;
        return;
    } else if ((opcode & 0xF000) == 0xD015) {
        display_sprite(pixels, V[opcode & 0x0F00], V[opcode & 0x00F0], memory, opcode & 0x000F, I); 
        return;
    }

    
    cout << "Opcode not implemented: " << showbase << hex << opcode << endl;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "Improper number of arguments!" << endl; 
        return -1;
    }
   
    ifstream program(argv[1], std::ios::binary); 

    program.read(reinterpret_cast<char*>(memory), sizeof(memory));

    streamsize bytes_read = program.gcount();
    long long program_size = (long long) bytes_read; 
    cout << "Program Bytes: " << program_size << endl;
   
    
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Chip 8", REAL_DISPLAY_WIDTH, REAL_DISPLAY_HEIGHT, 0);

    SDL_Event event;

    bool update_display_flag = false;

    while (PC < program_size) {
        SDL_Surface* surface = SDL_GetWindowSurface(window);
        if (surface) {
            if (SDL_MUSTLOCK(surface)) {
                SDL_LockSurface(surface);
            }


            Uint32* pixels = (Uint32*)surface->pixels;
            cycle(display_pixels);
            
            //for (int i = 0; i < DISPLAY_WIDTH * DISPLAY_HEIGHT; i++) {
            //    for (int y = 0; y < DISPLAY_MULTIPLIER; y++) {
            //        for (int x = 0; x < DISPLAY_MULTIPLIER; x++) {
            //            pixels[i * DISPLAY_MULTIPLIER + y * REAL_DISPLAY_WIDTH + x] = display_pixels[i]; 
            //        }
            //    }
            //}


            if (SDL_MUSTLOCK(surface)) {
                SDL_UnlockSurface(surface);
            }
            
        
            SDL_UpdateWindowSurface(window);
        }
        
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                PC = program_size + 1; 
            }
        }
    }
    
    SDL_DestroyWindow(window);
    SDL_Quit();

    cout << "Program Ended" << endl;
}




