#include <cstring>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

const size_t MAX_DIM = 100;
const char FILL_CHAR = '.';
const char START_CHAR = 'O';
const char WALL_CHAR = '#';

void PrintMatrix(const std::vector<std::string>& matrix, std::ostream& out);
void FloodFill(std::vector<std::string>& matrix, int startR, int startC);
bool ProcessMatrix(std::istream& in, std::ostream& out);
void PrintHelp();
// наименование

struct Point
{
	int r, c;
};

int main(int argc, char* argv[])
{
	if (argc == 2 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0))
	{
		PrintHelp();
		return 0;
	}

	if (argc == 1)
	{
		if (!ProcessMatrix(std::cin, std::cout))
		{
			std::cout << "ERROR\n";
		}
		return 0;
	}

	if (argc == 3)
	{
		std::ifstream inFile(argv[1]);
		std::ofstream outFile(argv[2]);
		if (!inFile || !outFile)
		{
			std::cout << "ERROR\n";
			return 1;
		}
		if (!ProcessMatrix(inFile, outFile))
		{
			std::cout << "ERROR\n";
			return 1;
		}
		return 0;
	}

	std::cout << "ERROR\n";
	PrintHelp();
	return 1;
}

void PrintHelp()
{
	std::cout << "Usage: fill.exe [options]\n";
	std::cout << "  fill.exe                    - Read matrix from stdin, write to stdout\n";
	std::cout << "  fill.exe <input> <output>   - Read from input file, write to output file\n";
	std::cout << "  fill.exe -h | --help        - Show this help message\n";
	std::cout << "\nDescription:\n";
	std::cout << "  Performs flood fill on a text matrix.\n";
	std::cout << "  '" << START_CHAR << "' - Starting point for flood fill.\n";
	std::cout << "  '" << FILL_CHAR << "' - Character used for filling.\n";
	std::cout << "  Max image size: 100x100.\n";
}

void PrintMatrix(const std::vector<std::string>& matrix, std::ostream& out)
{
	for (const std::string& str : matrix)
	{
		out << str << '\n';
		// std::endl - что такое
	}
	out << std::endl;
}

bool ProcessMatrix(std::istream& in, std::ostream& out)
{
	std::vector<std::string> matrix;
	std::vector<Point> starts;
	std::string str;

	while (std::getline(in, str))
	{
		if (matrix.size() >= MAX_DIM)
			break;
		if (str.length() > MAX_DIM)
			str = str.substr(0, MAX_DIM);
		for (int c = 0; c < static_cast<int>(str.length()); ++c)
		{
			if (str[c] == START_CHAR)
			{
				starts.push_back({ static_cast<int>(matrix.size()), c });
			}
		}
		matrix.push_back(str);
	}

	if (matrix.empty())
	{
		PrintMatrix(matrix, out);
		return true;
	}

	for (const auto& point : starts)
	{
		FloodFill(matrix, point.r, point.c);
	}

	PrintMatrix(matrix, out);

	return true;
}

void FloodFill(std::vector<std::string>& matrix, int startR, int startC)
{
	if (matrix.empty())
		return;
	// size_t - почему используется
	size_t rows = matrix.size();

	if (startR < 0 || startR >= static_cast<int>(rows) || startC < 0)
		return;
	if (startC >= static_cast<int>(matrix[startR].size()))
		return;

	std::queue<Point> q;
	std::vector<std::vector<bool>> visited(rows, std::vector<bool>(MAX_DIM, false));

	visited[startR][startC] = true;
	q.push({ startR, startC });

	int dr[4] = { -1, 1, 0, 0 };
	int dc[4] = { 0, 0, -1, 1 };

	while (!q.empty())
	{
		Point current = q.front();
		q.pop();

		if (matrix[current.r][current.c] != START_CHAR)
		{
			matrix[current.r][current.c] = FILL_CHAR;
		}

		for (int i = 0; i < 4; ++i)
		{
			int nr = current.r + dr[i];
			int nc = current.c + dc[i];

			if (nr >= 0 && nr < static_cast<int>(rows) && nc >= 0 && nc < static_cast<int>(matrix[nr].size()))
			{
				if (!visited[nr][nc] && matrix[nr][nc] != WALL_CHAR)
				{
					visited[nr][nc] = true;
					q.push({ nr, nc });
				}
			}
		}
	}
}