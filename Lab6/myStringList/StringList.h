#pragma once
#include <string>
#include <iterator>
#include "Iterator.h"
#include "Node.h"

class StringList
{
public:
	using Iterator = BasicIterator<Node, std::string>;
	using ConstIterator = BasicIterator<const Node, const std::string>;
	using ReverseIterator = std::reverse_iterator<Iterator>;
	using ConstReverseIterator = std::reverse_iterator<ConstIterator>;
	StringList();
	~StringList();
	StringList(StringList&& other) noexcept;
	StringList(const StringList& other);

	StringList& operator=(const StringList& other);
	StringList& operator=(StringList&& other) noexcept;

	void Clear();

	void PushBack(const std::string& data);
	void PushFront(const std::string& data);
	size_t GetSize() const;
	bool IsEmpty() const;

	Iterator Insert(ConstIterator pos, const std::string& value);
	Iterator Erase(ConstIterator pos);
	//TODO: можно ли замкнуть список с помощью итераторов.
	Iterator begin();
	Iterator end();
	ConstIterator begin() const;
	ConstIterator end() const;
	ConstIterator cbegin() const;
	ConstIterator cend() const;

	ReverseIterator rbegin();
	ReverseIterator rend();
	ConstReverseIterator rbegin() const;
	ConstReverseIterator rend() const;
	ConstReverseIterator crbegin() const;
	ConstReverseIterator crend() const;

private:

	static constexpr size_t EMPTY_LIST_SIZE = 0;
	size_t m_size;
	Node* m_sentinel;
};