#include "Reward.h"
#include "game.h"
#include "PlayState.h"
constexpr float FRAME_DURATION = 0.12f;
constexpr int REWARD_ANIMATION_ROWS = 10;
constexpr int REWARD_ANIMATION_COLUMNS = 8;
constexpr int FALL_SPEED = 50.0f;

constexpr int REWARD_WIDTH = 64;
constexpr float REWARD_HEIGHT = 44.0f;

//frame 10 pils y 8 animacion frames

Reward::Reward(PlayState* game, Rectangle rect, Texture* tex, Type type)
	: SceneObject(game, rect, tex), type(type)
{
	rectGlobo = rect;
}

void Reward::render() const
{
	if (texture)
	{
		int row=0;
		if (type == LEVEL_UP)
		{
			row = 0;
		}
		else if (type == EXTRA_ARROWS)
		{
			row = 1;
		}
		texture->renderFrame(rect.to_sdl(), row, currentFrame);
	}
}

bool Reward::update(float delta) {
	if (justSpawned && rect.getTopLeftCorner().getY() > rectGlobo.getTopLeftCorner().getY()+ REWARD_HEIGHT) {
		justSpawned = false;
		return true;
	}
	if (hitByArrow) return false;

	//actualizacion animacion
	animationTimer += delta;
	while (animationTimer >= FRAME_DURATION) {
		animationTimer -= FRAME_DURATION;
		currentFrame += frameDirection;

		if (currentFrame >= REWARD_ANIMATION_COLUMNS) {

			currentFrame = REWARD_ANIMATION_COLUMNS - 1;
			frameDirection = -1;
		}
		else if (currentFrame < 0) {
			currentFrame = 0;
			frameDirection = 1;
		}
	}
	// Si sale de la pantalla, se elimina
	if (rect.getTopLeftCorner().getY() > Game::WINDOW_HEIGHT) {
		return false;
	}

	rect.move(Vector2D<>(Vector2D<float>(0, FALL_SPEED) * delta));
	return true;
}

bool Reward::hit(const Rectangle& other)
{
	if (justSpawned || hitByArrow) return false;
	if (rect.hasIntersection(other)) {
		hitByArrow = true;
		if (type == LEVEL_UP)
		{
			game->requestLevelUp();
			std::cout << "LEVEL UP!" << std::endl;
		}
		else if (type == EXTRA_ARROWS)
		{
			game->addExtraArrows(5);
			std::cout << "EXTRA ARROWS!" << std::endl;
		}
		return true;
	}
	return false;
}
