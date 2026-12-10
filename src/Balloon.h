#ifndef BALLOON_H
#define BALLOON_H

#include "vector2D.h"
#include "rectangle.h"
#include "texture.h"
#include "MobileObject.h"

class PlayState;

class Balloon : public MobileObject
{
private:
	int color;
	int points;

	bool exploding = false;
	int explosionFrame = 0;

public:
	Balloon(PlayState*,Rectangle, Texture*, Vector2D<float>, int);
	
	void render() const override;
	bool update(float delta) override;

	bool hit(const Rectangle& rect) override;

	void setPoints(int p) { points = p; }

	void save(std::ostream& os) const override;
	void load(std::istream& is, int line) override;

	std::string getType() const override { return "BALLOON"; }

};
#endif // BALLOON_H
