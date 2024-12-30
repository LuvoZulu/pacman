#include "Renderer.h"


Renderer::Renderer() : GameRenderer(nullptr),GameWindow(nullptr),GameTexture(nullptr),Level(0),width(1107),height(600),CellSize(0),event(), quit(false)
, PlayGame(false),SeeScore(false),PreviousFrameTime(0),TargetFps(60),DeltaTime(0.0f),FrameDelay(0),CurrentFrameTime(0)
{
	StartGameRect = { -1,-1,-1,-1 };
	SeeScoreRect = { -1,-1,-1,-1 };

	SDL_memset(&event, 0, sizeof(event));
}

void Renderer::run()
{
	if (initialize_game() == RUN_FAILURE) {
		SDL_Log("Failed to initialize the game.\n Exited with code : %s\n", SDL_GetError());
		return;
	}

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
		SDL_RenderClear(GameRenderer);

		if (PlayGame) {
			render_game();
		}
		else if (SeeScore) {
			// Score tables
		}
		else {
			//Possible bugs
			int TargetWidth = abs(static_cast<int>(width / 2.0 - START_WIDTH )); 
			int TargetHeight = abs(static_cast<int>(height / 5.0 - START_HEIGHT / 2.5));

			load_image("C:\\dev\\pacman\\resources\\sprites\\Picture1b.PNG", TargetWidth,TargetHeight ,width - 150, height/2);

			StartGameRect = pressible_text("Start Game", static_cast<int>(width / 2.0) - 10, static_cast<int>(height / 2.0), 300, 80);
			SeeScoreRect = pressible_text("Score", StartGameRect.x + 150, StartGameRect.y + 120, 250, 60);
		}
		
		SDL_SetRenderDrawColor(GameRenderer, 0, 0, 0, 255);
		SDL_RenderPresent(GameRenderer);
		//SDL_Delay(60);
		delay();
	}

	return NOTHING;
}

std::vector<Sprite> Renderer::extractSprites(const std::vector<unsigned char>& imageData, int imageWidth, int imageHeight, int spriteWidth, int spriteHeight)
{
	if (imageWidth % spriteWidth != 0 || imageHeight % spriteHeight != 0) {
		SDL_Log("Image dimensions are not evenly divisible by sprite dimensions.");
		return std::vector<Sprite>();
	}

	std::vector<Sprite> sprites;
	for (int y = 0; y < imageHeight; y += spriteHeight) {
		for (int x = 0; x < imageWidth; x += spriteWidth) {
			Sprite sprite;
			sprite.width = spriteWidth;
			sprite.height = spriteHeight;
			sprite.pixels.resize(spriteWidth * spriteHeight * 4);

			for (int sy = 0; sy < spriteHeight; ++sy) {
				for (int sx = 0; sx < spriteWidth; ++sx) {
					int srcIndex = ((y + sy) * imageWidth + (x + sx)) * 4;
					int dstIndex = (sy * spriteWidth + sx) * 4;

					for (int channel = 0; channel < 4; ++channel) {
						sprite.pixels[dstIndex + channel] = imageData[srcIndex + channel];
					}
				}
			}
			sprites.push_back(sprite);
		}
	}

	return sprites;
}

int Renderer::initialize_game()
{
	if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
		SDL_Log("Failed to safe start SDL.\n Failed with ERROR : %s\n", SDL_GetError());
		SDL_Quit();
		return RUN_FAILURE;
	}

	if (TTF_Init() < 0 || IMG_Init(IMG_INIT_PNG) < 0) {
		SDL_Log("Failed to intialize TTF or SDL_IMG.\n Exited with code : %s\n", SDL_GetError());
		SDL_Quit();
		return RUN_FAILURE;
	}

	set_cell_size();
	GameWindow = SDL_CreateWindow(NAME, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
	GameRenderer = SDL_CreateRenderer(GameWindow, -1, SDL_RENDERER_ACCELERATED);

	if (!GameWindow || !GameRenderer) {
		SDL_Log("Failed to render window and call renderer.\n Exited with code : %s\n", SDL_GetError());
		SDL_Quit();
		return RUN_FAILURE;
	}

	if (load_icon("C:\\dev\\pacman\\resources\\sprites\\pacman\\east.PNG") == RUN_FAILURE) {
		SDL_Quit();
		return RUN_FAILURE;
	}
	SDL_RenderSetLogicalSize(this->GameRenderer, this->width, this->height);

	float StartX = 0;
	int StartY = height / 5.0f;
	int EndX = static_cast<int>(width / 2.0 - START_HEIGHT / 2.0);
	int EndY = static_cast<int>(width / 2.0 - START_HEIGHT / 2.0);

	// Fix bug here
	// Possibly infinite loop
	while (!render_intro(StartX, StartY, EndX, EndY)) {
		StartX += some_math(EndX);
		delay();
		SDL_RenderClear(this->GameRenderer);
	}

	this->One = initialize_board();
	return RUN_SUCCESS;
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
			Pacman.pacman_move(this->event, this->One,DeltaTime);
			break;
		default:
			Pacman.pacman_move(this->event, this->One,DeltaTime);
			break;
	}

	return NOTHING;
}

void Renderer::handle_score_events()
{
	return NOTHING;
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
		return RUN_FAILURE;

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
				draw_circle(Wall.x + CellSize / 2, Wall.y + CellSize / 2, CellSize / 5);
				break;
			case GHOSTHOME:
				SDL_SetRenderDrawColor(this->GameRenderer, 255, 255, 255, 255);
				SDL_RenderFillRect(this->GameRenderer, &Wall);
				break;
			case PALLET:
				SDL_SetRenderDrawColor(this->GameRenderer, 255, 255, 255, 255);
				SDL_RenderFillRect(this->GameRenderer, &Wall);
				break;
			case PACMANC:

				switch (Pacman.Direction) {
					case FIRST_SOUTH:
						PacmanTexture = Pacman.LoadSprites(GameRenderer, Wall.w, Wall.h, Pacman.Loc[FIRST_SOUTH]);
					case SECOND_SOUTH:
						PacmanTexture = Pacman.LoadSprites(GameRenderer, Wall.w, Wall.h, Pacman.Loc[SECOND_SOUTH]);
						break;
					case FIRST_EAST:
						PacmanTexture = Pacman.LoadSprites(GameRenderer, Wall.w, Wall.h, Pacman.Loc[FIRST_EAST]);
					case SECOND_EAST:
						PacmanTexture = Pacman.LoadSprites(GameRenderer, Wall.w, Wall.h, Pacman.Loc[SECOND_EAST]);
						break;
					case FIRST_NORTH:
						PacmanTexture = Pacman.LoadSprites(GameRenderer, Wall.w, Wall.h, Pacman.Loc[FIRST_NORTH]);
					case SECOND_NORTH:
						PacmanTexture = Pacman.LoadSprites(GameRenderer, Wall.w, Wall.h, Pacman.Loc[SECOND_NORTH]);
						break;
					case FIRST_WEST:
						PacmanTexture = Pacman.LoadSprites(GameRenderer, Wall.w, Wall.h, Pacman.Loc[FIRST_WEST]);
					case SECOND_WEST:
						PacmanTexture = Pacman.LoadSprites(GameRenderer, Wall.w, Wall.h, Pacman.Loc[SECOND_WEST]);
						break;
				}
				PacmanRect = { Wall.x,Wall.y,CellSize - 5,CellSize - 5 };
				SDL_RenderCopy(GameRenderer, PacmanTexture, nullptr, &PacmanRect);				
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

	return RUN_SUCCESS;
}

int Renderer::load_icon(const std::string path)
{
	SDL_Surface* IconSurface = NULL;
	IconSurface = IMG_Load(path.c_str());

	if (!IconSurface) {
		SDL_Log("Failed to load IconSurface.\n Exited with code : %s\n", IMG_GetError());
		return RUN_FAILURE;
	}

	SDL_SetWindowIcon(this->GameWindow, IconSurface);
	SDL_FreeSurface(IconSurface);
	return RUN_SUCCESS;
}

int Renderer::load_image(const std::string path, int x, int y, int w, int h)
{
	SDL_Surface* ImgSurface = IMG_Load(path.c_str());

	if (ImgSurface == nullptr) {
		SDL_Log("Failed to load ImgSurface.\n Exited with code: %s\n", IMG_GetError());
		return RUN_FAILURE;
	}

	SDL_Texture* ImgTexture = SDL_CreateTextureFromSurface(this->GameRenderer, ImgSurface);

	if (ImgTexture == nullptr) {
		SDL_Log("Failed to create image texture.\n Exited with code: %s\n", SDL_GetError());
		return RUN_FAILURE;
	}

	SDL_Rect DestRect = { x,y,w,h };
	SDL_RenderCopy(this->GameRenderer, ImgTexture, NULL, &DestRect);
	SDL_DestroyTexture(ImgTexture);

	return RUN_SUCCESS;
}

int Renderer::render_game()
{
	if (draw_board(Pacman.SpriteNum) == RUN_FAILURE) {
		SDL_DestroyRenderer(GameRenderer);
		SDL_DestroyWindow(GameWindow);
		SDL_Quit();
		return RUN_FAILURE;
	}
	if (check_wall())
		Pacman.SpriteNum = Pacman.handle_pacman_movement(One, Pacman.SpriteNum, DeltaTime);
	handle_game_events();

	return RUN_SUCCESS;
}

bool Renderer::render_intro(int start_x, int start_y, int target_x, int target_y)
{
	if (start_x >= target_x) {
		return true;
	}
	if (load_image("C:\\dev\\pacman\\resources\\sprites\\Picture1b.PNG", start_x, start_y, this->width, this->height) == RUN_FAILURE) {
		return true;
	}
		return false;
}

bool Renderer::is_over_mouse(SDL_Rect obj, int x_mouse, int y_mouse)
{
	return (x_mouse > obj.x && x_mouse < obj.x + obj.w && y_mouse > obj.y && y_mouse < obj.y + obj.h);
}

SDL_Rect Renderer::pressible_text(const std::string message, int x_pos, int y_pos, int wi, int hei)
{
	TTF_Font* Font = TTF_OpenFont("C:\\dev\\pacman\\resources\\sprites\\fonts\\VpPixel.ttf", 18);

	if (!Font) {
		SDL_Log("Failed to copy font.\n Exited with code: %s\n", TTF_GetError());
		return SDL_Rect(); // or return {0,0,0,0}
	}

	SDL_Color Color = {0,252,180,255};
	SDL_Surface* TextSurface = TTF_RenderText_Solid(Font, message.c_str(), Color);

	if (TextSurface == nullptr) {
		SDL_Log("Failed to load TextSurface.\n Exited with code : %s\n", TTF_GetError());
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

void Renderer::update(SDL_Rect& rect,const int RectSpeed)
{
	CurrentFrameTime = SDL_GetTicks64();
	DeltaTime = (CurrentFrameTime - PreviousFrameTime) / 1000.0f;

	rect.x += static_cast<int>(RectSpeed * DeltaTime);
	rect.y += static_cast<int>(RectSpeed * DeltaTime);

	if (rect.x < 0) rect.x = 0;
	if (rect.y < 0) rect.y = 0;
	if (rect.x > width - rect.w)
		rect.x = width - rect.w;
	if (rect.y > height - rect.h)
		rect.y > height - rect.h;

	PreviousFrameTime = CurrentFrameTime;

	return NOTHING;
}

void Renderer::draw_circle(int PosX, int PosY, int Radius)
{
	int x = 0;
	int y = Radius;
	int decision = 1 - Radius;

	while (x <= y) {
		SDL_RenderDrawPoint(GameRenderer, PosX + x, PosY + y);
		SDL_RenderDrawPoint(GameRenderer, PosX - x, PosY + y);
		SDL_RenderDrawPoint(GameRenderer, PosX + x, PosY - y);
		SDL_RenderDrawPoint(GameRenderer, PosX - x, PosY - y);
		SDL_RenderDrawPoint(GameRenderer, PosX + y, PosY + x);
		SDL_RenderDrawPoint(GameRenderer, PosX - y, PosY + x);
		SDL_RenderDrawPoint(GameRenderer, PosX + y, PosY - x);
		SDL_RenderDrawPoint(GameRenderer, PosX - y, PosY - x);

		x++;

		if (decision < 0)
			decision += 2 * x + 1;
		else
			decision += 2 * (x - y) + 1;
	}

	return NOTHING;
}

bool Renderer::check_wall()
{
	int PacmanY = Pacman.get_pacman_pos(One).first;
	int PacmanX = Pacman.get_pacman_pos(One).second;

	switch (Pacman.Direction) {
		case FIRST_SOUTH:
		case SECOND_SOUTH:
			return PacmanX < One.size() - 1 && One[PacmanY + 1][PacmanX] != WALL;
			break;
		case FIRST_NORTH:
		case SECOND_NORTH:
			return PacmanX < One.size() - 1 && One[PacmanY - 1][PacmanX] != WALL;
			break;
		case FIRST_EAST:
		case SECOND_EAST:
			return PacmanX < One[PacmanY].size() - 1 && One[PacmanY][PacmanX + 1] != WALL;
			break;
		case FIRST_WEST:
		case SECOND_WEST:
			return PacmanX < One[PacmanY].size() - 1 && One[PacmanY][PacmanX - 1] != WALL;
			break;
	}

	return false;
}


Renderer::~Renderer()
{
	SDL_DestroyRenderer(GameRenderer);
	SDL_DestroyTexture(GameTexture);
	SDL_DestroyWindow(GameWindow);
	SDL_Quit();
}