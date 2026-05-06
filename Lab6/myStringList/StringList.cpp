#include "StringList.h"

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
	: m_sentinel(other.m_sentinel)
	, m_size(other.m_size)
{
	other.m_sentinel = new Node();
	other.m_sentinel->prev = other.m_sentinel;
	other.m_sentinel->next = other.m_sentinel;
	other.m_size = EMPTY_LIST_SIZE;
}

StringList::StringList(const StringList& other) 
	: m_sentinel(new Node())
	, m_size(0)
{
	m_sentinel->prev = m_sentinel;
	m_sentinel->next = m_sentinel;
	Node* curr = m_sentinel->next;
	while (curr != other.m_sentinel)
	{
		PushBack(curr->data);
		curr = curr->next;
	}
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

void StringList::PushBack()

size_t StringList::GetSize() const
{
	return m_size;
}

bool StringList::IsEmpty() const
{
	return m_size == EMPTY_LIST_SIZE;
}
