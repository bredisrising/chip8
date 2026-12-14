#include <cstdint>

// args:
// opcode
// PC
// SP
// stack
// memory
// pixels

struct instruction_args
{
    uint16_t opcode;
    uint16_t &PC;
    uint8_t &SP;
    uint8_t *V;
    uint16_t &I;
    uint16_t *stack;
    uint8_t *memory;
    uint8_t &DT;
    uint8_t &ST;
    uint32_t *pixels;
};

void clear_display(instruction_args &args);
void return_subroutine(instruction_args &args);
void jump(instruction_args &args);
void call_subroutine(instruction_args &args);
void skip_next(instruction_args &args);
void not_skip_next(instruction_args &args);
void skip_if_cmp_v(instruction_args &args);
void set_vx(instruction_args &args);
void add_to_vx(instruction_args &args);
void copy_vy_to_vx(instruction_args &args);
void or_v(instruction_args &args);
void and_v(instruction_args &args);
void xor_v(instruction_args &args);
void add_v(instruction_args &args);
void sub_v(instruction_args &args);
void shift_right_vx(instruction_args &args);
void reverse_sub_v(instruction_args &args);
void shift_left_vx(instruction_args &args);
void skip_next_if_not_vx_vy(instruction_args &args);
void set_i(instruction_args &args);
void display_sprite(instruction_args &args);
void set_vx_to_dt(instruction_args &args);
void add_i_vx(instruction_args &args);
void set_i_sprite_loc(instruction_args &args);

// void return_subroutine(uint16_t* stack, uint8_t* SP, uint16_t* PC);
// void call_subroutine(uint16_t* stack, uint8_t* SP, uint16_t* PC, uint16_t location);
// void clear_display(uint32_t* pixels, int n);
// void display_sprite(uint32_t* pixels, int x, int y, uint8_t* memory, int n, uint16_t I);
