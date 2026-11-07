#include<iostream>
#include<map>
#include "MapHandler.cpp"

class VisualsHandler
{
private:
	const std::map<CellState, char> chars{
			{ Snake, '|' },
			{ Food, '-' },
			{ Empty, '.' }
	};

	MapHandler& mapHandler;
public:
	VisualsHandler(MapHandler& mapHandler) : mapHandler(mapHandler) {
		
	}

	void Update() {
		int HEIGHT = mapHandler.GetHeight();
		int WIDTH = mapHandler.GetWidth();

		for (int y = 0; y < HEIGHT; y++)
		{
			for (int x = 0; x < WIDTH; x++)
			{
				CellState cellState = mapHandler.GetCellState(x, y);
				if (chars.contains(cellState))
				{
					std::cout << chars.at(cellState);
				}
			}

			std::cout << '\n';
		}
	}
};