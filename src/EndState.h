#ifndef ENDSTATE_H
#define ENDSTATE_H

#include "GameState.h"

class EndState : public GameState
{
public:
	EndState(Game* game,bool won,int level,int points);
	void render() const override;
};

#endif // ENDSTATE_H
