#include "Player.cpp"
#include "VisualsHandler.cpp"
#include "MapHandler.cpp"

struct Game {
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

	
public:
	Game() {


		GameLoop();
	}
};