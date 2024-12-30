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
#define RUN_FAILURE -1
#define RUN_SUCCESS 0
#define NAME "Pacman"
#define NOTHING

enum Direction {
	FIRST_EAST, SECOND_EAST,
	FIRST_WEST, SECOND_WEST,
	FIRST_NORTH, SECOND_NORTH,
	FIRST_SOUTH, SECOND_SOUTH,
};
enum State { Scatter, Chase, Frightened, Eaten };

// C RunTime Header Files
#include <stdlib.h>
// #include <png.h> - has errors
#include <vector>
#include <stdexcept>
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