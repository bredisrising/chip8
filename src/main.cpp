#include <iostream>
#include <cstdint>
#include <fstream>

#include <SDL3/SDL.h>

#include "instructions.hpp"

using namespace std;

#define MEMORY_SIZE 4096

uint8_t memory[4096]; 
uint8_t Vx[16];

uint8_t I;

uint16_t PC = 0;
uint8_t SP = 0;

uint16_t stack[16];


void cycle() { 

    /*
    switch(memory[PC]) {
        case 0x00E0:
            clear_display();
            return;
        case 0x00EE:
            return_subroutine();
            return;
                
    }
    */
    
    // jump
    if ((memory[PC] & 0x100) == 0x100) {
        jump(memory[PC] & 0xFF, &PC);
        return;
    }


    PC += 1;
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
    SDL_Window* window = SDL_CreateWindow("Chip 8", 64, 32, 0);
    SDL_Surface* surface = SDL_GetWindowSurface(window);

    SDL_Event event;

    while (PC < program_size) {
        Uint32* pixels = (Uint32*)surface->pixels;
        // cycle();
        
    
        SDL_UpdateWindowSurface(window);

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




