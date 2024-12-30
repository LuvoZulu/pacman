#include "ghost.h"


#ifndef RENDERER_H
#define RENDERER_H


struct Sprite {
	std::vector<unsigned char> pixels;
	int width;
	int height;
};


class Renderer
{
public:
	Renderer();
	void run();
	std::vector<Sprite> extractSprites(const std::vector<unsigned char>& imageData, int imageWidth, int imageHeight, int spriteWidth, int spriteHeight);
	~Renderer();
private:	
	int initialize_game();
	//void handle_events(); // handles the main application events
	void handle_game_events(); // handles the events when the game is playing
	void handle_score_events(); // handles events for score viewing
	std::vector<std::string> initialize_board() const;
	int draw_board(int SpriteNum);
	int load_icon(const std::string path);
	int load_image(const std::string path, int x, int y, int w, int h);
	int render_game();
	bool render_intro(int start_x, int start_y, int target_x, int target_y); // Renders the introductory animations
	bool is_over_mouse(SDL_Rect obj, int x_mouse, int y_mouse);
	SDL_Rect pressible_text(const std::string message, int x_pos, int y_pos, int wi, int hei);
	void update(SDL_Rect& rect,const int RectSpeed);
private:
	inline void set_cell_size() {
		this->CellSize = static_cast<int>(round((width + height) * CellSizePercent));
	}
	inline static double some_math(int x) {
		return static_cast<double>(x / 10);
	}
	inline static void print_board(Board one) {

		for (std::string x : one) {
			for (char y : x) {
				printf("%c ", y);
			}
			printf("\n");
		}
	}
	inline void delay() {

		this->FrameDelay = 1000 / TargetFps;
		while (!SDL_TICKS_PASSED(SDL_GetTicks(), PreviousFrameTime + FrameDelay));
		this->DeltaTime = static_cast<float>(SDL_GetTicks64() - PreviousFrameTime) / 1000;
		/*Uint64 count = SDL_GetTicks64() + 1000;
		while (SDL_GetTicks64() < count);*/
	}
	void draw_circle(int PosX, int PosY, int Radius);
	bool check_wall();

private:
	SDL_Window* GameWindow;
	SDL_Renderer* GameRenderer;
	SDL_Texture* GameTexture;
	SDL_Event event;
	SDL_Rect StartGameRect;
	SDL_Rect SeeScoreRect;
	pacman Pacman;
	Ghost Blinky;
	Ghost Inky;
	Ghost Pinky;
	Ghost Clyde;
	int CellSize;
	Board One;
	int Level;
	int width;
	int height;
	bool quit;
	int PlayGame;
	int SeeScore;
	Uint64 CurrentFrameTime; 
	Uint64 PreviousFrameTime;
	Uint64 TargetFps;
	Uint32 FrameDelay;
	float DeltaTime;
private:
	const double CellSizePercent = 0.011716461f;
};

#endif // RENDERER_H