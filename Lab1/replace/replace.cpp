#include <cstring>
#include <fstream>
#include <iostream>
#include <string>

// Forward declarations
void PrintHelp();
bool ProcessStdinMode();
bool ProcessFileMode(int argC, char* argV[]);
void ProcessStream(std::istream& input, std::ostream& output,
	const std::string& searchStr, const std::string& replaceStr);
std::string ReplaceString(const std::string& source, const std::string& search, const std::string& replace);

int main(int argC, char* argV[])
// поправить именование
{
	if (argC == 2 && (strcmp(argV[1], "-h") == 0 || strcmp(argV[1], "--help") == 0))
	// чем strcmp отличается от простого сравнения
	{
		PrintHelp();
		return 0;
	}

	if (argC == 1)
	{
		if (!ProcessStdinMode())
		{
			return 1;
		}
	}
	else if (argC == 5)
	{
		if (!ProcessFileMode(argC, argV))
		{
			return 1;
		}
	}
	else
	{
		std::cout << "ERROR\n";
		return 1;
	}

	return 0;
}

void PrintHelp()
{
	std::cout << "Usage of replace.exe:\n";
	std::cout << "1. With command line parameters:\n";
	std::cout << "   replace.exe <input file> <output file> <search string> <replace string>\n";
	std::cout << "2. Without parameters (input via stdin):\n";
	std::cout << "   replace.exe\n";
	std::cout << "   In this mode the program expects:\n";
	std::cout << "   - first line: search string\n";
	std::cout << "   - second line: replacement string\n";
	std::cout << "   - subsequent lines: text to process\n";
	std::cout << "3. Help:\n";
	std::cout << "   replace.exe -h\n";
}

bool ProcessStdinMode()
{
	std::string searchStr, replaceStr;

	if (!std::getline(std::cin, searchStr))
	{
		std::cout << "ERROR\n";
		return false;
	}

	if (!std::getline(std::cin, replaceStr))
	{
		std::cout << "ERROR\n";
		return false;
	}

	ProcessStream(std::cin, std::cout, searchStr, replaceStr);
	//  вынести дублирование кода

	return true;
}

bool ProcessFileMode(int argC, char* argV[])
{
	if (argC != 5)
	{
		std::cout << "ERROR\n";
		return false;
	}

	const char* inputFile = argV[1];
	const char* outputFile = argV[2];
	const char* searchStr = argV[3];
	const char* replaceStr = argV[4];

	if (strcmp(inputFile, outputFile) == 0)
	{
		std::cout << "ERROR\n";
		return false;
	}

	std::ifstream inFile(inputFile);
	if (!inFile)
	{
		std::cout << "ERROR\n";
		return false;
	}

	// errors display
	std::ofstream outFile(outputFile);
	if (!outFile)
	{
		std::cout << "ERROR\n";
		inFile.close();
		return false;
	}

	ProcessStream(inFile, outFile, searchStr, replaceStr);

	if (inFile.bad() || outFile.bad())
	{
		std::cout << "ERROR\n";
		inFile.close();
		outFile.close();
		return false;
	}

	inFile.close();
	outFile.close();
	return true;
}

void ProcessStream(std::istream& input, std::ostream& output,
	const std::string& searchStr, const std::string& replaceStr)
{
	std::string line;
	while (std::getline(input, line))
	{
		std::string processedLine = ReplaceString(line, searchStr, replaceStr);
		output << processedLine << '\n';
	}
}

std::string ReplaceString(const std::string& source, const std::string& search, const std::string& replace)
{
	if (search.empty())
	{
		if (replace.empty())
		{
			return source;
		}

		std::string result = replace;
		for (size_t i = 0; i < source.length(); ++i)
		// size_t разобраться почему именно он
		{
			result += source[i];
			result += replace;
		}
		return result;
	}

	std::string result;
	size_t lastPos = 0;
	size_t pos = 0;
	// size_t разобраться почему именно он

	while ((pos = source.find(search, lastPos)) != std::string::npos)
	{
		result.append(source, lastPos, pos - lastPos);
		result.append(replace);
		lastPos = pos + search.length();
	}

	result.append(source, lastPos, source.length() - lastPos);
	return result;
}