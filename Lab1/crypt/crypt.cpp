#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>

unsigned char Crypt(unsigned char byte, unsigned char key);
unsigned char Decrypt(unsigned char byte, unsigned char key);
void processParams(int argc, char* argv[]);
// разобраться зачем xor

int main(int argc, char* argv[])
{
	if (argc != 5)
	{
		std::cout << "Invalid arguments count\n"
				  << "Usage: crypt.exe <crypt|decrypt> <inputFile> <outputFile> <key>\n";
		return 1;
	}

	if (std::string(argv[1]) != "decrypt" && std::string(argv[1]) != "crypt")
	{
		std::cout << "First argument should be \"crypt\" or \"decrypt\"\n";
		return 1;
	}

	try
	{
		processParams(argc, argv);
	}
	catch (const std::string& error)
	{
		std::cerr << error;
		return 1;
	}

	return 0;
}

void processParams(int argc, char* argv[])
{
	std::ifstream inputFile(argv[2], std::ios::binary);
	std::ofstream outputFile(argv[3], std::ios::binary);

	if (!inputFile.is_open() || !outputFile.is_open())
	{
		throw std::string("Error occured while opening files\n");
	}

	for (int i = 0; argv[4][i] != '\0'; i++)
	{
		if (!std::isdigit(argv[4][i]))
		{
			throw std::string("Key must be number between 0 and 255\n");
		}
	}

	int keyInt = std::atoi(argv[4]);

	if (keyInt < 0 || keyInt > 255)
	{
		throw std::string("Key must be number between 0 and 255\n");
	}

	unsigned char key = static_cast<unsigned char>(keyInt);
	char byte;
	bool isCryptMode = std::string(argv[1]) == "crypt";

	while (inputFile.read(&byte, 1))
	{
		unsigned char uByte = static_cast<unsigned char>(byte);
		unsigned char processedByte = isCryptMode ? Crypt(uByte, key) : Decrypt(uByte, key);
		outputFile.put(static_cast<char>(processedByte));
	}

	inputFile.close();
	outputFile.close();
}
// TODO: отличие от uint
unsigned char Crypt(unsigned char byte, unsigned char key)
{
	byte ^= key;

	unsigned char result = 0;
	result |= ((byte >> 7) & 1) << 5;
	result |= ((byte >> 6) & 1) << 1;
	result |= ((byte >> 5) & 1) << 0;
	result |= ((byte >> 4) & 1) << 7;
	result |= ((byte >> 3) & 1) << 6;
	result |= ((byte >> 2) & 1) << 4;
	result |= ((byte >> 1) & 1) << 3;
	result |= ((byte >> 0) & 1) << 2;

	return result;
}

unsigned char Decrypt(unsigned char byte, unsigned char key)
{
	unsigned char result = 0;
	result |= ((byte >> 5) & 1) << 7;
	result |= ((byte >> 1) & 1) << 6;
	result |= ((byte >> 0) & 1) << 5;
	result |= ((byte >> 7) & 1) << 4;
	result |= ((byte >> 6) & 1) << 3;
	result |= ((byte >> 4) & 1) << 2;
	result |= ((byte >> 3) & 1) << 1;
	result |= ((byte >> 2) & 1) << 0;

	return result ^ key;
}