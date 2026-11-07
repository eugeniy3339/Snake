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
	GameState gameState;

	void GameLoop() {
		while (gameState == Running) {
			
		}
	}

	MapHandler mapHandler;
	Player player;
	VisualsHandler visualsHandler;

public:
	Game() {
		this->mapHandler = MapHandler{};
		this->player = Player{};
		this->visualsHandler = VisualsHandler{};

		GameLoop();
	}
};