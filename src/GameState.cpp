#include "GameState.h"
#include "GameObject.h"
#include "game.h"

GameState::~GameState()
{
    for (GameObject* obj : gameObjects) {
        delete obj;
    }
}

void GameState::render() const
{
    for (const GameObject* obj : gameObjects) {
        obj->render();
    }
}

void GameState::update(float delta)
{
    for (auto it = gameObjects.begin();
        it != gameObjects.end();)
    {
        GameObject* obj = *it;

        if (!obj->update(delta))
        {
            obj->removeFromLists();

            it = gameObjects.erase(it);

            delete obj;
        }
        else
        {
            ++it;
        }
    }
}

void GameState::handleEvent(const SDL_Event& event)
{
    for (EventHandler* eh : eventHandlers) {
        eh->handleEvents(event);
    }
}

void GameState::clearGameObjects()
{
    while (!gameObjects.empty())
    {
        GameObject* obj = gameObjects.front();

        obj->removeFromLists();

        gameObjects.pop_front();

        delete obj;
    }
}
