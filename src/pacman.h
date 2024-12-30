#include "framework.h"


#ifndef PACMAN_H
#define PACMAN_H

class pacman {
public:
	int SpriteNum;
	int Direction;
	std::vector<std::string> Loc;
public:
	pacman() : Direction(-1), lives(2), State("alive"), Score(0), PacmanSpeed(100.0f), SpriteNum(0), PacmanSprites(nullptr) {

		Position = { 0,0,0,0 };
		SpriteCord.push_back({ 0,0 });//East 1
		SpriteCord.push_back({ 0,1 });//East 2
		SpriteCord.push_back({ 1,0 });//West 1
		SpriteCord.push_back({ 1,1 });//West 2
		SpriteCord.push_back({ 2,0 });//Up 1
		SpriteCord.push_back({ 2,1 });//up 2
		SpriteCord.push_back({ 3,0 });//Down 1
		SpriteCord.push_back({ 3,1 });//Down 2

		Loc.push_back("C:\\Users\\zulul\\Documents\\pacman\\files\\resources\\sprites\\pacman\\east.png");
		Loc.push_back("C:\\Users\\zulul\\Documents\\pacman\\files\\resources\\sprites\\pacman\\east1.png");
		Loc.push_back("C:\\Users\\zulul\\Documents\\pacman\\files\\resources\\sprites\\pacman\\west.png");
		Loc.push_back("C:\\Users\\zulul\\Documents\\pacman\\files\\resources\\sprites\\pacman\\west1.png");
		Loc.push_back("C:\\Users\\zulul\\Documents\\pacman\\files\\resources\\sprites\\pacman\\north.png");
		Loc.push_back("C:\\Users\\zulul\\Documents\\pacman\\files\\resources\\sprites\\pacman\\north1.png");
		Loc.push_back("C:\\Users\\zulul\\Documents\\pacman\\files\\resources\\sprites\\pacman\\south.png");
		Loc.push_back("C:\\Users\\zulul\\Documents\\pacman\\files\\resources\\sprites\\pacman\\south1.png");
		Loc.push_back("C:\\Users\\zulul\\Documents\\pacman\\files\\resources\\sprites\\logo.png");

	}
	inline std::pair<int, int> get_pacman_pos(std::vector<std::string> map) {
		for (size_t row = 0; row < map.size(); row++)
		{
			for (size_t col = 0; col < map[row].size(); col++)
			{
				if (map[row][col] == PACMANC)
				{
					return { row, col };
				}
			}
		}
		return std::pair<int, int>();
	}
	void pacman_move(SDL_Event, Board& One,float DeltaTime);
	SDL_Texture* LoadSprites(SDL_Renderer* renderer, int rowIndex, int colIndex, const std::string pacLocation) const;
	~pacman() {
		Direction = -1;
		lives = -1;
		State = "";
		Score = -1;
		SDL_DestroyTexture(PacmanSprites);
	}
	int handle_pacman_movement(Board& One, int Index, float DeltaTime);
private:
	int Score;
	const float PacmanSpeed;
	int lives;
	std::string State;
	SDL_Texture* PacmanSprites;
	SDL_Rect Position;
	std::vector<std::pair<int, int>> SpriteCord;
private:
	inline SDL_Rect pacman_update(Board &One,float DeltaTime);
};

#endif //PACMAN_H