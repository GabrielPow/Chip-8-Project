#ifndef CHIP8
#define CHIP8

#include "cpu.hpp"
#include "platform.hpp"
#include <chrono>
#include <iostream>

chip8 Chip8;

int main(int argc, char** argv) {
    // Initialize Chip8 system and load game here
    
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <Scale> <Delay> <ROM>\n";
        std::cerr << "Example: " << argv[0] << " 10 2 pong.ch8\n";
        return 1;
    }

    Chip8.initialize();
    
    int videoScale = std::stoi(argv[1]);    // Window scale multiplier
    int cycleDelay = std::stoi(argv[2]);    // Milliseconds between cycles
    const char* romFilename = argv[3];      // ROM file to load
    
    // Create platform (window and renderer)
    Platform platform("CHIP-8 Emulator",
                     VIDEO_WIDTH * videoScale,
                     VIDEO_HEIGHT * videoScale,
                     VIDEO_WIDTH,
                     VIDEO_HEIGHT
                    );
    

    Chip8.loadGame(romFilename);
    
    // Calculate pitch (bytes per row)
    // Assuming chip8.video is uint32_t[VIDEO_WIDTH * VIDEO_HEIGHT]
    int videoPitch = sizeof(uint32_t) * VIDEO_WIDTH;
    
    // Timing variables
    auto lastCycleTime = std::chrono::high_resolution_clock::now();
    bool quit = false;
    
    // Main emulation loop
    while (!quit) {
        // Process input every frame
        quit = platform.ProcessInput(Chip8.keys);
        
        // Calculate time since last cycle
        auto currentTime = std::chrono::high_resolution_clock::now();
        float dt = std::chrono::duration<float, std::chrono::milliseconds::period>(
            currentTime - lastCycleTime).count();
        
        // Only run cycle if enough time has passed
        if (dt > cycleDelay) {
            lastCycleTime = currentTime;
            
            // Execute one CHIP-8 instruction cycle
            Chip8.emulateCycle();
            
            // Update display
            platform.Update(Chip8.graphics, videoPitch);
        }
    }
    
    return 0;
}

#endif // Chip8_CPP