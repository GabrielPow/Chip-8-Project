#include "opcodes.hpp"
#include <cstdint>
#include "cpu.hpp"
#include <bits/stdc++.h>

#define nnn(opcode) (opcode & 0x0FFFu)
#define n(opcode) (opcode & 0x000Fu)
#define Vx(opcode) ((opcode & 0x0F00u) >> 8u)
#define Vy(opcode) ((opcode & 0x00F0u) >> 4u)
#define kk(opcode) (opcode & 0x00FFu)

void SYSaddr(chip8& chip, uint16_t opcode) {
    // 0nnn
    // Ignore, used for older systems
    chip.pc += 2;
}

void CLS(chip8& chip, uint16_t opcode) {
    // 00E0
    // Clear the display
    memset(chip.graphics, 0, sizeof(chip.graphics));
    chip.drawFlag = true;
    chip.pc += 2;
}

void RET(chip8& chip, uint16_t opcode) {
    // 00EE
    // Return from a subroutine
    chip.sp--;
    chip.pc = chip.stack[chip.sp];
    chip.pc += 2;
}

void JPaddr(chip8& chip, uint16_t opcode) {
    // 1nnn
    // Jump to adress NNN
    chip.pc  = nnn(opcode);

}

void CALLaddr(chip8& chip, uint16_t opcode) {
    // 2nnn
    // Call subroutine at NNN
    chip.stack[chip.sp] = chip.pc;
    chip.sp++;
    chip.pc = nnn(opcode);
}

void SE_Vx_Byte(chip8 &chip, uint16_t opcode) {
    // 3xkk
    // Skip next Instruction if Vx == kk
    if (chip.registers[Vx(opcode)] == kk(opcode))
    {
        chip.pc += 4;
    } else {
        chip.pc += 2;
    }

    //uint8_t Vx = (opcode & 0x0F00u) >> 8u;
	//uint8_t byte = opcode & 0x00FFu;

	//if (chip.registers[Vx] == byte)
	//{
	//	chip.pc += 4;
	//} else {
    //    chip.pc += 2;
    //}
}

void SNE_Vx_Byte(chip8 &chip, uint16_t opcode) {
    // 4xkk
    // Skip next Instruction if Vx != kk
    if (chip.registers[Vx(opcode)] != kk(opcode))
    {
        chip.pc += 4;
    } else {
        chip.pc += 2;
    }
}

void SE_Vx_Vy(chip8 &chip, uint16_t opcode) {
    // 5xy0
    // Skip next Instruction if Vx == Vy
    if (chip.registers[Vy(opcode)] == chip.registers[Vx(opcode)])
    {
        chip.pc += 4;
    } else {
        chip.pc += 2;
    }
}

void LD_Vx_Byte(chip8 &chip, uint16_t opcode) {
    // 6xkk
    // Set Vx = kk
    chip.registers[Vx(opcode)] = kk(opcode);
    chip.pc += 2;
}

void ADD_Vx_Byte(chip8 &chip, uint16_t opcode) {
    // 7xkk
    // Set Vx = Vx + kk
    chip.registers[Vx(opcode)] += kk(opcode);
    chip.pc += 2;
}

void LD_Vx_Vy(chip8 &chip, uint16_t opcode) {
    // 8xy0
    // Set Vx = Vy
    chip.registers[Vx(opcode)] = chip.registers[Vy(opcode)];
    chip.pc += 2;
}

void OR_Vx_Vy(chip8 &chip, uint16_t opcode) {
    // 8xy1
    // Set Vx = Vx or Vy depending on bitwise op
    chip.registers[Vx(opcode)] = chip.registers[Vx(opcode)] |= chip.registers[Vy(opcode)];
    chip.pc += 2;
}

void AND_Vx_Vy(chip8 &chip, uint16_t opcode) {
    // 8xy2
    // Set Vx = Vx and Vy depending on bitwise op
    chip.registers[Vx(opcode)] = chip.registers[Vx(opcode)] &= chip.registers[Vy(opcode)];
    chip.pc += 2;
}

void XOR_Vx_Vy(chip8 &chip, uint16_t opcode) {
    // 8xy3
    // Set Vx = Vx xor Vy depending on bitwise op
    chip.registers[Vx(opcode)] = chip.registers[Vx(opcode)] ^= chip.registers[Vy(opcode)];
    chip.pc += 2;
}

void ADD_Vx_Vy(chip8 &chip, uint16_t opcode) {
    // 8xy4
    // Set Vx = Vx + Vy, set VF = 1 if Carry

    //uint16_t sum = chip.registers[Vx(opcode)] + chip.registers[Vy(opcode)];

    //if (sum > 255) {
    //    chip.registers[0xF] = 1;
    //} else {
    //    chip.registers[0xF] = 0;
    //}

    //chip.registers[Vx(opcode)] = sum & 0xFF;

    //chip.pc += 2;

    uint16_t sum = chip.registers[Vx(opcode)] + chip.registers[Vy(opcode)];

    if(chip.registers[Vy(opcode)] > (0xFF - sum))
        chip.registers[0xF] = 1; //carry
    else
        chip.registers[0xF] = 0;
    chip.pc += 2;
    
    
    if (Vx(opcode) != 0xF) {
        chip.registers[Vx(opcode)] = sum;
    } 
}

void SUB_Vx_Vy(chip8 &chip, uint16_t opcode) {
    // 8xy5
    // Set Vx = Vx - Vy, set VF = NOT burrow
    uint8_t y = chip.registers[Vy(opcode)];
    uint8_t x = chip.registers[Vx(opcode)];

    if (y > x ) {
        chip.registers[0xF] = 0;
    } else {
        chip.registers[0xF] = 1;
    }

    uint8_t sum = x - y;

    if (Vx(opcode) != 0xF) {
        chip.registers[Vx(opcode)] = sum;
    }

    chip.pc += 2;
}

void SHR_Vx(chip8 &chip, uint16_t opcode) {
    // 8xy6
    // Set Vx = Vx SHR 1

    uint8_t x = chip.registers[Vx(opcode)];
    uint8_t y = chip.registers[Vy(opcode)];

    chip.registers[Vx(opcode)] = y;
    
    chip.registers[0xF] = (y & 0x1);

    uint8_t result = y >> 1;

    if (Vx(opcode) != 0xF) {
        chip.registers[Vx(opcode)] = result;
    }

    chip.pc += 2;

}

void SUBN_Vx_Vy(chip8 &chip, uint16_t opcode) {
    // 8xy7
    // Set Vx = Vy - Vx, set VF = NOT borrow

    uint8_t x = chip.registers[Vx(opcode)];
    uint8_t y = chip.registers[Vy(opcode)];

    if (x > y) {
        chip.registers[0xF] = 0;
    } else {
        chip.registers[0xF] = 1;
    }

    uint8_t result = y - x; 

    if (Vx(opcode) != 0xF) {
        chip.registers[Vx(opcode)] = result;
    }

    chip.pc += 2;
}

void SHL_Vx(chip8 &chip, uint16_t opcode) {
    // 8xyE
    // Set Vx = Vx SHL 2

    uint8_t x = chip.registers[Vx(opcode)];
    uint8_t y = chip.registers[Vy(opcode)];

    chip.registers[Vx(opcode)] = y;

    chip.registers[0xF] = (y & 0x80) >> 7;

    uint8_t result = y << 1;

    if (Vx(opcode) != 0xF) {
        chip.registers[Vx(opcode)] = result;
    }

    chip.pc += 2;
}

void SNE_Vx_Vy(chip8 &chip, uint16_t opcode) {
    // 9xy0
    // Skip next instruction if Vx != Vy

    if (chip.registers[Vx(opcode)] != chip.registers[Vy(opcode)]) {
        chip.pc += 4;
    } else {
        chip.pc += 2;
    }
}

void LD_I_addr(chip8 &chip, uint16_t opcode) {
    // Annn
    // Set index = nnn

    chip.index = nnn(opcode);
    chip.pc += 2;

}

void JP_V0_addr(chip8 &chip, uint16_t opcode) {
    // Bnnn
    // Jump to location nnn + V0

    chip.pc = (nnn(opcode) + chip.registers[0x0]);

}

void RND_Vx_Byte(chip8 &chip, uint16_t opcode) {
    // Cxkk
    // Set Vx = random byte AND kk

    chip.registers[Vx(opcode)] = (kk(opcode) & (rand() % 256));
    chip.pc += 2;

}

void DRW_Vx_Vy_Nibble(chip8 &chip, uint16_t opcode) {
    // Dxyn
    // Display n-byte sprite starting at memory location I at (Vx, Vy), set VF = colission

    uint8_t xPos = chip.registers[Vx(opcode)]; //% VIDEO_WIDTH;
    uint8_t yPos = chip.registers[Vy(opcode)]; //% VIDEO_HEIGHT;
    uint8_t height = n(opcode);

    chip.registers[0xF] = 0;
    
    for (unsigned int row = 0; row < height; ++row) {
        uint8_t spriteByte = chip.memory[chip.index + row];
        
        for (unsigned int col = 0; col < 8; ++col) {
            uint8_t spritePixel = spriteByte & (0x80 >> col);
            uint32_t* screenPixel = &chip.graphics[(yPos + row) * VIDEO_WIDTH + (xPos + col)];
            
            if (spritePixel) {
                if (*screenPixel == 0xFFFFFFFF) {
                    chip.registers[0xF] = 1;
                }
                *screenPixel ^= 0xFFFFFFFF;
            }
        }
    }

    chip.drawFlag = true;
    chip.pc += 2;

}

void SKP_Vx(chip8 &chip, uint16_t opcode) {
    // Ex9E
    // Skip next Instruction if key with the value of Vx is pressed
    
    if (chip.keys[chip.registers[Vx(opcode)]]) {
        chip.pc += 4;
    } else {
        chip.pc += 2;
    }

}

void SKNP_Vx(chip8 &chip, uint16_t opcode) {
    // ExA1
    // Skip next instruction if key with value of Vx is not pressed

    if (!chip.keys[chip.registers[Vx(opcode)]]) {
        chip.pc += 4;
    } else {
        chip.pc += 2;
    }
}

void LD_Vx_DT(chip8 &chip, uint16_t opcode) {
    // Fx07
    // Set Vx = delay timer value

    chip.registers[Vx(opcode)] = chip.delayTimer;
    chip.pc += 2;

}

void LD_Vx_K(chip8 &chip, uint16_t opcode) {
    // Fx0A
    // Wait for a key press, store the value of key in Vx

    bool key_press = false;

    for (int i = 0; i < 16; i++) {
        if (chip.keys[i] != 0) {
            chip.registers[Vx(opcode)] = i;
            key_press = true;
        }
    }

    if(!key_press) {
        return;
    }

    chip.pc += 2;

}

void LD_DT_Vx(chip8 &chip, uint16_t opcode) {
    // Fx15
    // Set delay timer = Vx

    chip.delayTimer = chip.registers[Vx(opcode)];
    chip.pc += 2;

}

void LD_ST_Vx(chip8 &chip, uint16_t opcode) {
    // Fx18
    // Set Sound Timer = Vx

    chip.soundTimer = chip.registers[Vx(opcode)];
    chip.pc += 2;

}

void ADD_I_Vx(chip8 &chip, uint16_t opcode) {
    // Fx1E
    // Set I = I + Vx

    chip.index += chip.registers[Vx(opcode)];
    chip.pc += 2;

}

void LD_F_Vx(chip8 &chip, uint16_t opcode) {
    // Fx29
    // Set I = Location of sprite for digit Vx

    chip.index = (chip.registers[Vx(opcode)] * 0x5);
    chip.pc += 2;

}

void LD_B_Vx(chip8 &chip, uint16_t opcode) {
    // Fx33
    // Store BCD representation of Vx in memory locations I, I+1 and I+2

    uint8_t BCD_rep = chip.registers[Vx(opcode)];

    chip.memory[chip.index] = BCD_rep / 100;
    chip.memory[chip.index + 1] = (BCD_rep / 10) % 10;
    chip.memory[chip.index + 2] = (BCD_rep % 10);

    chip.pc += 2;

}

void LD_I_Vx(chip8 &chip, uint16_t opcode) {
    // Fx55
    // Store registers V0 through Vx in memory starting at location I

    for (int i = 0; i <= Vx(opcode) ; i++) {
        chip.memory[chip.index + i] = chip.registers[i];
    }

    chip.pc += 2;

}

void LD_Vx_I(chip8 &chip, uint16_t opcode) {
    // Fx65
    // Read registers V0 through Vx from memory starting at location I

    for (int i = 0; i <= Vx(opcode); i++) {
        chip.registers[i] = chip.memory[chip.index + i];
    }

    chip.pc += 2;

}

using OpcodeFunc = void (*)(chip8&, uint16_t);

OpcodeFunc table[0xF + 1];
OpcodeFunc table0[0xE + 1];
OpcodeFunc table8[0xE + 1];
OpcodeFunc tableE[0xE + 1];
OpcodeFunc tableF[0x100];

void Table0(chip8& chip, uint16_t opcode) {
    switch (opcode & 0x000Fu) {
        case 0x0: CLS(chip, opcode); break; //00E0
        case 0xE: RET(chip, opcode); break; // 00EE
        default: SYSaddr(chip, opcode); break; //0nnn
    }
}

void Table8(chip8& chip, uint16_t opcode) {
    switch (opcode & 0x000Fu) {
        case 0x0: LD_Vx_Vy(chip, opcode); break; // 8xy0
        case 0x1: OR_Vx_Vy(chip, opcode); break; // 8xy1
        case 0x2: AND_Vx_Vy(chip, opcode); break; // 8xy2
        case 0x3: XOR_Vx_Vy(chip, opcode); break; // 8xy3
        case 0x4: ADD_Vx_Vy(chip, opcode); break; // 8xy4
        case 0x5: SUB_Vx_Vy(chip, opcode); break; // 8xy5
        case 0x6: SHR_Vx(chip, opcode); break; // 8xy6
        case 0x7: SUBN_Vx_Vy(chip, opcode); break; // 8xy7
        case 0xE: SHL_Vx(chip, opcode); break; // 8xyE
        default: std::cerr << "Unknown opcode: " << std::hex << opcode << "\n"; break;
    }

}

void TableE(chip8& chip, uint16_t opcode) {
    switch (opcode & 0x00FFu) {
        case 0x9E: SKP_Vx(chip, opcode); break; // Ex9E
        case 0xA1: SKNP_Vx(chip, opcode); break; // ExA1
        default: std::cerr << "Unknown opcode: " << std::hex << opcode << "\n"; break;
    }

}

void TableF(chip8& chip, uint16_t opcode) {
    switch (opcode & 0x00FFu) {
        case 0x07: LD_Vx_DT(chip, opcode); break; // Fx07
        case 0x0A: LD_Vx_K(chip, opcode); break; // Fx0A
        case 0x15: LD_DT_Vx(chip, opcode); break; // Fx15
        case 0x18: LD_ST_Vx(chip, opcode); break; // Fx18
        case 0x1E: ADD_I_Vx(chip, opcode); break; // Fx1E
        case 0x29: LD_F_Vx(chip, opcode); break; // Fx29
        case 0x33: LD_B_Vx(chip, opcode); break; // Fx33
        case 0x55: LD_I_Vx(chip, opcode); break; // Fx55
        case 0x65: LD_Vx_I(chip, opcode); break; // Fx65
        default: std::cerr << "Unknown opcode: " << std::hex << opcode << "\n"; break;
    }
}

void OP_NULL() {}

void init_tables() {
    // Initialize Tables
    table[0x0] = Table0;
    table[0x1] = JPaddr;
    table[0x2] = CALLaddr;
    table[0x3] = SE_Vx_Byte;
    table[0x4] = SNE_Vx_Byte;
    table[0x5] = SE_Vx_Vy;
    table[0x6] = LD_Vx_Byte;
    table[0x7] = ADD_Vx_Byte;
    table[0x8] = Table8;
    table[0x9] = SNE_Vx_Vy;
    table[0xA] = LD_I_addr;
    table[0xB] = JP_V0_addr;
    table[0xC] = RND_Vx_Byte;
    table[0xD] = DRW_Vx_Vy_Nibble;
    table[0xE] = TableE;
    table[0xF] = TableF;


}

void decode_opcode(chip8& chip, uint16_t opcode) {

    table[(opcode & 0xF000u) >> 12](chip, opcode);

}
