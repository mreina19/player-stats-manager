#include <stdexcept>
#include "professional_player.h"

using namespace std;

ProfessionalPlayer::ProfessionalPlayer(const string& name, float baseWage) : Player(name) 
{
	if (baseWage < 900 || baseWage > 100000)
		throw out_of_range("Invalid base wage.");

	this->baseWage = baseWage;
}

//Returns the Goals/Match average
float ProfessionalPlayer::goalsAverage() const
{
	if (matches() == 0)
		return 0;

	return (float)goals() / matches();
}

//Returns the expected monthly salary and resets the number of goals and games
float ProfessionalPlayer::wage()
{
	float SMensal = baseWage + (goalsAverage() * 20);
	reset();

	return SMensal;
}