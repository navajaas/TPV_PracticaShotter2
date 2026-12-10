#ifndef SCENEOBJECT_H
#define SCENEOBJECT_H

#include "GameObject.h"
#include "rectangle.h"
#include "vector2D.h"
#include <iostream>
#include <string>
#include <list>

class Texture;
class PlayState;

class SceneObject : public GameObject
{
protected:
    Rectangle rect;
    Texture* texture;
    Point2D<float> pos;
    PlayState* game;

private:
    std::list<SceneObject*>::iterator listIterator;

public:
    SceneObject(PlayState* g, Rectangle r, Texture* tex);

    virtual bool hit(const Rectangle&) = 0;

    virtual void save(std::ostream& os) const;
    virtual void load(std::istream& is, int line);
    virtual std::string getType() const = 0;

    PlayState* getState() const { return game; }

    void setListIterator(std::list<SceneObject*>::iterator it);

    void removeFromLists() override;
};

#endif
