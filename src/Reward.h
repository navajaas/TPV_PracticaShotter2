#ifndef REWARD_H
#define REWARD_H

#include "SceneObject.h"
#include "texture.h"
#include "GameState.h"

class PlayState;

class Reward: public SceneObject
{
public:
	enum Type{
		LEVEL_UP,
		EXTRA_ARROWS
	};
	Reward(PlayState* game, Rectangle rect, Texture* tex, Type type);
	
	void render() const override;
	bool update(float) override;

	bool hit(const Rectangle&) override;
	std::string getType() const override { return "REWARD"; }

private:
	Type type;
	Vector2D<float> velocity;
	int currentFrame = 0;
	float animationTimer = 0.0f;
	int frameDirection = 1;
	bool hitByArrow = false;
	bool justSpawned = true;
	Rectangle rectGlobo;

};

#endif // REWARD_H

