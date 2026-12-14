#include "PlayState.h"
#include "rectangle.h"
#include "GameObject.h"
#include "SceneObject.h"
#include "Bow.h"
#include "Balloon.h"
#include "Butterfly.h"
#include "game.h"
#include "GameError.h"
#include "PauseState.h"
#include "EndState.h"
#include "InfoBar.h"	
#include <fstream>
#include <sstream>
#include <iterator>

constexpr const char* LEVEL_ROOT = "../assets/levels/";
constexpr float BALLOON_SIZE = 60.0f;
constexpr float BOW_SIZE = 64.0f;
constexpr float BUTTERFLY_WIDTH = 64.0f;
constexpr float BUTTERFLY_HEIGHT = 44.0f;
const Point2D<float> LEVEL_OFFSET(425, 20);

PlayState::PlayState(Game* game) : GameState(game)
{
	loadMap(std::string(LEVEL_ROOT) + "1.txt");
}
PlayState::PlayState(Game* game, const std::string& saveFilename) : GameState(game)
{
	loadGame(saveFilename);
}

PlayState::~PlayState()
{
	clearGameObjects();
}

void PlayState::update(float delta)
{
	if (gameWon || gameLost) return;

	GameState::update(delta);

	if (checkLevelProgress()) {
		changeLevel();
	}

	if (pendingLevelUp) {
		pendingLevelUp = false;
		changeLevel();
	}

	spawnTimer += delta;

	if (spawnTimer >= spawnInterval)
	{
		spawnBalloon();
		spawnTimer = 0.0f;
	}

	if (_arrows <= 0 && !hasActiveArrows())
	{
		gameLost = true;
	}

	if (gameWon) {
		game->replaceState(new EndState(game, true, currentLevel, game->getScore()));
	}

	if (gameLost) {
		game->replaceState(new EndState(game, false, currentLevel, game->getScore()));
	}
}

void PlayState::render() const
{
	SDL_SetRenderDrawColor(game->getRenderer(), r, g, b, 255);
	SDL_RenderClear(game->getRenderer());
	GameState::render();
}

void PlayState::onButterflyKilled() {
	aliveButterflies--;
	if (aliveButterflies <= 0) {
		gameLost = true;
	}
}

void PlayState::updateArrows() {
	if (_arrows > 0) {
		_arrows--;
		infoBar->updateArrows(_arrows);
	}

}

void PlayState::addExtraArrows(int count) {
	_arrows += count;
	activeArrows++;
	infoBar->updateArrows(_arrows);
}

void PlayState::onArrowRemoved()
{
	activeArrows--;
}

bool PlayState::hasActiveArrows() const
{
	for (const SceneObject* obj : sceneObjects) {
		if (obj->getType() == "ARROW") {
			return true;
		}
	}
	return false;
}
void PlayState::changeLevel()
{
	const int nextLevel = currentLevel + 1;

	const std::string nextFile =
		std::string(LEVEL_ROOT) +
		std::to_string(nextLevel) + ".txt";

	std::ifstream file(nextFile);

	if (!file.is_open()) {
		gameWon = true;
		return;
	}

	file.close();

	currentLevel = nextLevel;
	score = 0;
	spawnTimer = 0.0f;
	pendingLevelUp = false;

	clearGameObjects();

	aliveButterflies = 0;

	loadMap(nextFile);
}

bool PlayState::checkLevelProgress() const
{
	return score >= targetScore;
}

void PlayState::addScore(int points, int numBalloons)
{
	if (gameWon || gameLost)
		return;

	if (numBalloons <= 1) {
		score += points;
		game->addScore(points);
	}
	else {
		score += points * numBalloons;
		game->addScore(points * numBalloons);
	}
	pointsLabel->changeText("Points: " + std::to_string(score) + " / " + std::to_string(targetScore));
}

void PlayState::addObject(SceneObject* obj)
{
	sceneObjects.push_back(obj);

	auto it = std::prev(sceneObjects.end());

	obj->setListIterator(it);

	GameState::addGameObject(obj);
}

void PlayState::removeObject(std::list<SceneObject*>::iterator it)
{
	sceneObjects.erase(it);
}

void PlayState::loadGame(const std::string& filename)
{
	std::ifstream file(filename);

	if (!file.is_open())
		throw FileNotFoundError(filename);

	int lineNumber = 1;

	std::string header;
	int version;

	if (!(file >> header >> version) ||
		header != "GAME" || version != 1)
	{
		throw FileFormatError(filename, lineNumber,
			"Cabecera o version incorrecta");
	}

	int savedLevel;
	int savedScore;
	bool savedGameWon;
	int savedArrows;
	int newR, newG, newB;
	size_t numObjects;

	lineNumber++;

	if (!(file >> savedLevel >> newR >> newG >> newB >> savedScore
		>> savedGameWon >> savedArrows >>numObjects))
	{
		throw FileFormatError(filename, lineNumber,
			"Datos generales incorrectos");
	}

	if (savedLevel < 1 || numObjects > 10000)
		throw FileFormatError(filename, lineNumber,
			"Datos de partida no validos");

	currentLevel = savedLevel;

	std::string levelFile =
		std::string(LEVEL_ROOT) +
		std::to_string(currentLevel) + ".txt";

	loadMap(levelFile);

	clearGameObjects();

	aliveButterflies = 0;

	std::vector<SceneObject*> loadedObjects;

	try
	{
		for (size_t i = 0; i < numObjects; ++i)
		{
			lineNumber++;

			std::string type;

			if (!(file >> type))
				throw FileFormatError(filename, lineNumber,
					"Falta el tipo de objeto");

			SceneObject* obj = nullptr;

			if (type == "BOW")
			{
				Bow* bow = new Bow(
					this,
					Rectangle(),
					game->getTexture(Game::BOW)
				);

				obj = bow;
			}
			else if (type == "BALLOON")
			{
				obj = new Balloon(
					this,
					Rectangle(),
					game->getTexture(Game::BALLOON),
					Vector2D<float>(),
					0
				);
			}
			else if (type == "BUTTERFLY")
			{
				obj = new Butterfly(
					this,
					Rectangle(),
					game->getTexture(Game::MARIPOSA),
					Vector2D<float>()
				);
				aliveButterflies++;
			}
			else if (type == "ARROW")
			{
				obj = new Arrow(
					this,
					Rectangle(),
					game->getTexture(Game::ARROW)
				);
			}
			else
			{
				throw FileFormatError(filename, lineNumber,
					"Tipo de objeto desconocido: " + type);
			}

			try
			{
				obj->load(file, lineNumber);
				loadedObjects.push_back(obj);
			}
			catch (...)
			{
				delete obj;
				throw;
			}
		}
	}
	catch (...)
	{
		for (SceneObject* obj : loadedObjects)
		{
			addObject(obj);
		}

		throw;
	}

	file >> std::ws;
	if (!file.eof())
	{
		for (SceneObject* obj : loadedObjects)
			delete obj;

		throw FileFormatError(filename, lineNumber,
			"Hay datos adicionales al final del archivo");
	}

	for (SceneObject* obj : sceneObjects) {
		delete obj;
	}
	sceneObjects.clear();

	for (auto it = loadedObjects.begin(); it != loadedObjects.end(); ++it) {
		addObject(*it);
	}

	score = savedScore;
	game->setScore(savedScore);
	gameWon = savedGameWon;
	_arrows = savedArrows;
	activeArrows = savedArrows;

	r = newR;
	g = newG;
	b = newB;

	infoBar = new InfoBar(this, Rectangle({ 25,25 }, 50, 20), _arrows, game->getTexture(Game::ARROW));
	pointsLabel = new Label(this, game->getFont(), LEVEL_OFFSET, "Points: " + std::to_string(score) + " / " + std::to_string(targetScore));
	addGameObject(infoBar);
	addGameObject(pointsLabel);
}


void PlayState::saveGame(const std::string& filename) const
{
	std::string finalName = filename;
	if (finalName.size() < 4 || (finalName.substr(finalName.size() - 4) != ".txt" &&
		finalName.substr(finalName.size() - 4) != ".TXT")) {
		finalName += ".txt";
	}
	std::ofstream file(finalName);

	if (!file)
		throw FileNotFoundError(finalName);

	file << "GAME 1\n";

	file << currentLevel << ' '
		<< r << ' ' << g << ' ' << b << ' '
		<< score << ' '
		<< gameWon << ' '
		<< _arrows << ' '
		<< sceneObjects.size() << '\n';

	for (SceneObject* obj : sceneObjects)
	{
		file << obj->getType() << ' ';
		obj->save(file);
		file << '\n';
	}
	std::cout << "Partida guardada" << std::endl;
}


void PlayState::spawnButterflyes(int cantidad) {

	aliveButterflies = cantidad;
	for (int i = 0; i < cantidad; i++) {
		int minX = 10;
		int maxX = Game::WINDOW_WIDTH - BUTTERFLY_WIDTH;

		int minY = 10;
		int maxY = Game::WINDOW_HEIGHT - BUTTERFLY_HEIGHT;

		std::uniform_int_distribution<int> xDistribution(minX, maxX);
		std::uniform_int_distribution<int> yDistribution(minY, maxY);

		float randomX = xDistribution(randomGenerator);
		float randomY = yDistribution(randomGenerator);

		float randomSpeedY = std::uniform_real_distribution<float>(50.0f, 150.0f)(randomGenerator);
		float randomSpeedX = std::uniform_real_distribution<float>(50.0f, 150.0f)(randomGenerator);

		addObject(new Butterfly(this, { { randomX, randomY }, BUTTERFLY_WIDTH, BUTTERFLY_HEIGHT }, game->getTexture(Game::MARIPOSA),
			{ randomSpeedX,randomSpeedY })
		);
	}

}

bool PlayState::checkCollision(const Rectangle& rect)
{
	balloonWasHit = false;
	for (SceneObject* o : sceneObjects)
	{
		if (o->hit(rect)) {
			return balloonWasHit; 
		}
	}
	return false;
}


void PlayState::loadMap(const std::string& filename)
{
	std::ifstream file(filename);

	if (!file.is_open())
		throw FileNotFoundError(filename);

	Point2D position(50.0f, 200.0f);
	addObject(new Bow(this, Rectangle(position, BOW_SIZE, BOW_SIZE), game->getTexture(Game::BOW)));

	// Valores por defecto para cualquier nivel
	int newArrows = -1;
	int newTargetScore = 10;
	float newSpawnInterval = 1.5f;
	int newBalloonPoints = 1;
	float newBalloonSpeed = 100.0f;
	aliveButterflies = 0;

	std::string line;
	int lineNumber = 0;

	while (std::getline(file, line))
	{
		lineNumber++;

		if (line.empty() || line[0] == '#')
			continue;

		std::istringstream iss(line);
		std::string key;

		if (!(iss >> key))
			continue;

		if (key == "arrows")
		{
			if (!(iss >> newArrows) || newArrows < 0)
				throw FileFormatError(filename, lineNumber,
					"Error leyendo la cantidad de flechas");
		}
		else if (key == "baldelay")
		{
			int milliseconds;

			if (!(iss >> milliseconds) || milliseconds <= 0)
				throw FileFormatError(filename, lineNumber,
					"Error leyendo el intervalo de spawn");

			newSpawnInterval = milliseconds / 1000.0f;
		}
		else if (key == "goal")
		{
			if (!(iss >> newTargetScore) || newTargetScore <= 0)
				throw FileFormatError(filename, lineNumber,
					"Error leyendo la puntuacion objetivo");
		}
		else if (key == "balpoints")
		{
			if (!(iss >> newBalloonPoints) || newBalloonPoints <= 0)
				throw FileFormatError(filename, lineNumber,
					"Error leyendo los puntos de cada globo");

		}
		else if (key == "balspeed")
		{
			if (!(iss >> newBalloonSpeed) || newBalloonSpeed <= 0)
				throw FileFormatError(filename, lineNumber,
					"Error leyendo la velocidad de los globos");
		}
		else if (key == "butterflies")
		{
			int numButterflies;

			if (!(iss >> numButterflies) || numButterflies < 0)
				throw FileFormatError(filename, lineNumber,
					"Error leyendo la cantidad de mariposas");

			spawnButterflyes(numButterflies);
		}
		else if (key == "bgcolor")
		{
			if (!(iss >> r >> g >> b) ||
				r < 0 || r > 255 ||
				g < 0 || g > 255 ||
				b < 0 || b > 255)
			{
				throw FileFormatError(filename, lineNumber,
					"Error leyendo el color de fondo");
			}
		}
	}

	if (newArrows < 0)
		throw FileFormatError(filename, lineNumber,
			"El nivel no especifica una cantidad valida de flechas");

	_arrows = newArrows;
	activeArrows = newArrows;
	targetScore = newTargetScore;
	spawnInterval = newSpawnInterval;
	balloonPoints = newBalloonPoints;
	balloonSpeed = newBalloonSpeed;
	infoBar = new InfoBar(this, Rectangle({ 25,25 }, 50, 20), _arrows, game->getTexture(Game::ARROW));
	pointsLabel = new Label(this,game->getFont(), LEVEL_OFFSET, "Points: " + std::to_string(score) + " / " + std::to_string(targetScore));
	addGameObject(infoBar);
	addGameObject(pointsLabel);
}


void PlayState::spawnBalloon()
{
	int minX = Game::WINDOW_WIDTH / 2;
	int maxX = Game::WINDOW_WIDTH - BALLOON_SIZE;

	std::uniform_int_distribution<int> xDistribution(minX, maxX);
	float randomX = xDistribution(randomGenerator);
	float startY = Game::WINDOW_HEIGHT;

	int numColors = game->getTexture(Game::BALLOON)->getNumRows();

	int randomColorIndex = std::uniform_int_distribution<int>(0, numColors - 1)(randomGenerator);

	Balloon* b = new Balloon(this, { { randomX, startY }, BALLOON_SIZE, BALLOON_SIZE }, game->getTexture(Game::BALLOON),
		{ 0,-balloonSpeed*500 }, randomColorIndex);
	addObject(b);
	b->setPoints(balloonPoints);
}

void PlayState::handleEvent(const SDL_Event& event)
{ 
	GameState::handleEvent(event);
	if (event.type == SDL_EVENT_KEY_DOWN) {
		if (event.key.key == SDLK_ESCAPE) {
			game->pushState(new PauseState(game, this));
		}
	}
}

