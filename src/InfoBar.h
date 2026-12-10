#ifndef INFOBAR_H
#define INFOBAR_H

#include "rectangle.h"
#include "texture.h"
#include "GameObject.h"

class PlayState;

class InfoBar : public GameObject {

private:
	Rectangle rect;
	int arrowsLeft;
	Texture* textura = nullptr;

public: 
	InfoBar(PlayState* game, Rectangle rect, int arrowsLeft, Texture* textura);

	void render() const override;
	bool update(float delta) override { return true; }

	void updateArrows(int arrows) { arrowsLeft = arrows; }
};


#endif // INFOBAR_H
