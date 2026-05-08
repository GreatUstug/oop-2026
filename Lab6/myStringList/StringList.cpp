#include "StringList.h"
#include <algorithm>
#include <stdexcept>
#include <string>

StringList::StringList()
	: m_size(EMPTY_LIST_SIZE)
	, m_sentinel(new Node)
{
	m_sentinel->prev = m_sentinel;
	m_sentinel->next = m_sentinel;
};

StringList::~StringList() 
{
	Clear();
	delete m_sentinel;
	m_sentinel = nullptr;
}

StringList::StringList(StringList&& other) noexcept
	: m_size(other.m_size)
	, m_sentinel(other.m_sentinel)
{
	other.m_sentinel = new Node();
	other.m_sentinel->prev = other.m_sentinel;
	other.m_sentinel->next = other.m_sentinel;
	other.m_size = EMPTY_LIST_SIZE;
}

StringList::StringList(const StringList& other)
	: m_size(EMPTY_LIST_SIZE)
	, m_sentinel(new Node())
{
	m_sentinel->prev = m_sentinel;
	m_sentinel->next = m_sentinel;
	Node* curr = other.m_sentinel->next;
	try
	{
		while (curr != other.m_sentinel)
		{
			//TODO: обеспечить защиту от утечек пам€ти
			PushBack(curr->data);
			curr = curr->next;
		}
	}
	catch (const std::bad_alloc&)
	{
		Clear();
		delete m_sentinel;
		m_sentinel = nullptr;
		throw;
	}
}

StringList& StringList::operator=(const StringList& other)
{
	if (this != &other)
	{
		StringList temp(other);
		std::swap(m_sentinel, temp.m_sentinel);
		std::swap(m_size, temp.m_size);
	}
	return *this;
}

StringList& StringList::operator=(StringList&& other) noexcept
{
	if (this != &other)
	{
		Clear();
		delete m_sentinel;

		m_sentinel = other.m_sentinel;
		m_size = other.m_size;

		other.m_sentinel = new Node();
		other.m_sentinel->next = other.m_sentinel;
		other.m_sentinel->prev = other.m_sentinel;
		other.m_size = EMPTY_LIST_SIZE;
	}
	return *this;
}

void StringList::Clear() 
{
	Node* current = m_sentinel->next;

	while (current != m_sentinel)
	{
		Node* toDelete = current;
		current = current->next;
		delete toDelete;
	}

	m_sentinel->next = m_sentinel;
	m_sentinel->prev = m_sentinel;
	m_size = EMPTY_LIST_SIZE;
}

void StringList::PushBack(const std::string& data) 
{
	try
	{
		Node* newNode = new Node(data);
		Node* oldLastNode = m_sentinel->prev;

		oldLastNode->next = newNode;
		newNode->prev = oldLastNode;
		newNode->next = m_sentinel;
		m_sentinel->prev = newNode;

		m_size++;
	}
	catch (const std::bad_alloc&)
	{
		throw std::bad_alloc();
	}
}

void StringList::PushFront(const std::string& data) 
{
	Node* newNode = new Node(data);
	Node* oldFirstNode = m_sentinel->next;

	oldFirstNode -> prev = newNode;
	newNode->next = oldFirstNode;
	newNode->prev = m_sentinel;
	m_sentinel->next = newNode;

	m_size++;
}

size_t StringList::GetSize() const
{
	return m_size;
}

bool StringList::IsEmpty() const
{
	return m_size == EMPTY_LIST_SIZE;
}

StringList::Iterator StringList::Insert(ConstIterator pos, const std::string& value) 
{
	Node* currNode = const_cast<Node*>(pos.GetRawNode());
	Node* newNode = new Node(value);
	Node* prevNode = currNode->prev;

	prevNode->next = newNode;
	newNode->next = currNode;
	currNode->prev = newNode;
	newNode->prev = prevNode;
	m_size++;

	return Iterator(newNode);
}
StringList::Iterator StringList::Erase(ConstIterator pos) 
{
	if (pos == cend())
	{
		throw std::out_of_range("Cannot erase end() iterator");
	}
	Node* nodeToDelete = const_cast<Node*>(pos.GetRawNode());
	Node* nextNode = nodeToDelete->next;
	Node* prevNode = nodeToDelete->prev;

	prevNode->next = nextNode;
	nextNode->prev = prevNode;
	delete nodeToDelete;
	nodeToDelete = nullptr;
	--m_size;

	return Iterator(nextNode);
}
//TODO: как реализовать проверку на бед_аллок. ¬ыбрать стратегию аллоцировани€ пам€ти

StringList::Iterator StringList::begin()
{
	return Iterator(m_sentinel->next);
}

StringList::Iterator StringList::end()
{
	return Iterator(m_sentinel);
}

StringList::ConstIterator StringList::begin() const
{
	return ConstIterator(m_sentinel->next);
}

StringList::ConstIterator StringList::end() const
{
	return ConstIterator(m_sentinel);
}

StringList::ConstIterator StringList::cbegin() const
{
	return ConstIterator(m_sentinel->next);
}

StringList::ConstIterator StringList::cend() const
{
	return ConstIterator(m_sentinel);
}

StringList::ReverseIterator StringList::rbegin()
{
	return ReverseIterator(end());
}

StringList::ReverseIterator StringList::rend()
{
	return ReverseIterator(begin());
}

StringList::ConstReverseIterator StringList::rbegin() const
{
	return ConstReverseIterator(end());
}

StringList::ConstReverseIterator StringList::rend() const
{
	return ConstReverseIterator(begin());
}

StringList::ConstReverseIterator StringList::crbegin() const
{
	return ConstReverseIterator(cend());
}

StringList::ConstReverseIterator StringList::crend() const
{
	return ConstReverseIterator(cbegin());
}