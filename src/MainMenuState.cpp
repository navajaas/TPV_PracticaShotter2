#include "MainMenuState.h"
#include "game.h"
#include "texture.h"
#include "Button.h"
#include "PlayState.h"
#include"fileDialog.h"
#include <iostream>

MainMenuState::MainMenuState(Game* game)
	: GameState(game)
{
	FileDialog* fileDialog = new FileDialog(this);
	fileDialog->addFilter("Archivos de guardado", "txt");
	addGameObject(fileDialog);
	Button* newGameButton = new Button(this, game->getFont(), Point2D<float>(250, 200), "Nueva partida");
	newGameButton->connect([game]() { 
		game->resetScore();
		game->replaceState(new PlayState(game));
	});

	Button* loadGameButton = new Button(this, game->getFont(), Point2D<float>(250, 300), "Cargar partida");
	loadGameButton->connect([game, fileDialog]() {
		fileDialog->openFile([game](std::string filename) {
			game->replaceState(new PlayState(game, filename));
		});
	});

	Button* exitButton = new Button(this, game->getFont(), Point2D<float>(300, 400), "Salir");
	exitButton->connect([game]() { game->quit(); });

	addGameObject(newGameButton);
	addGameObject(loadGameButton);
	addGameObject(exitButton);

}

void MainMenuState::render() const
{

	game->getTexture(Game::MAINMENU_BACKGROUND)->render();
	GameState::render();

}

