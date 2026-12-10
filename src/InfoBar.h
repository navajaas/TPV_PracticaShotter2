#ifndef INFOBAR_H
#define INFOBAR_H

#include "vector2D.h"
#include "rectangle.h"
#include "game.h"
#include "texture.h"
#include "GameObject.h"
#include "PlayState.h"

class InfoBar : public GameObject {
public: 
	InfoBar(PlayState* game, Rectangle rect, int arrowsLeft, Texture* textura) :
		GameObject(game), rect(rect),arrowsLeft(arrowsLeft), textura (textura)
	{

	}

	void render() const override{
		if (textura) {
			// Ancho del rectángulo base de cada flecha (como esta girada se usa la altura)
			int arrowWidth = rect.getHeight();
			// Espaciado opcional entre flechas (en píxeles)
			int spacing = 10;

			for (int i = 0; i < arrowsLeft; i++) {
				// Calculamos la nueva posición X desplazada para cada flecha
				float newX = rect.getTopLeftCorner().getX() + i * (arrowWidth+ spacing);
				float newY = rect.getTopLeftCorner().getY();

				// Creamos un rectángulo posicionado para la flecha actual
				Rectangle currentRect(Point2D<>(newX, newY), rect.getWidth(), rect.getHeight());
				// Renderizamos la flecha en su nueva posición
				textura->renderFrame(currentRect.to_sdl(), 0, 0,-90.0);
			}
		}
		
	}

	void updateArrows(int arrows) {
		arrowsLeft = arrows;
	}

	bool update(float delta) override {
		return true;
	}

private:
	Rectangle rect;
	int arrowsLeft;
	Texture* textura = nullptr;
};

#endif // INFOBAR_H
