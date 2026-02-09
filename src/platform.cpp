#include "platform.hpp"

Platform::Platform(const char* title, int windowWidth, int windowHeight,
                   int textureWidth, int textureHeight) {
    // Initialize SDL3 video subsystem
    SDL_Init(SDL_INIT_VIDEO);
    
    // Create window (SDL3 uses flags differently than SDL2)
    window = SDL_CreateWindow(title, windowWidth, windowHeight, 
                              SDL_WINDOW_RESIZABLE);
    
    // Create renderer with VSync enabled
    renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);
    
    // Create texture for the CHIP-8 display
    // SDL_PIXELFORMAT_RGBA32 is the SDL3 equivalent of ARGB8888
    texture = SDL_CreateTexture(renderer,
                               SDL_PIXELFORMAT_RGBA32,
                               SDL_TEXTUREACCESS_STREAMING,
                               textureWidth, textureHeight);
    
    // Set texture scaling to nearest neighbor (sharp pixels)
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
}

Platform::~Platform() {
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void Platform::Update(const void* buffer, int pitch) {
    // Upload pixel data to GPU texture
    SDL_UpdateTexture(texture, nullptr, buffer, pitch);
    
    // Clear screen to black
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    
    // Draw texture to fill entire window
    SDL_RenderTexture(renderer, texture, nullptr, nullptr);
    
    // Present to screen
    SDL_RenderPresent(renderer);
}

bool Platform::ProcessInput(uint8_t* keys) {
    bool quit = false;
    SDL_Event event;
    
    // Process all pending events
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_EVENT_QUIT:
                quit = true;
                break;
                
            case SDL_EVENT_KEY_DOWN:
                // Handle key presses
                switch (event.key.key) {
                    case SDLK_ESCAPE: quit = true; break;
                    case SDLK_X: keys[0x0] = 1; break;
                    case SDLK_1: keys[0x1] = 1; break;
                    case SDLK_2: keys[0x2] = 1; break;
                    case SDLK_3: keys[0x3] = 1; break;
                    case SDLK_Q: keys[0x4] = 1; break;
                    case SDLK_W: keys[0x5] = 1; break;
                    case SDLK_E: keys[0x6] = 1; break;
                    case SDLK_A: keys[0x7] = 1; break;
                    case SDLK_S: keys[0x8] = 1; break;
                    case SDLK_D: keys[0x9] = 1; break;
                    case SDLK_Z: keys[0xA] = 1; break;
                    case SDLK_C: keys[0xB] = 1; break;
                    case SDLK_4: keys[0xC] = 1; break;
                    case SDLK_R: keys[0xD] = 1; break;
                    case SDLK_F: keys[0xE] = 1; break;
                    case SDLK_V: keys[0xF] = 1; break;
                }
                break;
                
            case SDL_EVENT_KEY_UP:
                // Handle key releases
                switch (event.key.key) {
                    case SDLK_X: keys[0x0] = 0; break;
                    case SDLK_1: keys[0x1] = 0; break;
                    case SDLK_2: keys[0x2] = 0; break;
                    case SDLK_3: keys[0x3] = 0; break;
                    case SDLK_Q: keys[0x4] = 0; break;
                    case SDLK_W: keys[0x5] = 0; break;
                    case SDLK_E: keys[0x6] = 0; break;
                    case SDLK_A: keys[0x7] = 0; break;
                    case SDLK_S: keys[0x8] = 0; break;
                    case SDLK_D: keys[0x9] = 0; break;
                    case SDLK_Z: keys[0xA] = 0; break;
                    case SDLK_C: keys[0xB] = 0; break;
                    case SDLK_4: keys[0xC] = 0; break;
                    case SDLK_R: keys[0xD] = 0; break;
                    case SDLK_F: keys[0xE] = 0; break;
                    case SDLK_V: keys[0xF] = 0; break;
                }
                break;
        }
    }
    
    return quit;
}