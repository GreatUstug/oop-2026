#include "./dictionary.h"
#include "./args.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <windows.h>

const std::string EXIT = "...";
using Dictionary = std::unordered_map<std::string, std::string>;

struct BidirectionalDictionary
{
	std::unordered_map<std::string, std::string> direct;
	std::unordered_map<std::string, std::string> reverse;
};

BidirectionalDictionary LoadDictionaryFromFile(const std::string& dictionaryFile);
void ProcessUserInput(BidirectionalDictionary& dictionary, bool& dictionaryChanged);
std::string FindTranslation(const std::string& word, const BidirectionalDictionary& dictionary);
std::string ToLower(const std::string& str);
void HandleExit(const BidirectionalDictionary& dictionary, bool dictionaryChanged, const std::string& dictionaryFile);
void SaveDictionaryToFile(const BidirectionalDictionary& dictionary, const std::string& dictionaryFile);

// TODO: std::string заменить на рантайм еррор
void ProcessDictionary(const std::string& dictionaryFile)
{
	bool dictionaryChanged = false;
	BidirectionalDictionary dictionary = LoadDictionaryFromFile(dictionaryFile);
	ProcessUserInput(dictionary, dictionaryChanged);
	HandleExit(dictionary, dictionaryChanged, dictionaryFile);
}

BidirectionalDictionary LoadDictionaryFromFile(const std::string& dictionaryFile)
{
	std::ifstream in(dictionaryFile);
	if (!in.is_open())
	{
		std::cout << "Файл словаря не найден. Будет создан новый словарь." << std::endl;
		return {};
	}

	BidirectionalDictionary dictionary;
	std::string line;

	while (std::getline(in, line))
	{
		if (line.empty())
			continue;

		std::istringstream iss(line);
		std::string word, translation;
		if (iss >> word >> translation)
		{
			dictionary.direct[word] = translation;
			dictionary.reverse[translation] = word;
		}
	}

	return dictionary;
}

void SaveDictionaryToFile(const BidirectionalDictionary& dictionary, const std::string& dictionaryFile)
{
	if (dictionaryFile.empty())
	{
		std::cout << "Имя файла не указано. Словарь не сохранен." << std::endl;
		return;
	}

	std::ofstream out(dictionaryFile);
	if (!out.is_open())
	{
		std::cout << "Ошибка: не удалось открыть файл для записи." << std::endl;
		return;
	}

	for (auto it = dictionary.direct.begin(); it != dictionary.direct.end(); ++it)
	{
		out << it->first << " " << it->second << std::endl;
	}

	std::cout << "Изменения сохранены. До свидания." << std::endl;
}

std::string FindTranslation(const std::string& word, const BidirectionalDictionary& dictionary)
{
	auto it = dictionary.direct.find(word);
	if (it != dictionary.direct.end())
	{
		return it->second;
	}

	it = dictionary.reverse.find(word);
	if (it != dictionary.reverse.end())
	{
		return it->second;
	}

	std::string lowerWord = ToLower(word);

	for (auto it = dictionary.direct.begin(); it != dictionary.direct.end(); ++it)
	{
		if (ToLower(it->first) == lowerWord)
		{
			return it->second;
		}
	}

	for (auto it = dictionary.reverse.begin(); it != dictionary.reverse.end(); ++it)
	{
		if (ToLower(it->first) == lowerWord)
		{
			return it->second;
		}
	}

	return "";
}

std::string ToLower(const std::string& str)
{
	std::string result;
	result.reserve(str.size());
	for (size_t i = 0; i < str.size(); ++i)
	{
		result += std::tolower(str[i]);
	}
	return result;
}

void ProcessUserInput(BidirectionalDictionary& dictionary, bool& dictionaryChanged)
{
	std::string input;

	std::cout << "Введите слово или фразу для перевода (или '...' для выхода):" << std::endl;

	while (std::getline(std::cin, input))
	{
		if (input.empty())
		{
			continue;
		}

		if (input == EXIT)
		{
			break;
		}

		std::string translation = FindTranslation(input, dictionary);

		if (!translation.empty())
		{
			std::cout << translation << std::endl;
		}
		else
		{
			std::cout << "Неизвестное слово \"" << input << "\". Введите перевод или пустую строку для отказа." << std::endl;
			std::string newTranslation;
			std::getline(std::cin, newTranslation);

			if (!newTranslation.empty())
			{
				dictionary.direct[input] = newTranslation;
				dictionary.reverse[newTranslation] = input;
				dictionaryChanged = true;
				std::cout << "Слово \"" << input << "\" сохранено в словаре как \"" << newTranslation << "\"." << std::endl;
			}
			else
			{
				std::cout << "Слово \"" << input << "\" проигнорировано." << std::endl;
			}
		}

		std::cout << "Введите следующее слово для перевода:" << std::endl;
	}
}

void HandleExit(const BidirectionalDictionary& dictionary, bool dictionaryChanged, const std::string& dictionaryFile)
{
	if (dictionaryChanged)
	{
		std::cout << "В словарь были внесены изменения. Введите Y или y для сохранения перед выходом." << std::endl;
		std::string answer;
		std::getline(std::cin, answer);

		if (answer == "Y" || answer == "y")
		{
			SaveDictionaryToFile(dictionary, dictionaryFile);
		}
		else
		{
			std::cout << "Изменения не сохранены. До свидания." << std::endl;
		}
	}
	else
	{
		std::cout << "До свидания." << std::endl;
	}
}