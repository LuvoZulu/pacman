// header.h : include file for standard system include files,
// or project specific include files
//

// Constants
#pragma once
#define WALL '#'
#define PACMANC '9'
#define BLINKYC '1'
#define INKYC '2'
#define PINKYC '3'
#define CLYDEC '4'
#define GHOSTHOME '='
#define TELEPORTONE '@'
#define TELEPORTTWO '%'
#define TELEPORTTHREE '>'
#define TELEPORTFOUR '<'
#define PALLET '.'
#define BONUSPALLET 'o'
#define EMPTY ' '
#define FRUIT 'a'
#define START_WIDTH 500
#define START_HEIGHT 500
enum Direction {
	FIRST_EAST, SECOND_EAST,
	FIRST_WEST, SECOND_WEST,
	FIRST_NORTH, SECOND_NORTH,
	FIRST_SOUTH, SECOND_SOUTH,
};
enum State { Scatter, Chase, Frightened, Eaten };

// C RunTime Header Files
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_image.h>
#include <string>
#include <cstdio>
#include <cmath>
#include <utility>
#include <vector>

using Board = std::vector<std::string>;


//#include <png.h>
//#include <vector>
//#include <stdexcept>

// Struct to hold sprite data
//struct Sprite {
//    std::vector<unsigned char> pixels; // Pixel data (RGBA format)
//    int width;
//    int height;
//};

//// Function to scan through the image and extract sprites
//std::vector<Sprite> extractSprites(const std::vector<unsigned char>& imageData, int imageWidth, int imageHeight, int spriteWidth, int spriteHeight) {
//    if (imageWidth % spriteWidth != 0 || imageHeight % spriteHeight != 0) {
//        throw std::runtime_error("Image dimensions are not evenly divisible by sprite dimensions.");
//    }
//
//    std::vector<Sprite> sprites;
//    for (int y = 0; y < imageHeight; y += spriteHeight) {
//        for (int x = 0; x < imageWidth; x += spriteWidth) {
//            Sprite sprite;
//            sprite.width = spriteWidth;
//            sprite.height = spriteHeight;
//            sprite.pixels.resize(spriteWidth * spriteHeight * 4);
//
//            for (int sy = 0; sy < spriteHeight; ++sy) {
//                for (int sx = 0; sx < spriteWidth; ++sx) {
//                    int srcIndex = ((y + sy) * imageWidth + (x + sx)) * 4;
//                    int dstIndex = (sy * spriteWidth + sx) * 4;
//
//                    for (int channel = 0; channel < 4; ++channel) {
//                        sprite.pixels[dstIndex + channel] = imageData[srcIndex + channel];
//                    }
//                }
//            }
//            sprites.push_back(sprite);
//        }
//    }
//
//    return sprites;
//}


// Updating DeltaTime
// 
//const float targetFrameTime = 1.0f / 60.0f; // 60 FPS
//if (deltaSeconds < targetFrameTime) {
//	std::this_thread::sleep_for(std::chrono::duration<float>(targetFrameTime - deltaSeconds));
//}
//float pacmanSpeed = 100.0f; // Pixels per second
//float pacmanPosition = 0.0f;
//
//pacmanPosition += pacmanSpeed * deltaSeconds; // Move based on DeltaTime
