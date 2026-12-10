#ifndef PLAYSTATE_H
#define PLAYSTATE_H

#include "GameState.h"
#include <vector>
#include <random>
#include <functional>
#include "rectangle.h"
#include "Label.h"
#include <list>

class Bow;
class Balloon;
class Butterfly;
class InfoBar;
class SceneObject;

class PlayState : public GameState
{

private:
	float spawnTimer = 0.0f;
	bool balloonWasHit = false;
	float spawnInterval = 1.5; 

	//gestión de flechas
	int _arrows;
	int activeArrows = 0;

	std::list<SceneObject*> sceneObjects;

	std::mt19937_64 randomGenerator{ std::random_device{}() };

	// Elemento del juego
	InfoBar* infoBar = nullptr;
	Label* pointsLabel;
	int r, g, b;
	int aliveButterflies = 0;

	// Sistema de niveles y puntuación
	int currentLevel = 1;
	int targetScore = 10;  // Puntuación necesaria para pasar de nivel
	int balloonPoints = 1;
	float balloonSpeed = 100.0f; 

	bool gameWon = false;
	bool gameLost = false;
	int score = 0;
	bool pendingLevelUp = false;

public:
	PlayState(Game*);
	PlayState(Game* game, const std::string& saveFilename);//constructor con carga de partida
	~PlayState() override;

	void update(float delta) override;
	void render() const override;

	// Comprueba si hay algún objeto colocado en ese rectángulo
	bool checkCollision(const Rectangle& rect);

	void addObject(SceneObject* obj);
	void removeObject(std::list<SceneObject*>::iterator it);

	void loadMap(const std::string& file);
	
	void addScore(int points, int numBallons = 1);

	void updateArrows();
	void onButterflyKilled();
	void notifyBalloonHit() { balloonWasHit = true; }

	void saveGame(const std::string& filename) const;
	void loadGame(const std::string& filename);
	
	bool hasArrows() const { return _arrows > 0; }
	void addExtraArrows(int count);
	void onArrowRemoved();

	void requestLevelUp() { pendingLevelUp = true; }

private:
	bool checkLevelProgress() const;
	void changeLevel();

	void handleEvent(const SDL_Event& event) override;

	void spawnBalloon();
	void spawnButterflyes(int cantidad);

	bool hasActiveArrows() const;

};

#endif // PLAYSTATE_H
