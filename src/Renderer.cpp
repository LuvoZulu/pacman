#include "Renderer.h"


Renderer::Renderer() : GameRenderer(nullptr),GameWindow(nullptr),GameTexture(nullptr),Level(0),width(1107),height(600),CellSize(0),event(), quit(false)
, PlayGame(1),SeeScore(1),PreviousFrameTime(0),TargetFps(30),DeltaTime(0.0f),FrameDelay(0)
{
	StartGameRect = { -1,-1,-1,-1 };
	SeeScoreRect = { -1,-1,-1,-1 };
}

void Renderer::run()
{
	initialize_game();

	while (!this->quit) {
		while (SDL_PollEvent(&event) != 0) {
			switch (event.type) {
			case SDL_QUIT:
				this->quit = true;
				break;
			case SDL_WINDOWEVENT:
				if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
					width = event.window.data1;
					height = event.window.data2;
					set_cell_size();
					SDL_RenderSetLogicalSize(GameRenderer, width, height);
					SDL_RenderClear(GameRenderer);
				}
				break;
			case SDL_MOUSEBUTTONDOWN:
				if (event.button.button == SDL_BUTTON_LEFT || event.button.button == SDL_BUTTON_RIGHT) {
					int MouseX, MouseY;
					SDL_GetMouseState(&MouseX, &MouseY);

					if (is_over_mouse(StartGameRect, MouseX, MouseY)) {
						PlayGame = true;
					}
					else if (is_over_mouse(SeeScoreRect, MouseX, MouseY)) {
						SeeScore = true;
					}
				}
				break;
			}
		}

		if (PlayGame) {
			render_game();
		}
		else if (SeeScore) {
			// Score tables
		}
		else {
			//Possible bugs
			int TargetWidth = abs(static_cast<int>(width / 2.0 - width / 2.0)); 
			int TargetHeight = abs(static_cast<int>(height / 5.0 - width / 2.0));
			load_image("C:\\Users\\zulul\\Documents\\pacman\\files\\resources\\sprites\\logo.PNG", TargetWidth,TargetHeight , this->width, this->height);
			StartGameRect = pressible_text("Start Game", static_cast<int>(width / 2.0) + 20, static_cast<int>(height / 2.0), 120, 80);
			SeeScoreRect = pressible_text("Score", StartGameRect.x + 60, StartGameRect.y + 120, 100, 60);
			SDL_RenderPresent(GameRenderer); // Possible bug in this call
		}

		SDL_RenderClear(GameRenderer);
		delay();		
		// int SpriteNum = 1; - Every Entity Class handles this individually
		SDL_RenderClear(GameRenderer);

		//if in game call render game else render welcome screen 

		SDL_SetRenderDrawColor(GameRenderer, 0x00, 0x00, 0x00, 0xff);
		SDL_RenderPresent(GameRenderer);
	}
}

void Renderer::initialize_game()
{
	if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
		SDL_Log("Failed to safe start SDL.\n Failed with ERROR : %s\n", SDL_GetError());
		printf("Unable to start SDL.\n SDL_ERROR : %s\n", SDL_GetError());
		return;
	}

	if (TTF_Init() < 0 || IMG_Init(IMG_INIT_PNG) < 0) {
		SDL_Log("Failed to intialize TTF or SDL_IMG.\n Exited with code : %s\n", SDL_GetError());
		printf("Unable to initialize TTF or IMG. \n SDL_ERROR : %s\n", SDL_GetError());
		return;
	}

	load_icon("C:\\Users\\zulul\\Documents\\pacman\\files\\resources\\sprites\\intro.PNG");
	SDL_RenderSetLogicalSize(this->GameRenderer, this->width, this->height);

	float StartX = 0;
	int StartY = height / 5.0f;
	int EndX = static_cast<int>(width / 2.0 - START_HEIGHT / 2.0);
	int EndY = static_cast<int>(width / 2.0 - START_HEIGHT / 2.0);

	while (!render_intro(StartX, StartY, EndX, EndY)) {
		StartX += some_math(EndX);
		delay();
	}

	set_cell_size();
	GameWindow = SDL_CreateWindow("Pacman", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1107, 600, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
	GameRenderer = SDL_CreateRenderer(GameWindow, -1, SDL_RENDERER_ACCELERATED);

	if (!GameWindow || !GameRenderer) {
		SDL_Log("Failed to render window and call renderer.\n Exited with code : %s\n", SDL_GetError());
		printf("Unable to render game window and renderer.\n SDL_ERROR : %s\n", SDL_GetError());
		return;
	}

	this->One = initialize_board();
	return;
}


void Renderer::handle_game_events()
{
	//targetFPS
	// framedelay = 1000/targetFPS
	//int PreviousFrameTime;
	switch (this->event.type) {
		case SDL_QUIT:
			this->quit = true;
			break;
		case SDL_WINDOWEVENT:

			if (this->event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
				this->width = this->event.window.data1;
				this->height = this->event.window.data2;
				SDL_RenderSetLogicalSize(this->GameRenderer, this->width, this->height);
				SDL_RenderClear(GameRenderer);
			}

			break;
		case SDL_KEYDOWN:
			Pacman.
				pacman_move(this->event, this->One,DeltaTime);
			break;
		default:
			Pacman.pacman_move(this->event, this->One,DeltaTime);
			break;
	}

	return;
}

void Renderer::handle_score_events()
{
}

std::vector<std::string> Renderer:: initialize_board() const
{
	std::vector<std::string> one;
	if (this->Level % 2 != 0) { // Odd
		one = {
		"#####################",
		"#.........##........#",
		"#.##.###..##.###.##.#",
		"#o##.###..##.###.##o#",
		"#.##.###..##.###.##.#",
		"#...................#",
		"#.###.# ##### #.###.#",
		"#.....#   #   #.....#",
		"#####.### # ###.#####",
		"    #.#   1   #.#    ",
		"#####.# ##=## #.#####",
		"%.....  #324#  .....@",
		"#####.# ##### #.#####",
		"    #.#   a   #.#    ",
		"#####.# ##### #.#####",
		"#.........#.........#",
		"#.###.###.#.###.###.#",
		"#o..#...........#..o#",
		"###.#.#.#####.#.#.###",
		"#.....#...#...#.....#",
		"# ####### # ####### #",
		"#...................#",
		"#####################"
		};
	}
	else if (this->Level % 2 == 0) { // Even

		one = {
		"#####################",
		"#.....#.......#.....#",
		"#a###.#.#####.#.###o#",
		"#...................#",
		"###.#.###.#.###.#.###",
		"..#.#.###.#.###.#.#  ",
		"###.#.....#.....#.###",
		"%  .### ##### ###.  @",
		"###.      1      .###",
		"  #.### ##=## ###.#  ",
		"  #.#   #324#   #.#  ",
		"  #.# # #===# # #.#  ",
		"###.# # ##### # #.###",
		"<  .  #       #  .  >",
		"###.##### # #####.###",
		"  #.....  #  .....#  ",
		"###.###.#####.###.###",
		"#...................#",
		"#.##.###..#..###.##.#",
		"#.##.#....#....#.##.#",
		"#o##.#.#######.#.##a#",
		"#...................#",
		"#####################"
		};
	}
	return one;
}

int Renderer:: draw_board(int SpriteNum)
{
	SDL_Rect Wall = { 0,0,0,0 };
	SDL_Texture* PacmanTexture = nullptr;
	SDL_Rect PacmanRect = { 0,0,0,0 };
	int currentWidth;
	int currentHeight;
	int finalWidth;
	int finalHeight;

	if (One.size() <= 0)
		return -1;

	for (int y = 0; y < One.size(); y++) {
		for (int x = 0; x < One[y].size(); x++) {
			currentWidth = static_cast<int>((x * CellSize));
			currentHeight = static_cast<int>((y * CellSize));
			finalWidth = static_cast<int>(this->width / 2) - currentWidth;
			finalHeight = static_cast<int>(this->height / 2) - currentHeight;

			Wall = {finalWidth ,finalHeight , CellSize ,CellSize };

			switch (One[y][x]) {
			case WALL:
				SDL_SetRenderDrawColor(this->GameRenderer, 0, 0, 255, 255);
				SDL_RenderFillRect(this->GameRenderer, &Wall);
				break;
			case BONUSPALLET:
				SDL_SetRenderDrawColor(this->GameRenderer, 255, 0, 255, 255);
				SDL_RenderDrawPoint(this->GameRenderer, Wall.x + CellSize / 2, Wall.y + CellSize / 2);
				break;
			case GHOSTHOME:
				SDL_SetRenderDrawColor(this->GameRenderer, 255, 255, 255, 255);
				SDL_RenderFillRect(this->GameRenderer, &Wall);
				break;
			case FRUIT:
				SDL_SetRenderDrawColor(this->GameRenderer, 255, 255, 255, 255);
				SDL_RenderFillRect(this->GameRenderer, &Wall);
				break;
			case BLINKYC:
				SDL_SetRenderDrawColor(this->GameRenderer, 255, 0, 0, 255);
				SDL_RenderFillRect(this->GameRenderer, &Wall);
				break;
			case INKYC:
				SDL_SetRenderDrawColor(this->GameRenderer, 0, 0, 180, 255);
				SDL_RenderFillRect(this->GameRenderer, &Wall);
				break;
			case PINKYC:
				SDL_SetRenderDrawColor(this->GameRenderer, 0, 255, 0, 255);
				SDL_RenderFillRect(this->GameRenderer, &Wall);
				break;
			case CLYDEC :
				SDL_SetRenderDrawColor(this->GameRenderer, 0, 255, 0, 255);
				SDL_RenderFillRect(this->GameRenderer, &Wall);
				break;
			}
		}
	}
	SDL_DestroyTexture(PacmanTexture);
	return 1;
}

void Renderer::load_icon(const std::string path)
{
	SDL_Surface* IconSurface = NULL;
	IconSurface = IMG_Load(path.c_str());

	if (!IconSurface) {
		SDL_Log("Failed to load IconSurface.\n Exited with code : %s\n", IMG_GetError());
		printf("Failed to load window icon image!\n SDL_Error: %s\n", IMG_GetError());
		return;
	}

	SDL_SetWindowIcon(this->GameWindow, IconSurface);
	SDL_FreeSurface(IconSurface);
	return;
}

int Renderer::load_image(const std::string path, int x, int y, int w, int h)
{
	SDL_Surface* ImgSurface = IMG_Load(path.c_str());

	if (!ImgSurface) {
		SDL_Log("Failed to load ImgSurface.\n Exited with code: %s\n", IMG_GetError());
		printf("Unable to load image.\n Exited with code: %s\n", IMG_GetError());
		return 1;
	}

	SDL_Texture* ImgTexture = SDL_CreateTextureFromSurface(this->GameRenderer, ImgSurface);

	if (!ImgTexture) {
		SDL_Log("Failed to create image texture. Exited with code: %s\n", SDL_GetError());
		printf("Unable to create image texture. SDL_Error: %s\n", SDL_GetError());
		return 1;
	}

	SDL_Rect DestRect = { x,y,w,h };
	SDL_RenderCopy(this->GameRenderer, ImgTexture, NULL, &DestRect);
	SDL_DestroyTexture(ImgTexture);

	return 0;
}

void Renderer::render_game()
{
	if (draw_board(Pacman.SpriteNum) == -1) {
		SDL_DestroyRenderer(GameRenderer);
		SDL_DestroyWindow(GameWindow);
		return;
	}
}

bool Renderer::render_intro(int start_x, int start_y, int target_x, int target_y)
{
	if (start_x == target_x) {
		return true;
	}
	load_image("C:\\Users\\zulul\\Documents\\pacman\\files\\resources\\sprites\\logo.PNG", start_x, start_y, this->width, this->height);
		return false;
}

bool Renderer::is_over_mouse(SDL_Rect obj, int x_mouse, int y_mouse)
{
	return (x_mouse > obj.x && x_mouse < obj.x + obj.w && y_mouse > obj.y && y_mouse < obj.y + obj.h);
}

SDL_Rect Renderer::pressible_text(const std::string message, int x_pos, int y_pos, int wi, int hei)
{
	TTF_Font* Font = TTF_OpenFont("C:\\Users\\zulul\\Documents\\pacman\\files\\bin\\font.ttf", 18);

	if (!Font) {
		SDL_Log("Failed to copy font.\n Exited with code: %s\n", TTF_GetError());
		printf("Unable to load font.\n TTF_ERROR: %s\n", TTF_GetError());
		return SDL_Rect(); // or return {0,0,0,0}
	}

	SDL_Color Color = {0,252,180,255};
	SDL_Surface* TextSurface = TTF_RenderText_Solid(Font, message.c_str(), Color);

	if (TextSurface) {
		SDL_Log("Failed to load TextSurface.\n Exited with code : %s\n", TTF_GetError());
		printf("Unable to load text surface.\n TTF_ERROR : %s\n", TTF_GetError());
		return SDL_Rect();
	}

	SDL_Texture* TextTexture = SDL_CreateTextureFromSurface(this->GameRenderer, TextSurface);
	SDL_Rect TextRect = { x_pos - wi / 2, y_pos - hei / 2,wi,hei };
	SDL_RenderCopy(this->GameRenderer, TextTexture, NULL, &TextRect);

	SDL_FreeSurface(TextSurface);
	SDL_DestroyTexture(TextTexture);
	TTF_CloseFont(Font);

	return TextRect;
}


Renderer::~Renderer()
{
	SDL_DestroyRenderer(GameRenderer);
	SDL_DestroyTexture(GameTexture);
	SDL_DestroyWindow(GameWindow);
}