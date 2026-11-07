#include <vector>
#include <utility>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "MapHandler.cpp"

class Player
{
private:
	std::pair<int, int> curPos;
	std::vector<std::pair<int, int>> snakePoses;

	InputsHandler inputsHandler;
	MapHandler& mapHandler;


	bool (*canWinPtr)();
	void (*winGamePtr)();
	void (*loseGamePtr)();
public:
	Player(MapHandler& mapHandler, bool (*canWinPtr)(), void (*winGamePtr)(), void (*loseGamePtr)()) : mapHandler(mapHandler), canWinPtr(canWinPtr), winGamePtr(winGamePtr), loseGamePtr(loseGamePtr) {
		inputsHandler = InputsHandler();
		snakePoses.push_back(curPos);
	}

	void Update() {
		auto inputs = inputsHandler.GetInputs();
		auto convertedInputs = inputsHandler.ConvertInputs(inputs);
		Move(convertedInputs);

		CellState curCellState = mapHandler.GetCellState(curPos.first, curPos.second);
		if (curCellState == Empty)
		{
			if (snakePoses.size() > 0)
			{
				auto lastCell = snakePoses[0];
				mapHandler.SetCellState(lastCell.first, lastCell.second, Empty);
				snakePoses.erase(snakePoses.begin());
			}
		}
		else if (curCellState == Snake)
		{
			if (canWinPtr())
				winGamePtr();
			else
				loseGamePtr();

			return;
		}

		snakePoses.push_back(curPos);
		mapHandler.SetCellState(curPos.first, curPos.second, Snake);
	}

	void Move(std::pair<int, int>& inputs) {
		curPos.first += inputs.first;
		curPos.second += inputs.second;
		LimitPos();
	}

	void LimitPos() {
		int WIDTH = MapHandler::GetWidth();
		if (curPos.first >= WIDTH)
			curPos.first = 0;
		else if (curPos.first < 0)
			curPos.first = WIDTH - 1;
		int HEIGHT = MapHandler::GetHeight();
		if (curPos.second >= HEIGHT)
			curPos.second = 0;
		else if (curPos.second < 0)
			curPos.second = HEIGHT - 1;
	}
};

class InputsHandler
{
public:
	std::pair<bool, int> GetInputs() {
		if (GetAsyncKeyState('W'))
			return { false, 1 };
		if (GetAsyncKeyState('S'))
			return { false, -1 };
		if (GetAsyncKeyState('A'))
			return { true, -1 };
		if (GetAsyncKeyState('D'))
			return { true, 1 };

		return { false, 0 };
	}

	std::pair<int, int> ConvertInputs(std::pair<bool, int>& inputs) {
		if (inputs.first)
			return { inputs.second, 0 };
		else
			return { 0, inputs.second };
	}
};