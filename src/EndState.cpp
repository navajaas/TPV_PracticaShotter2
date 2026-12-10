#include "EndState.h"
#include "MainMenuState.h"
#include "game.h"
#include "Texture.h"
#include "Button.h"
#include "Label.h"


EndState::EndState(Game* game, bool won, int level, int points)
	: GameState(game), gameWon(won), currentLevel(level), score(points)
{
	Font* font = game->getFont();
	Label* endLabel = new Label(this, font, Point2D<float>(200, 200), won ? "VICTORIA!" : "FIN DE LA PARTIDA");

	font->setFontSize(25);

	Label* levelLabel = new Label(this, font, Point2D<float>(200, 250), "Nivel alcanzado: " + std::to_string(level));
	Label* scoreLabel = new Label(this, font, Point2D<float>(200, 275), "Puntuacion obtenida: " + std::to_string(points));

	font->setFontSize(50);

	Button* mainMenuButton = new Button(this, font, Point2D<float>(250, 325), "Salir al menú");
	mainMenuButton->connect([game]() {game->replaceState(new MainMenuState(game)); });

	Button* exitButton = new Button(this, font, Point2D<float>(250, 375), "Salir");
	exitButton->connect([game]() { game->quit(); });

	addGameObject(endLabel);
	addGameObject(levelLabel);
	addGameObject(scoreLabel);
	addGameObject(mainMenuButton);
	addGameObject(exitButton);
}

void EndState::render() const
{
	game->getTexture(Game::MAINMENU_BACKGROUND)->render();
	GameState::render();

}
