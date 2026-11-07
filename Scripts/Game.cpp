#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <iostream>

#include "Player.cpp"
#include "VisualsHandler.cpp"
#include "MapHandler.cpp"

class Game {
	enum GameState
	{
		Running,
		GameOver,
		Win
	};

private:
	static Game* Instance;
	GameState gameState;

	void GameLoop() {
		while (gameState == Running) {
			system("cls");
			player.Update();
			visualsHandler.Update();
			Sleep(300);
		}
	}

	MapHandler mapHandler;
	Player player;
	VisualsHandler visualsHandler;

	static bool CanWinStatic() {
		return Instance->CanWin();
	}

	bool CanWin() {
		return mapHandler.FullOf(CellState::Snake);
	}

	static void WinGameStatic() {
		Instance->WinGame();
	}

	void WinGame() {
		std::cout << "You won!!!!";
		gameState = Win;
	}

	static void LoseStatic() {

		Instance->LoseGame();
	}

	void LoseGame() {
		std::cout << "You lost";
		gameState = GameOver;
	}


public:
	Game() : mapHandler{}, player(mapHandler, CanWinStatic, WinGameStatic, LoseStatic), visualsHandler(mapHandler) {
		Instance = this;
		GameLoop();
	}
};