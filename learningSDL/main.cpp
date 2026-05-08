//
//  main.cpp
//  learningSDL
//
//  Created by sandhya on 30/10/25.
//

//#include <iostream>
//#include <SDL3/SDL.h>
//
//int main(int argc, char* argv[])
//{
//    // Initialize SDL (using video subsystem for demonstration)
//    if (!SDL_Init(SDL_INIT_VIDEO)) {
//        std::cerr << "SDL could not initialize! SDL_Error: "
//                  << SDL_GetError() << std::endl;
//        return 1;
//    }
//    
//    std::cout << "SDL initialized SDL_Version: "
//              << SDL_GetVersion() << std::endl;
//    
//    SDL_Delay(30000);
//
//    SDL_Quit();
//    return 0;
//}

#include <SDL3/SDL.h>
#include <iostream>
#include <cmath>  // For sin() and cos() to create smooth color transitions

int main(int argc, char* argv[]) {
    // Initialize SDL video subsystem
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    // Create a window directly (centered)
    SDL_Window* window = SDL_CreateWindow("SDL3 Color Transition Window",
                                          800, 600,
                                          SDL_WINDOW_RESIZABLE);
    if (!window) {
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }
    
    // Create a renderer
    SDL_Renderer* renderer = SDL_CreateRenderer(window, SDL_SOFTWARE_RENDERER);
    
    if (!renderer) {
        std::cerr << "SDL_CreateRenderer Error: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Set up variables for dynamic color change
    float time = 0.0f;  // Time variable for color calculation
    bool running = true;
    SDL_Event e;

    // Event loop to keep the window open until closed
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT)
                running = false;
        }

        // Calculate RGB values based on sine/cosine wave functions to smoothly transition colors
        Uint8 red = static_cast<Uint8>((sin(time) * 127.5) + 127.5);  // Range: 0-255
        Uint8 green = static_cast<Uint8>((sin(time + 2.0f) * 127.5) + 127.5);  // Phase shift for green
        Uint8 blue = static_cast<Uint8>((sin(time + 4.0f) * 127.5) + 127.5);  // Phase shift for blue

        // Set the draw color (smoothly changing every frame)
        SDL_SetRenderDrawColor(renderer, red, green, blue, 255);  // Full opacity
        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);

        // Update the time variable for the next frame
        time += 0.01f;  // Adjust speed of color transition
//        std::cout << "time : " << time << std::endl;

        // Delay to control the frame rate (approx 60 FPS)
        SDL_Delay(16);
    }

    // Clean up
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

