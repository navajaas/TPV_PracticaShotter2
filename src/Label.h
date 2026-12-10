#ifndef LABEL_H
#define LABEL_H

#include "vector2D.h"
#include "GameObject.h"
#include <string>
#include "Font.h"

class Texture;
class GameState;

class Label : public GameObject
{
protected:
	Font* font;
	Point2D<float> position;
	std::string text;
	Texture* texture = nullptr;

public:
	Label(GameState* state, Font* f, Point2D<float> pos, std::string t);
	~Label();

	virtual bool update(float delta) override { return true; }
	virtual void render() const override;
	void changeText(std::string newText);
};

#endif // LABEL_H

