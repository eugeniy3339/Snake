enum CellState {
	Snake,
	Food,
	Empty
};

class MapHandler
{
	static const int WIDTH = 20;
	static const int HEIGHT = 20;

private:
	CellState cells[HEIGHT][WIDTH];

public:
	static int GetWidth() {
		return WIDTH;
	}
	static int GetHeight() {
		return HEIGHT;
	}

	CellState GetCellState(int x, int y) {
		return cells[y][x];
	}

	void SetCellState(int x, int y, CellState cellState) {
		cells[y][x] = cellState;
	}

	bool FullOf(CellState cellState) {
		for (int y = 0; y < HEIGHT; y++)
		{
			for (int x = 0; x < WIDTH; x++)
			{
				if (cells[y][x] != cellState)
					return false;
			}
		}

		return true;
	}
};