#include <iostream>
#include <cstdint>
#include <fstream>
#include <chrono>

#include <SDL3/SDL.h>

#include "config.hpp"
#include "instructions.hpp"

#include "memory.hpp"

using namespace std;
using Clock = chrono::steady_clock;

// uint8_t memory[MEMORY_SIZE]; 


uint8_t V[16];

uint16_t I;
uint16_t PC = PROGRAM_START;
uint16_t last_PC = 0;
uint8_t SP = 0;

uint16_t stack[16];

Clock::time_point DT_last = Clock::now();
uint8_t DT;

Clock::time_point ST_last = Clock::now();
uint8_t ST;


uint32_t display_pixels[DISPLAY_WIDTH * DISPLAY_HEIGHT];



// TODO
// cout every instruction will obviously slow things down
// we should have a DEBUG way maybe a #define? 
// no - it is ideally a launch flag

instruction_args is_args = {
    0, 
    PC, 
    SP,
    V,
    I,
    stack,
    memory,
    DT,
    ST,
    display_pixels 
};

void print_display() {
    for (int i = 0; i < DISPLAY_HEIGHT; i++) {
        for (int j = 0; j < DISPLAY_WIDTH; j++) {
            cout << display_pixels[i * DISPLAY_WIDTH + j] << " ";
        }
        cout << endl;
    }
}


void run_instruction() { 
    uint16_t opcode = (memory[PC] << 8) | memory[PC + 1];
    cout << "Attempting execute opcode: " << showbase << hex << opcode << endl;

    is_args.opcode = opcode;

    switch(opcode & 0xF000) {
        case 0x0000:
            if (opcode == 0x00E0) {
                clear_display(is_args);
            } else if (opcode == 0x00EE) {
                return_subroutine(is_args);
            }
            return;
        case 0x1000:
            jump(is_args); return;
        case 0x2000:
            call_subroutine(is_args); return; 
        case 0x3000:
            skip_next(is_args); return;
        case 0x4000:
            not_skip_next(is_args); return; 
        case 0x5000:
            skip_if_cmp_v(is_args); return; 
        case 0x6000:
            set_vx(is_args); return;
        case 0x7000:
            add_to_vx(is_args); return; 
        case 0x8000:
            switch(opcode & 0x000F) {
                case 0:
                    copy_vy_to_vx(is_args); return;
                case 1:
                    or_v(is_args); return;           
                case 2:
                    and_v(is_args); return;
                case 3: 
                    xor_v(is_args); return;
                case 4:
                    add_v(is_args); return;
                case 5:
                    sub_v(is_args); return;
                case 6:
                    shift_right_vx(is_args); return;
                case 7:
                    reverse_sub_v(is_args); return;
                case 0xE:
                    shift_left_vx(is_args); return;
                default:
                    cout << "Opcode not implemented: " << showbase << hex << opcode << endl;
                    return;
            }
        case 0x9000:
            skip_next_if_not_vx_vy(is_args); return;
        case 0xA000:
            set_i(is_args); return; 
        case 0xD000:
            display_sprite(is_args); return;
        case 0xF000:
            switch(opcode & 0x00FF) {
                case 0x1E:
                    add_i_vx(is_args); return;
                case 0x29:
                    set_i_sprite_loc(is_args); return;
                default:
                    cout << "Opcode not implemented: " << showbase << hex << opcode << endl;
                    return;
            }
        default:
            cout << "Opcode not implemented: " << showbase << hex << opcode << endl;
            return;
            
    }
   
}

void run() {
    run_instruction();

    // auto now = Clock::now();
    // if (now - DT_last >= chrono::duration<double>(1.0 / 5.0)) {
    //     run_instruction();
    //     DT_last = Clock::now();
    // }

    auto now = Clock::now();
    if (DT > 0 && now - DT_last >= chrono::duration<double>(1.0 / 60.0)) {
        DT_last = Clock::now();
        DT -= 1;
    }

    PC += 2;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "Improper number of arguments!" << endl; 
        return -1;
    }
   
    ifstream program(argv[1], std::ios::binary); 

    // doing something bad here probably
    program.read(reinterpret_cast<char*>(memory) + PROGRAM_START, MEMORY_SIZE - PROGRAM_START);

    streamsize bytes_read = program.gcount();
    long long program_size = (long long) bytes_read; 
    cout << "Program Bytes: " << program_size << endl;
    
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Chip 8", REAL_DISPLAY_WIDTH, REAL_DISPLAY_HEIGHT, 0);

    SDL_Event event;


    // use this later to  reduce the number of display updates
    bool update_display_flag = false;

    bool run_next = false;

    while (PC < program_size + PROGRAM_START) {
        SDL_Surface* surface = SDL_GetWindowSurface(window);
        if (surface) {
            if (SDL_MUSTLOCK(surface)) {
                SDL_LockSurface(surface);
            }


            Uint32* pixels = (Uint32*)surface->pixels;

            if (run_next) {
                run();
                run_next=false;
            }


            // Scale the 64x32 CHIP-8 display up to the window surface: each
            // CHIP-8 pixel becomes a DISPLAY_MULTIPLIER x DISPLAY_MULTIPLIER block.
            //
            // A surface row is surface->pitch BYTES long, which can be more than
            // width * 4 (padding), so each row is located with pitch, not width.
            // SDL_MapSurfaceRGB gives the right bit pattern for the surface's format.
            const Uint32 on_color = SDL_MapSurfaceRGB(surface, 255, 255, 255);
            const Uint32 off_color = SDL_MapSurfaceRGB(surface, 0, 0, 0);

            for (int cy = 0; cy < DISPLAY_HEIGHT; cy++) {          // CHIP-8 row
                for (int cx = 0; cx < DISPLAY_WIDTH; cx++) {       // CHIP-8 column
                    // lowest bit of the display buffer entry = pixel on/off
                    bool on = display_pixels[cy * DISPLAY_WIDTH + cx] & 1;
                    Uint32 color = on ? on_color : off_color;

                    for (int dy = 0; dy < DISPLAY_MULTIPLIER; dy++) {
                        int real_y = cy * DISPLAY_MULTIPLIER + dy;
                        Uint32* row = (Uint32*)((Uint8*)pixels + real_y * surface->pitch);

                        for (int dx = 0; dx < DISPLAY_MULTIPLIER; dx++) {
                            row[cx * DISPLAY_MULTIPLIER + dx] = color;
                        }
                    }
                }
            }


            if (SDL_MUSTLOCK(surface)) {
                SDL_UnlockSurface(surface);
            }
            
        
            SDL_UpdateWindowSurface(window);
        }
        
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                PC = program_size +PROGRAM_START + 1; 
            } else if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.key == SDLK_RETURN) {
                    run_next = true;
                }
            }
        }
    }
    
    SDL_DestroyWindow(window);
    SDL_Quit();

    cout << "Program Ended" << endl;
}




