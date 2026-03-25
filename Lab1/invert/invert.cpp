#include <cmath>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
//0.8 1

using Matrix = std::vector<std::vector<float>>;

std::vector<float> readMatrixLine(const std::string& str);
Matrix readMatrix(std::istream& in);
float calculateDeterminant(const Matrix& m);
float calculateMinor(const Matrix& m, int skipRow, int skipCol);
Matrix calculateAdjugate(const Matrix& m);
Matrix invertMatrix(const Matrix& m, float det);
void printMatrix(const Matrix& m);
void processMatrix(std::istream& in);
void printHelp();

const int MATRIX_SIZE = 3;
const float EPSILON = 1e-6f;

int main(int argc, char* argv[])
{
	if (argc == 2 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0))
	{
		printHelp();
		return 0;
	}

	if (argc == 1)
	{
		processMatrix(std::cin);
		return 0;
	}

	if (argc == 2)
	{
		std::ifstream file(argv[1]);
		if (!file)
		{
			std::cout << "Invalid matrix format\n";
			return 1;
		}
		processMatrix(file);
		file.close();
		return 0;
	}

	std::cout << "ERROR\n";
	printHelp();
	return 1;
}

void printHelp()
{
	std::cout << "Usage of invert.exe:\n";
	std::cout << "  invert.exe              - read matrix from stdin\n";
	std::cout << "  invert.exe <filename>   - read matrix from file\n";
	std::cout << "  invert.exe -h           - show this help\n";
}

void processMatrix(std::istream& in)
{
	try
	{
		Matrix matrix = readMatrix(in);
		float det = calculateDeterminant(matrix);

		if (std::abs(det) < EPSILON)
		{
			std::cout << "Non-invertible\n";
			return;
		}

		Matrix inverted = invertMatrix(matrix, det);
		printMatrix(inverted);
	}
	catch (const std::string& error)
	{
		std::cout << error << '\n';
	}
}

std::vector<float> readMatrixLine(const std::string& str)
{
	std::istringstream iss(str);
	std::vector<float> line;
	float value;

	while (iss >> value)
	{
		line.push_back(value);
	}

	if (!iss.eof() && iss.fail())
	{
		throw std::string("Invalid matrix");
	}

	if (line.size() != MATRIX_SIZE)
	{
		throw std::string("Invalid matrix format");
	}

	return line;
}

Matrix readMatrix(std::istream& in)
{
	std::string line;
	Matrix matrix;

	while (std::getline(in, line))
	{
		if (line.find_first_not_of(" \t\r\n") == std::string::npos)
		{
			continue;
		}
		matrix.push_back(readMatrixLine(line));
	}

	if (matrix.size() != MATRIX_SIZE)
	{
		throw std::string("Invalid matrix format");
	}

	return matrix;
}

float calculateDeterminant(const Matrix& m)
{
	return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
		 - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
		 + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
}

float calculateMinor(const Matrix& m, int skipRow, int skipCol)
{
	float sub[2][2];
	int subRow = 0;

	for (int i = 0; i < MATRIX_SIZE; ++i)
	{
		if (i == skipRow)
			continue;
		int subCol = 0;
		for (int j = 0; j < MATRIX_SIZE; ++j)
		{
			if (j == skipCol)
				continue;
			sub[subRow][subCol++] = m[i][j];
		}
		++subRow;
	}

	return sub[0][0] * sub[1][1] - sub[0][1] * sub[1][0];
}

Matrix calculateAdjugate(const Matrix& m)
{
	Matrix adj(MATRIX_SIZE, std::vector<float>(MATRIX_SIZE));

	for (int i = 0; i < MATRIX_SIZE; ++i)
	{
		for (int j = 0; j < MATRIX_SIZE; ++j)
		{
			float sign = ((i + j) % 2 == 0) ? 1.0f : -1.0f;
			adj[j][i] = sign * calculateMinor(m, i, j);
		}
	}

	return adj;
}

Matrix invertMatrix(const Matrix& m, float det)
{
	Matrix adj = calculateAdjugate(m);
	Matrix result(MATRIX_SIZE, std::vector<float>(MATRIX_SIZE));

	float invDet = 1.0f / det;
	for (int i = 0; i < MATRIX_SIZE; ++i)
	{
		for (int j = 0; j < MATRIX_SIZE; ++j)
		{
			result[i][j] = adj[i][j] * invDet;
		}
	}

	return result;
}

void printMatrix(const Matrix& m)
{
	std::cout << std::fixed << std::setprecision(3);

	for (int i = 0; i < MATRIX_SIZE; ++i)
	{
		for (int j = 0; j < MATRIX_SIZE; ++j)
		{
			std::cout << m[i][j];
			if (j < MATRIX_SIZE - 1)
			{
				std::cout << '\t';
			}
		}
		std::cout << '\n';
	}
}