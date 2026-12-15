#include "Arrow.h"
#include "PlayState.h"

constexpr float ARROW_SPEED = 300.0f;

Arrow::Arrow(PlayState* game, Rectangle rect, Texture* textura)
	: MobileObject(game, rect, textura, { ARROW_SPEED , 0 })
{
	objType = "ARROW";
}

void Arrow::render() const
{
	if (texture)
	{
		texture->renderFrame(rect.to_sdl(), 0,0);
	}
}

bool Arrow::update(float delta) {

	if (rect.getTopLeftCorner().getX() > Game::WINDOW_WIDTH)
		return false;

	// Actualiza la posición de la flecha
	rect.move(Vector2D<>(speed*delta));
	rectColision = Rectangle(rect.getTopLeftCorner(), rect.getWidth()-20, rect.getHeight());

	if(game->checkCollision(rectColision))
	{
		balloonHitCount++;
		game->addScore(10, balloonHitCount);
	}

	// Si sale de la pantalla, se elimina
	if (rect.getTopLeftCorner().getX() + rect.getWidth() < 0) {
		game->onArrowRemoved();
		return false;
	}

	return true;
}
