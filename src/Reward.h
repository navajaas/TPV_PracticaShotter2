#ifndef REWARD_H
#define REWARD_H

#include "SceneObject.h"
#include "texture.h"
#include "GameState.h"

class PlayState;

class Reward: public SceneObject
{
public:
	enum Type {
		LEVEL_UP,
		EXTRA_ARROWS
	};

private:
	Type type;
	Vector2D<float> velocity;
	int currentFrame = 0;
	float animationTimer = 0.0f;
	bool hitByArrow = false;
	bool justSpawned = true;
	Rectangle rectGlobo;

public:
	Reward(PlayState* game, Rectangle rect, Texture* tex, Type type);
	
	void render() const override;
	bool update(float) override;

	bool hit(const Rectangle&) override;
	std::string getType() const override { return "REWARD"; }
};

#endif // REWARD_H

