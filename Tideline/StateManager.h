#pragma once
#include "GameState.h"
#include <memory>
#include <vector>

class StateManager
{
private:
	std::vector<std::unique_ptr<GameState>> states;
	int current_state_index = 0;

public:
	void addState(std::unique_ptr<GameState> new_state);
	void setState(int index);

	int getCurrentStateIndex() const;
	GameState& getCurrentState();
};

