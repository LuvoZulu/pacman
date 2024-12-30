// pacman.cpp : Defines the entry point for the application.
//

#include "pacman.h"



SDL_Texture* pacman::LoadSprites(SDL_Renderer* renderer, int rowIndex, int colIndex, const std::string pacLocation) const
{
    SDL_Texture* SpriteTexture = nullptr;
    SDL_Surface* SpriteSurface = IMG_Load(pacLocation.c_str());

    if (!SpriteSurface) {
        SDL_Log("Failed to load pacmam images. \n Failed with ERROR : %s\n", IMG_GetError());
        printf("Unable to load pacman images.\n SDL_ERROR : %s\n", IMG_GetError());
        return SpriteTexture;
    }

    int SpriteWidth = rowIndex;
    int SpriteHeight = colIndex;

    if (SpriteWidth <= 0 || SpriteHeight <= 0) {
        SDL_Log("Invalid sprite dimenstions for images.\n Failed with ERROR : %s\n", SDL_GetError());
        printf("Indices out of bounds for images.\n SDL_ERROR : %s\n", SDL_GetError());
        return SpriteTexture;
    }

    SDL_Rect SpriteRect = { 0,0,SpriteWidth,SpriteHeight };
    SDL_Surface* SpritesSurface = nullptr;
    SpritesSurface = SDL_CreateRGBSurface(0, SpriteWidth, SpriteHeight, 32, SDL_PIXELFORMAT_RGBA32, SDL_PIXELFORMAT_RGBA32, SDL_PIXELFORMAT_RGBA32, SDL_PIXELFORMAT_RGBA32);

    if (!SpritesSurface) {
        SDL_Log("Failed to create surface for sprites from the pacman image.\n Exited with ERROR : %s\n", SDL_GetError());
        printf("Unable to create surface for sprite from pacman image. \n SDL_ERROR : %s\n", SDL_GetError());
        return SpriteTexture;
    }

    SDL_BlitSurface(SpriteSurface, nullptr, SpritesSurface, nullptr);
    SpriteTexture = SDL_CreateTextureFromSurface(renderer, SpritesSurface);

    if (!SpriteTexture) {
        SDL_Log("Failed to create texture from pacman surface!\n Exited with ERROR : %s\n", SDL_GetError());
        printf("Unable to attach the sprite surface to the texture.\n SDL_ERROR : %s\n", SDL_GetError());
        return SpriteTexture;
    }

    SDL_FreeSurface(SpritesSurface);
    SDL_FreeSurface(SpriteSurface);

    return SpriteTexture;
}

SDL_Rect pacman::pacman_update(Board& One,float DeltaTime)
{
    Position.y = get_pacman_pos(One).first;
    Position.x = get_pacman_pos(One).second;
    //pacmanPosition += pacmanSpeed * deltaSeconds; // Move based on DeltaTime

    switch (Direction) {
    case FIRST_SOUTH:
    case SECOND_SOUTH:
        Position.y += static_cast<int>(PacmanSpeed * DeltaTime);
        break;
    case FIRST_EAST:
    case SECOND_EAST:
        Position.x += static_cast<int>(PacmanSpeed * DeltaTime);
        break;
    case FIRST_NORTH:
    case SECOND_NORTH:
        Position.y -= static_cast<int>(PacmanSpeed * DeltaTime);
        break;
    case FIRST_WEST:
    case SECOND_WEST:
        Position.x -= static_cast<int>(PacmanSpeed * DeltaTime);
        break;
    default:
        break;
    }


    One[Position.y][Position.x] = PACMANC;
    return SDL_Rect();
}

int pacman::handle_pacman_movement(Board& One, int Index, float DeltaTime)
{
    int PacmanX = get_pacman_pos(One).first;
    int PacmanY = get_pacman_pos(One).second;

    switch (this->Direction)
    {
        case FIRST_SOUTH:
        case SECOND_SOUTH:
            PacmanY += static_cast<int>(round(PacmanSpeed * DeltaTime));
            break;
        case FIRST_EAST:
        case SECOND_EAST:
            PacmanX += static_cast<int>(round(PacmanSpeed * DeltaTime));
            break;
        case FIRST_NORTH:
        case SECOND_NORTH:
            PacmanY -= static_cast<int>(round(PacmanSpeed * DeltaTime));
            break;
        case FIRST_WEST:
        case SECOND_WEST:
            PacmanX -= static_cast<int>(round(PacmanSpeed * DeltaTime));
            break;
    }

    One[PacmanY][PacmanX] = PACMANC;

    return Index == 1 ? 0 : 1;
}

void pacman::pacman_move(SDL_Event event, Board& One,float DeltaTime)// I think I dont need to include pacman as a parameter here
{
    std::pair<int, int> Pos = get_pacman_pos(One);
    int PacmanY = Pos.first;
    int PacmanX = Pos.second;

    switch (event.key.keysym.sym)
    {
        case SDLK_UP:
            if (PacmanY < One.size() - 1 && One[PacmanY - 1][PacmanX] != WALL && One[PacmanY - 1][PacmanX] != GHOSTHOME && One[PacmanY - 1][PacmanX] != BLINKYC && One[PacmanY - 1][PacmanX] != INKYC && One[PacmanY - 1][PacmanX] != PINKYC && One[PacmanY - 1][PacmanX] != CLYDEC) {
                One[PacmanY][PacmanX] = EMPTY;
                Direction = FIRST_NORTH;
            }
            break;
        case SDLK_DOWN:
            if (PacmanY < One.size() - 1 && One[PacmanY + 1][PacmanX] != WALL && One[PacmanY + 1][PacmanX] != GHOSTHOME && One[PacmanY + 1][PacmanX] != BLINKYC && One[PacmanY + 1][PacmanX] != INKYC && One[PacmanY + 1][PacmanX] != PINKYC && One[PacmanY + 1][PacmanX] != CLYDEC) {
                One[PacmanY][PacmanX] = EMPTY;
                Direction = FIRST_SOUTH;
            }
            break;
        case SDLK_LEFT:
            if (PacmanX < One.size() - 1 && One[PacmanY][PacmanX - 1] != WALL && One[PacmanY][PacmanX - 1] != GHOSTHOME && One[PacmanY][PacmanX - 1] != BLINKYC && One[PacmanY][PacmanX - 1] != INKYC && One[PacmanY][PacmanX - 1] != PINKYC && One[PacmanY][PacmanX - 1] != CLYDEC) {
                One[PacmanY][PacmanX] = EMPTY;
                Direction = FIRST_WEST;
            }
            break;
        case SDLK_RIGHT:
            if (PacmanX < One.size() - 1 && One[PacmanY][PacmanX + 1] != WALL && One[PacmanY][PacmanX + 1] != GHOSTHOME && One[PacmanY][PacmanX + 1] != BLINKYC && One[PacmanY][PacmanX + 1] != INKYC && One[PacmanY][PacmanX + 1] != PINKYC && One[PacmanY][PacmanX + 1] != CLYDEC) {
                One[PacmanY][PacmanX] = EMPTY;
                Direction = FIRST_EAST;
            }
            break;
        default:
            break;
    }
    pacman_update(One,DeltaTime);

    return NOTHING;
}
