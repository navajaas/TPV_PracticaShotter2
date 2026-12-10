#include "Label.h"
#include "Texture.h"
#include "game.h"

Label::Label(GameState* state, Font* f, Point2D<float> pos, std::string t)
	: GameObject(state), font(f), position(pos), text (t)
{
	texture = font->generateTexture(game->getGame()->getRenderer(),
		text, { 255, 255, 255, 255 });
}

Label::~Label()
{
	delete texture;
}



void Label::render() const {

	if (font) {
	
		SDL_FRect rect{ position.getX(),position.getY(), texture->getFrameWidth(), texture->getFrameHeight() };

		texture->render(rect);
	}
}
void Label::changeText(std::string newText) {
	text = newText;
	delete texture;
	texture = font->generateTexture(game->getGame()->getRenderer(),
		text, { 255, 255, 255, 255 });
}
