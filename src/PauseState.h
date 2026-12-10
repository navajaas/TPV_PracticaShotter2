#ifndef PAUSESTATE_H
#define PAUSESTATE_H

#include "GameState.h"
#include "PlayState.h"

class PauseState : public GameState
{
public:
	PauseState(Game* game, PlayState* playState);
	void render() const override;

};

#endif // PAUSESTATE_H
