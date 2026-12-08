#include "EndState.h"
#include "MainMenuState.h"
#include "game.h"
#include "Texture.h"
#include "Button.h"


EndState::EndState(Game* game, bool won, int level, int points)
	: GameState(game), gameWon(won), currentLevel(level), score(points)
{
	std::cout << "EndState: " << (gameWon ? "Game Won" : "Game Lost") << std::endl;
	std::cout<< won ? "VICTORIA!" : "FIN DE LA PARTIDA";
	std::cout<< "Nivel alcanzado: " << level << std::endl;
	std::cout<< "Puntuacion obtenida: " << score << std::endl;

	Button* mainMenuButton = new Button(this, game->getFont(), Point2D<float>(250, 300), "Salir al menú");
	mainMenuButton->connect([game]() {game->replaceState(new MainMenuState(game)); });

	Button* exitButton = new Button(this, game->getFont(), Point2D<float>(250, 400), "Salir");
	exitButton->connect([game]() { game->quit(); });
	addGameObject(mainMenuButton);
	addGameObject(exitButton);
}

void EndState::render() const
{
	game->getTexture(Game::MAINMENU_BACKGROUND)->render();
	GameState::render();

}
