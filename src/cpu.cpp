#ifndef CPU_CPP
#define CPU_CPP

#include "cpu.hpp"
#include "opcodes.hpp"
#include <iostream>
#include <vector>
#include <bits/stdc++.h>

const unsigned int FONTSET_SIZE = 80;

const unsigned int ROM_START_ADDRESS = 0x200;

uint8_t fontset[FONTSET_SIZE] =
{
	0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
	0x20, 0x60, 0x20, 0x20, 0x70, // 1
	0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
	0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
	0x90, 0x90, 0xF0, 0x10, 0x10, // 4
	0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
	0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
	0xF0, 0x10, 0x20, 0x40, 0x40, // 7
	0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
	0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
	0xF0, 0x90, 0xF0, 0x90, 0x90, // A
	0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
	0xF0, 0x80, 0x80, 0x80, 0xF0, // C
	0xE0, 0x90, 0x90, 0x90, 0xE0, // D
	0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
	0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

void chip8::initialize() {
    // Initialize registers and memory once
    pc = ROM_START_ADDRESS; // Program counter starts at 0x200, the start of most CHIP-8 programs
    opcode = 0; // Reset current opcode
    index = 0; // Reset index register
    sp = 0; // Reset stack pointer

    memset(graphics, 0, sizeof(graphics)); // Clear display
    memset(stack, 0, sizeof(stack)); // Clear stack
    memset(registers, 0, sizeof(registers)); // Clear registers V0-VF
    memset(memory, 0, sizeof(memory)); // Clear memory

    // Load Fontset into memory from 0 to 80
    for (int i = 0; i < 80; ++i)
        memory[i] = fontset[i];
    
    init_tables();
}

void chip8::emulateCycle() {
    // Fetch, decode, and execute opcode
    // Update timers
    
    // Fetch Opcode,
    // Works by shifting the first byte 8 bits to the left, leaving it at 16 bits
    // and ORing it with the second byte to merge them together
    opcode = memory[pc] << 8 | memory[pc+1];

    // Decode and Execute Opcode
    decode_opcode(*this,opcode);

    // Timers
    if (delayTimer > 0) --delayTimer;
    if (soundTimer > 0) --soundTimer;
}

void chip8::loadGame(const char* filename) {

    // Load game into memory, 
    // std::ios::binary tells it to read only as binary, 
    // std::ios::ate tells it to start at the end of the file

    std::ifstream file(filename, std::ios::binary | std::ios::ate);

    // Check if file opened successfully
    if (!file.is_open()) {
        std::cerr << "ERROR! - Failed to open ROM: " << filename << std::endl;
        return;
    }

    // Get size of file, starting at the end lets us get the whole size of the file in bytes.
    std::streamsize size = file.tellg();

    // Check if the file size exceeds available memory
    if (size > (4096 - ROM_START_ADDRESS)) {
        std::cerr << "Error: ROM size exceeds available memory." << std::endl;
        return;
    }

    // Allocate buffer to hold file data, vector is dynamic and will clean up after itself
    std::vector<char> buffer(size);

    // Return to Beginning of file
    file.seekg(0, std::ios::beg);
    // Read file data into buffer
    file.read(buffer.data(), size);
    // Close the file
    file.close();
        
    // Copy buffer into Chip8 memory starting at 0x200e, sinxe 0x000 to 0x1FF is reserved for the interpreter
    for (long i = 0; i < size; i++) {
        memory[ROM_START_ADDRESS + i] = static_cast<unsigned char>(buffer[i]);
    }

}

void chip8::setKeys() {
    // Update keypad state
}

#endif // CPU_CPP