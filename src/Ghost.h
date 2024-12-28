#pragma once
#include "pacman.cpp"

class Ghost
{
public:
	float GhostSpeed;
	Ghost() : GhostState(Scatter), GhostDirection(FIRST_NORTH), GhostPos{ -1,-1 }, GhostDest{-1,-1},GhostSpeed(90.0f) {

	}
	void set_ghost_state(int State) {
		this->GhostState = State;
	}
	int get_ghost_state() {
		return this->GhostState;
	}
	void set_ghost_pos(int x, int y) {
		this->GhostPos = { x,y };
	}
	std::pair<int, int> get_ghost_pos() {
		return this->GhostPos;
	}
	~Ghost() {
		GhostState = Scatter;
	}
private:
	int GhostState;
	int GhostDirection;
	std::pair<int, int> GhostPos;
	std::pair<int, int> GhostDest;
};

