#include <stdexcept>
#include "player.h"

using namespace std;

Player::Player(const string& name) {
	this->name = name;
	_matches = _goals = 0;
	_match_pending = false;
}

void Player::addMatch() 
{
	if (_matches >= 10)
		throw logic_error("Cannot add more matches. Collect your salary first.");

	_matches++;
	_match_pending = true;
}

size_t Player::matches() const {
	return _matches;
}

size_t Player::addGoals(size_t goals)
{
	if (!_match_pending)
		throw logic_error("You need to add a match first before you can add goals.");

	if (goals < 1 || goals > 13)
		throw out_of_range("Number of goals is out of range.");

	_goals += goals;
	_match_pending = false;
	return goals;
}

size_t Player::goals() const {
	return _goals;
}

bool Player::matchPending() const {
	return _match_pending;
}

void Player::reset() {
	_matches = _goals = 0;
	_match_pending = false;
}