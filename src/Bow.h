#ifndef BOW_H
#define BOW_H

#include "vector2D.h"
#include "rectangle.h"
#include <SDL3/SDL.h>
#include "texture.h"
#include "Arrow.h"
#include "SceneObject.h"
#include "EventHandler.h"

class PlayState;
class Arrow;

class Bow : public SceneObject, public EventHandler
{
private:
	Vector2D<> velocity;

	bool arrowArmad = false;
	float timeSinceLastShot = 0.0f; // Tiempo transcurrido desde el último disparo
	Arrow* arrow = nullptr; // Puntero a la flecha asociada al arco


public:
	Bow(PlayState* game, Rectangle rect, Texture* textura);
	
	void render() const override;
	bool update(float delta) override;

	void handleEvents(const SDL_Event& event) override;
	bool hit(const Rectangle&) override { return false; }

	void save(std::ostream& os) const override;
	void load(std::istream& is, int line) override;

	std::string getType() const override { return "BOW"; }

	void removeFromLists() override;
	
private:
	void shootArrow();

};
#endif // BOW_H
