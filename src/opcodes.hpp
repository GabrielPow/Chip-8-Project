#ifndef OPCODES_HPP
#define OPCODES_HPP

#include "cpu.hpp"
#include <cstdint>

using OpcodeFunc = void (*)(chip8&, uint16_t);

extern OpcodeFunc table[0xF + 1];
extern OpcodeFunc table0[0xE + 1];
extern OpcodeFunc table8[0xE + 1];
extern OpcodeFunc tableE[0xE + 1];
extern OpcodeFunc tableF[0x100];

void SYSaddr(chip8 &chip, uint16_t opcode);
// 0nnn

void CLS(chip8 &chip, uint16_t opcode);
// 00E0

void RET(chip8 &chip, uint16_t opcode);
// 00EE

void JPaddr(chip8 &chip, uint16_t opcode);
// 1nnn

void CALLaddr(chip8 &chip, uint16_t opcode);
// 2nnn

void SE_Vx_Byte(chip8 &chip, uint16_t opcode);
// 3xkk

void SNE_Vx_Byte(chip8 &chip, uint16_t opcode);
// 4xkk

void SE_Vx_Vy(chip8 &chip, uint16_t opcode);
// 5xy0

void LD_Vx_Byte(chip8 &chip, uint16_t opcode);
// 6xkk

void ADD_Vx_Byte(chip8 &chip, uint16_t opcode);
// 7xkk

void LD_Vx_Vy(chip8 &chip, uint16_t opcode);
// 8xy0

void OR_Vx_Vy(chip8 &chip, uint16_t opcode);
// 8xy1

void AND_Vx_Vy(chip8 &chip, uint16_t opcode);
// 8xy2

void XOR_Vx_Vy(chip8 &chip, uint16_t opcode);
// 8xy3

void ADD_Vx_Vy(chip8 &chip, uint16_t opcode);
// 8xy4

void SUB_Vx_Vy(chip8 &chip, uint16_t opcode);
// 8xy5

void SHR_Vx(chip8 &chip, uint16_t opcode);
// 8xy6

void SUBN_Vx_Vy(chip8 &chip, uint16_t opcode);
// 8xy7

void SHL_Vx(chip8 &chip, uint16_t opcode);
// 8xyE

void SNE_Vx_Vy(chip8 &chip, uint16_t opcode);
// 9xy0

void LD_I_addr(chip8 &chip, uint16_t opcode);
// Annn

void JP_V0_addr(chip8 &chip, uint16_t opcode);
// Bnnn

void RND_Vx_Byte(chip8 &chip, uint16_t opcode);
// Cxkk

void DRW_Vx_Vy_Nibble(chip8 &chip, uint16_t opcode);
// Dxyn

void SKP_Vx(chip8 &chip, uint16_t opcode);
// Ex9E

void SKNP_Vx(chip8 &chip, uint16_t opcode);
// ExA1

void LD_Vx_DT(chip8 &chip, uint16_t opcode);
// Fx07

void LD_Vx_K(chip8 &chip, uint16_t opcode);
// Fx0A

void LD_DT_Vx(chip8 &chip, uint16_t opcode);
// Fx15

void LD_ST_Vx(chip8 &chip, uint16_t opcode);
// Fx18

void ADD_I_Vx(chip8 &chip, uint16_t opcode);
// Fx1E

void LD_F_Vx(chip8 &chip, uint16_t opcode);
// Fx29

void LD_B_Vx(chip8 &chip, uint16_t opcode);
// Fx33

void LD_I_Vx(chip8 &chip, uint16_t opcode);
// Fx55

void LD_Vx_I(chip8 &chip, uint16_t opcode);
// Fx65

void decode_opcode(chip8 &chip, uint16_t opcode);

void init_tables();

#endif // OPCODES_HPP