#include <vector>
#include <utility>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

class Player
{
private:
	std::pair<int, int> curPos;
	std::vector<std::pair<int, int>> snakeCells;

	InputsHandler inputsHandler;
public:
	Player() {
		inputsHandler = InputsHandler();
	}

	void Update() {
		Move(&inputsHandler.ConvertInputs(inputsHandler.GetInputs()));
	}

	void Move(std::pair<int, int>& inputs) {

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