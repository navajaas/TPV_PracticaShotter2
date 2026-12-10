#include "Font.h"
#include "GameError.h"

Font::Font(const std::string& filename, int size) { load(filename, size); }

Font::~Font() { 
	freeFont(); 
}

void Font::load(const std::string& filename, int size) {
	font = TTF_OpenFont(filename.c_str(), size);
	if (font == nullptr) throw SDLError();
}

void Font::freeFont() {
	TTF_CloseFont(font);
	font = nullptr;
}

SDL_Surface* Font::generateSurface(const std::string& text, SDL_Color color) const
{
	return TTF_RenderText_Solid(font, text.c_str(), 0, color);
}

Texture* Font::generateTexture(SDL_Renderer* renderer, const std::string& text, SDL_Color color) const
{
	SDL_Surface* surface = generateSurface(text.c_str(), color);
	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_DestroySurface(surface);
	if (texture == nullptr)
		throw SDLError();

	return new Texture(renderer, texture, 1, 1);
}

void Font::setFontSize(int size)
{
	if(font)
		TTF_SetFontSize(font, size);
}
