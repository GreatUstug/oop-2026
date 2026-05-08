#pragma once
#include <cstddef>
#include <iterator>
#include "Node.h"

template <typename NodeType, typename ValueType>
class BasicIterator
{
public:
	using value_type = std::remove_cv_t<ValueType>;
	using pointer = ValueType*;
	using reference = ValueType&;
	using difference_type = std::ptrdiff_t;
	using iterator_category = std::bidirectional_iterator_tag;

	BasicIterator()
		: m_node(nullptr)
	{
	}
	explicit BasicIterator(NodeType* node)
		: m_node(node)
	{
	}

	template <typename OtherNode, typename OtherValue>
	BasicIterator(const BasicIterator<OtherNode, OtherValue>& other)
		: m_node(other.GetRawNode())
	{
	}

	NodeType* GetRawNode() const { return m_node; }

	reference operator*() const 
	{ 
		if (m_node == nullptr)
		{
			volatile int* p = nullptr;
			*p = 0;
		}
		return m_node->data; 
	}
	pointer operator->() const { return &(m_node->data); }

	BasicIterator& operator++()
	{
		m_node = m_node->next;
		return *this;
	}
	BasicIterator operator++(int)
	{
		BasicIterator tmp = *this;
		++(*this);
		return tmp;
	}
	BasicIterator& operator--()
	{
		m_node = m_node->prev;
		return *this;
	}
	BasicIterator operator--(int)
	{
		BasicIterator tmp = *this;
		--(*this);
		return tmp;
	}

	bool operator==(const BasicIterator& other) const { return m_node == other.m_node; }
	bool operator!=(const BasicIterator& other) const { return !(*this == other); }

private:
	NodeType* m_node;
};