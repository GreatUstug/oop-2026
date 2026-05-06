#pragma once
#include <string>

class StringList
{
public:
	StringList();
	~StringList();
	StringList(StringList&& other) noexcept;
	StringList(const StringList& other);
	void Clear();
	void PushBack(const std::string data);
	size_t GetSize() const;
	bool IsEmpty() const;

private:
	struct Node
	{
		Node* next;
		Node* prev;
		std::string data;
	};
	const size_t EMPTY_LIST_SIZE = 0;
	size_t m_size;
	Node* m_sentinel;
}