#include "Bow.h"
#include "Arrow.h"
#include "MobileObject.h"
#include "GameError.h"
#include "GameState.h"
#include "PlayState.h"

constexpr float BOW_SPEED = 200.0f; // Velocidad de movimiento del arco
constexpr float SHOOT_CD = 0.2f; // Tiempo de espera entre disparos

Bow::Bow(PlayState* game, Rectangle rect, Texture* tex)
	: SceneObject(game,rect,tex), arrowArmad(false), timeSinceLastShot(0.0f)
{
	game->addEventHandler(this);
}

void Bow::render() const
{
	if (texture)
	{
		texture->renderFrame(rect.to_sdl(), 0, arrowArmad ? 0 : 1);
	}
}

void Bow::handleEvents(const SDL_Event& event) {
	if (event.type == SDL_EVENT_KEY_DOWN) {
		switch (event.key.key) {
		case SDLK_UP:
			velocity.setY(-1.0f); // Mover hacia arriba
			break;
		case SDLK_DOWN:
			velocity.setY(1.0f); // Mover hacia abajo
			break;
		case SDLK_SPACE:
			if (timeSinceLastShot <= 0.0f) {
				if (!arrowArmad && game->hasArrows()) {
					arrowArmad = true; // Preparar la flecha para disparar
				}
				else {
					shootArrow();
				}
				timeSinceLastShot = SHOOT_CD;
			}
			break;

		case SDLK_LEFT:
			if (timeSinceLastShot <= 0.0f) {
				if (!arrowArmad&& game->hasArrows()) {
					arrowArmad = true; // Preparar la flecha para disparar
				}
				timeSinceLastShot = SHOOT_CD;
			}
			break;
		case SDLK_RIGHT:
			if (arrowArmad && game->hasArrows()) {
				shootArrow();
			}
			break;
		}
	}
	else if (event.type == SDL_EVENT_KEY_UP) {
		switch (event.key.key) {
		case SDLK_UP:
		case SDLK_DOWN:
			velocity.setY(0.0f); // Detener el movimiento vertical
			break;
		}
	}
	
}

bool Bow::update(float delta) {
	if (timeSinceLastShot > 0.0f) {
		timeSinceLastShot -= delta;
	}
	if (velocity.getY() != 0.0f) {
		float nextY = rect.getTopLeftCorner().getY() + velocity.getY() * BOW_SPEED * delta;

		float minY = 0.0f;
		float maxY = Game::WINDOW_HEIGHT - rect.getHeight();

		if (nextY >= minY && nextY <= maxY) {
			rect.move(Vector2D(0.0f, velocity.getY() * BOW_SPEED * delta));
		}
	}
	return true;
}

void Bow::shootArrow() {
	if (arrowArmad) {
		Point2D<> arrowPosition(rect.getTopLeftCorner().getX() + rect.getWidth(), rect.getTopLeftCorner().getY() + rect.getHeight() / 2-10);
		arrow = new Arrow(game, Rectangle(arrowPosition, 60, 15), game->getGame()->getTexture(Game::ARROW)); 
		arrowArmad = false; // Resetear el estado del arco
		game->updateArrows();
		game->addObject(arrow); // Agregar la flecha al juego
	}
}

void Bow::save(std::ostream& os) const
{
	SceneObject::save(os);

	os << velocity.getX() << ' '
		<< velocity.getY() << ' '
		<< arrowArmad << ' '
		<< timeSinceLastShot << ' ';

	if (!os)
		throw GameError("Error al guardar Bow");
}

void Bow::load(std::istream& is, int line)
{
	SceneObject::load(is, line);

	float velocityX, velocityY;

	if (!(is >> velocityX
		>> velocityY
		>> arrowArmad
		>> timeSinceLastShot))
	{
		throw FileFormatError(
			"saved.txt", line,
			"Error al leer los datos de Bow"
		);
	}

	if (timeSinceLastShot < 0)
	{
		throw FileFormatError(
			"saved.txt", line,
			"Tiempo de espera entre disparos negativo en Bow"
		);
	}

	velocity = Vector2D<>(velocityX, velocityY);
	arrow = nullptr;
}

void Bow::removeFromLists()
{
	SceneObject::removeFromLists();

	game->removeEventHandler(this);
}
