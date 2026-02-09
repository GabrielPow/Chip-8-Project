#ifndef CPU_HPP
#define CPU_HPP

#include <cstdint>

const unsigned int VIDEO_HEIGHT = 32;
const unsigned int VIDEO_WIDTH = 64;

class chip8 {
    public:
    uint8_t registers[16]; // V0 to VF registers
    uint8_t memory[4096]; // 4KB memory
    uint16_t opcode; // Current opcode
    uint16_t pc; // Program counter
    uint16_t index; // Index register
    uint32_t graphics[64*32]; // Graphics (64x32 pixels)
    uint8_t delayTimer; // Delay Timer
    uint8_t soundTimer; // Sound Timer
    uint16_t stack[16]; // Stack
    uint8_t sp; // Stack Pointer 
    uint8_t keys[16]; // Keypad state
    
    bool drawFlag; // Indicates if the screen needs to be redrawn
    void initialize();
    void emulateCycle();
    void loadGame(const char* filename);
    void setKeys();

};

#endif // CPU_HPP