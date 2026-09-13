#include "StateManager.h"
#include <utility>

void StateManager::addState(std::unique_ptr<GameState> new_state) {
	states.push_back(std::move(new_state));
}

void StateManager::setState(int index) {
	bool valid_index =
		index >= 0 &&
		index < static_cast<int>(states.size());

	if (valid_index) {
		current_state_index = index;
	}
}

int StateManager::getCurrentStateIndex() const {
	return current_state_index;
}

GameState& StateManager::getCurrentState() {
	return *states[current_state_index];
}