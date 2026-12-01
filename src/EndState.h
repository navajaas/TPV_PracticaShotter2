#ifndef ENDSTATE_H
#define ENDSTATE_H

#include "GameState.h"

class EndState : public GameState
{
private:
	bool gameWon;
	int currentLevel;
	int score;
public:
	EndState(Game* game,bool won,int level,int points);
	//~EndState();
	void render() const override;
	//void update(float delta) override;
	//void handleEvent(const SDL_Event& event) override;

};

#endif // ENDSTATE_H
