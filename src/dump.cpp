#include <iostream>
#include <cstdint>
#include <fstream>


int main() {
    uint8_t mem[4096];
    ifstream program(argv[1], std::ios::binary);

    program.read(reinterpret_cast<char*>(mem), 4096);
    
    streamsize bytes_read = program.gcount();
    long long program_size = (long long) bytes_read;
    cout << "Program Bytes: " << program_size << endl;


    for (int i = 0; i < program_size; i+=2) {
        uint8_t opcode = (mem[i] << 8) | mem[PC + 1];

        switch
    }

}
