#ifndef ARROW_H
#define ARROW_H

#include "vector2D.h"
#include "rectangle.h"
#include "game.h"
#include "texture.h"
#include "MobileObject.h"

class PlayState;

class Arrow : public MobileObject
{
private:
	Rectangle rectColision;
	int balloonHitCount = 0; // Contador de globos alcanzados por la flecha

public:
	Arrow(PlayState* game, Rectangle rect, Texture* textura);
	
	void render() const override;
	bool update(float delta) override;
	bool hit(const Rectangle&) override { return false; }
	std::string getType() const override { return "ARROW"; }

};
#endif // ARROW_H

