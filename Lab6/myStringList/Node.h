#pragma once
#include <string>

struct Node
{
	Node* next;
	Node* prev;
	std::string data;

	explicit Node(const std::string& val = std::string())
		: next(nullptr)
		, prev(nullptr)
		, data(val)
	{
	}
};
