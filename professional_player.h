#ifndef professional_player_h
#define professional_player_h

#include "player.h"

class ProfessionalPlayer : public Player
{
	float baseWage;

	public:
		ProfessionalPlayer(const std::string& name, float baseWage);
		float goalsAverage() const;
		float wage();
};
#endif