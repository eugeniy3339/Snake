#include <cstdlib>
#include <ctime>
#include <iostream>
#include <map>
#include <utility>
#include <vector>

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

const int WIDTH = 20;
const int HEIGHT = 20;

bool gameOver = false;

enum CellState {
	Empty,
	Snake,
	Food
};

struct Updatable {
	virtual ~Updatable() = default;
	virtual void Update() = 0;
};

struct Game {
private:
	CellState cells[HEIGHT][WIDTH]{};

public:
	bool CanWin() const {
		for (int y = 0; y < HEIGHT; ++y) {
			for (int x = 0; x < WIDTH; ++x) {
				if (cells[y][x] != Snake)
					return false;
			}
		}
		return true;
	}

	CellState& GetCellState(const std::pair<int, int>& position) {
		return GetCellState(position.first, position.second);
	}

	CellState& GetCellState(int x, int y) {
		return cells[y][x];
	}

	void SetCellState(const std::pair<int, int>& position, CellState state) {
		SetCellState(position.first, position.second, state);
	}

	void SetCellState(int x, int y, CellState state) {
		cells[y][x] = state;
	}

	bool SpawnNewFoodIfCanTo() {
		auto emptyCells = GetCellsOfType(Empty);
		if (emptyCells.empty())
			return false;

		const auto& position = emptyCells[static_cast<std::size_t>(std::rand()) % emptyCells.size()];
		SetCellState(position, Food);
		return true;
	}

	std::vector<std::pair<int, int>> GetCellsOfType(CellState state) const {
		std::vector<std::pair<int, int>> positions;
		for (int y = 0; y < HEIGHT; ++y) {
			for (int x = 0; x < WIDTH; ++x) {
				if (cells[y][x] == state)
					positions.emplace_back(x, y);
			}
		}
		return positions;
	}
};

struct Player : public Updatable {
	struct InputsHandler {
		std::pair<bool, int> GetInputs() const {
			if (GetAsyncKeyState('W') & 0x8000) return { false, 1 };
			if (GetAsyncKeyState('S') & 0x8000) return { false, -1 };
			if (GetAsyncKeyState('A') & 0x8000) return { true, -1 };
			if (GetAsyncKeyState('D') & 0x8000) return { true, 1 };
			return { false, 0 };
		}
	};

private:
	Game& game;
	// Positions are stored by value, from tail (front) to head (back).
	std::vector<std::pair<int, int>> snakeCells;
	std::pair<int, int> curPos{ 0, 0 };
	InputsHandler inputsHandler;
	std::pair<bool, int> lastInputs{ false, 1 };

	std::pair<int, int> GetNextPosition(const std::pair<bool, int>& direction) const {
		auto next = curPos;
		if (direction.first)
			next.first += direction.second;
		else
			next.second -= direction.second;

		if (next.first >= WIDTH) next.first = 0;
		if (next.first < 0) next.first = WIDTH - 1;
		if (next.second >= HEIGHT) next.second = 0;
		if (next.second < 0) next.second = HEIGHT - 1;
		return next;
	}

public:
	explicit Player(Game& game) : game(game) {
		snakeCells.push_back(curPos);
		game.SetCellState(curPos, Snake);
	}

	void Update() override {
		if (gameOver)
			return;

		const auto requestedDirection = inputsHandler.GetInputs();
		if (requestedDirection.second != 0)
			lastInputs = requestedDirection;

		const auto nextPos = GetNextPosition(lastInputs);
		const CellState nextState = game.GetCellState(nextPos);
		const bool growing = nextState == Food;

		// The tail moves away on a normal step, so entering its current cell is safe.
		const auto& tail = snakeCells.front();
		const bool movingIntoVacatingTail = !growing && nextPos == tail;
		if (nextState == Snake && !movingIntoVacatingTail) {
			gameOver = true;
			std::cout << (game.CanWin() ? "You win!\n" : "Game over!\n");
			return;
		}

		if (!growing) {
			game.SetCellState(snakeCells.front(), Empty);
			snakeCells.erase(snakeCells.begin());
		}

		curPos = nextPos;
		snakeCells.push_back(curPos);
		game.SetCellState(curPos, Snake);

		if (growing && !game.SpawnNewFoodIfCanTo()) {
			gameOver = true;
			std::cout << "You win!\n";
		}
	}
};

struct VisualsHandler : public Updatable {
private:
	const std::map<CellState, char> chars{
		{ Snake, '|' },
		{ Food, '-' },
		{ Empty, '.' }
	};
	Game& game;

public:
	explicit VisualsHandler(Game& game) : game(game) {}

	void Update() override {
		for (int y = 0; y < HEIGHT; ++y) {
			for (int x = 0; x < WIDTH; ++x)
				std::cout << chars.at(game.GetCellState(x, y));
			std::cout << '\n';
		}
	}
};

int main() {
	if (HEIGHT <= 0 || WIDTH <= 0) {
		std::cerr << "HEIGHT OR WIDTH must be greater than zero.\n";
		return 1;
	}

	std::srand(static_cast<unsigned int>(std::time(nullptr)));
	Game game{};
	Player player(game);
	VisualsHandler visualsHandler(game);
	game.SpawnNewFoodIfCanTo();

	while (true) {
		if (!gameOver)
		{
			system("cls");
			player.Update();
			visualsHandler.Update();
		}
		Sleep(300);
	}
}
