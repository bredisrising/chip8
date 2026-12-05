#include <cstdint>

void jump(uint16_t mem_address, uint16_t* PC);
void return_subroutine(uint16_t* stack, uint8_t* SP, uint16_t* PC);
void call_subroutine(uint16_t* stack, uint8_t* SP, uint16_t* PC, uint16_t location);
void clear_display(uint32_t* pixels, int n);
void display_sprite(uint32_t* pixels, int x, int y, uint8_t* memory, int n, uint16_t I);


