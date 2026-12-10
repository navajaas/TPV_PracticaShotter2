#include "PauseState.h"
#include "MainMenuState.h"
#include "game.h"
#include "Texture.h"
#include "Button.h"
#include "PlayState.h"
#include "fileDialog.h"
#include <iostream>

PauseState::PauseState(Game* game, PlayState* playState)
	: GameState(game), playstate(playState)
{
	FileDialog* fileDialog = new FileDialog(this);
	fileDialog->addFilter("Archivos de guardado", "txt");
	addGameObject(fileDialog);

	Button* resumeButton = new Button(this, game->getFont(), Point2D<float>(250, 200), "Continuar");
	Button* saveButton = new Button(this, game->getFont(), Point2D<float>(250, 280), "Guardar partida");
	Button* cargarButton = new Button(this, game->getFont(), Point2D<float>(250, 360), "Cargar partida");
	Button* mainMenuButton = new Button(this, game->getFont(), Point2D<float>(250, 440), "Salir al menú");

	resumeButton->connect([game]() { game->popState(); });
	saveButton->connect([fileDialog, playState]() {
		fileDialog->saveFile([playState](std::string filename) {
			playState->saveGame(filename);
			});
	});
	mainMenuButton->connect([game]() { game->popState(); 
		game->replaceState(new MainMenuState(game)); 
		
	});

	cargarButton->connect([game, fileDialog]() {
		fileDialog->openFile([game](std::string filename) {
			game->popState();
			game->replaceState(new PlayState(game, filename));
			});
		});

	addGameObject(resumeButton);
	addGameObject(saveButton);
	addGameObject(cargarButton);
	addGameObject(mainMenuButton);
}

void PauseState::render() const
{
	game->getTexture(Game::MAINMENU_BACKGROUND)->render();
	GameState::render();
}

