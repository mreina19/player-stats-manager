#ifndef player_h
#define player_h

#include <string>

class Player
{
	std::string name;
	size_t _matches, _goals;
	bool _match_pending;

	public:
		Player(const std::string& name);
		void addMatch();
		size_t matches() const;
		size_t addGoals(size_t goals);
		size_t goals() const;
		bool matchPending() const;
		void reset();
};
#endif	