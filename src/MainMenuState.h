#ifndef MAINMENUSTATE_H
#define MAINMENUSTATE_H

#include "GameState.h"

class MainMenuState : public GameState
{
public:
	MainMenuState(Game* game);
	void render() const override;
};

#endif // MAINMENUSTATE_H
