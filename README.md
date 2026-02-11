# Chip-8 Emulator

A C++ implementation of a CHIP-8 emulator for the classic 1970s virtual machine. This project serves as a practical exploration of computer architecture and low-level programming.

## Project Motivation

This emulator was built with two primary learning goals in mind:

1. **Understanding C++**: Building this project provided hands-on experience with C++ fundamentals, including memory management, object-oriented design, and working with external libraries like SDL3 for graphics rendering.

2. **Understanding Computer Architecture**: By implementing an emulator from scratch, I gained deeper insights into how processors work at a fundamental level. The CHIP-8 virtual machine serves as an ideal educational platform—simple enough to be comprehensible, yet complex enough to cover the essential concepts of CPU design.

The CHIP-8 is a virtual machine from the 1970s, originally designed to make games more portable across different platforms. Its simplicity makes it an excellent subject for learning emulation principles.

## What I Learned

### The Fetch-Decode-Execute Cycle

The heart of any CPU is the fetch-decode-execute cycle—the fundamental process that drives all computation. Through building this emulator, I developed a practical understanding of:
- **Fetching**: Retrieving the next instruction from memory at the program counter
- **Decoding**: Interpreting the binary instruction to determine what operation to perform
- **Executing**: Carrying out the operation and updating the system state

This cycle repeats billions of times per second in modern processors, but implementing it explicitly in an emulator makes the concept crystal clear.

### Unsigned vs. Signed Data Types

One critical lesson was understanding the implications of unsigned versus signed data types. In the CHIP-8:
- **Unsigned values** are used for memory addresses and raw bit patterns, allowing the full range of positive values
- **Signed values** are necessary for operations that need to represent negative numbers or use two's complement arithmetic

Choosing the correct data type prevents subtle bugs and ensures proper behavior of arithmetic operations and comparisons.

### Graphics Rendering

Implementing graphics was enlightening in several ways:
- Understanding how frame buffers work—a 2D array of pixels that represents what's displayed on screen
- Learning about the timing requirements between emulation and rendering (ensuring the emulation runs at the correct speed)
- Using SDL3 to abstract away platform-specific graphics code and focus on the emulation logic

The CHIP-8's simple monochrome graphics (64x32 pixels) made this a manageable introduction to graphics programming.

## Building and Running

### Prerequisites
- C++ compiler (GCC/G++ or compatible)
- SDL3 development libraries
- CMake or a build system

### Building
Create a .bat file and compile using C++ with the lib and include of SDL3

Or use the provided build task in VS Code.

## Sources

This project was built with reference to several excellent resources:

- **[How to write an emulator: Chip-8 interpreter](https://multigesture.net/articles/how-to-write-an-emulator-chip-8-interpreter/)** by Laurence Miller - A comprehensive guide to the CHIP-8 architecture and instruction set
- **[Building a Chip-8 Emulator](https://austinmorlan.com/posts/chip8_emulator/)** by Austin Morlan - Detailed implementation walkthrough with excellent explanations
- **[Timendus Chip-8 Test Suite](https://github.com/Timendus/chip8-test-suite/tree/main)** - ROM files and test cases for validating emulator behavior
- **[CHIP-8 Variant Opcode Table](https://chip8.gulrak.net/#quirk5)** - CHIP-8 Opcode Variant Table

## Implementation Notes

This is an implementation of the **original CHIP-8**, not the Super-Chip extensions. The emulator focuses on core functionality and accuracy to the original specification.
