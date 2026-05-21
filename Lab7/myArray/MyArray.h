#pragma once
#include <stdexcept>
#include <iterator>
#include <algorithm>

template <typename T>
class MyArray
{
public:
	MyArray()
		: m_data(nullptr)
		, m_size(0)
		, m_capacity(0) 
	{
	}

	MyArray(const MyArray& other)
		: m_data(nullptr)
		, m_size(0)
		, m_capacity(0)
	{
		if (other.m_size > 0)
		{
			try
			{
				m_data = new T[other.m_size];
				m_capacity = other.m_capacity;
				for (size_t i = 0; i < other.m_size; i++)
				{
					m_data[i] = other.m_data[i];
				}
				m_size = other.m_size;
			}
			catch (const std::bad_alloc&)
			{
				Clear();
				throw std::bad_alloc(/*"bad alloc. the memory is full"*/);
			}
		}
	}

	MyArray(MyArray&& other) noexcept
	{
		Swap(other);
	}

	MyArray& operator=(const MyArray& other)
	{
		if (this != &other)
		{
			MyArray temp(other);
			Swap(temp);
		}
		return *this;
	}

	MyArray& operator=(MyArray&& other) noexcept 
	{
		if (this != &other)
		{
			Swap(other);
		}
		return *this;
	}

	~MyArray() noexcept{
		Clear();
		delete[] m_data;
	}

	T& operator[](size_t index) 
	{
		if ( index < 0 || index >= m_size)
		{
			throw std::out_of_range("the index out of range");
		}
		return m_data[index];
	}

	const T& operator[](size_t index) const
	{
		if (index >= m_size)
		{
			throw std::out_of_range("the index out of range");
		}
		return m_data[index];
	}

	size_t GetSize() const
	{
		return m_size;
	}

	size_t GetCapacity() const
	{
		return m_capacity;
	}

	void Clear() 
	{
		for (size_t i = 0; i < m_size; i++)
		{
			m_data[i].~T();
		}
		m_size = 0;
	}

	void PushBack(const T& value) 
	{
		if (m_size >= m_capacity)
		{
			size_t newCapacity = m_capacity == 0 ? 1 : m_capacity * 2;
			Reserve(newCapacity);
		}
		new( &m_data[m_size]) T(value);
		m_size++;
	}

	void Resize(size_t newSize) 
	{
		if (m_size == newSize) return;

		if (m_size < newSize)
		{
			if (newSize > m_capacity)
			{
				Reserve(newSize);
			};
			for (size_t i = m_size; i < newSize; i++)
			{
				new (&m_data[i]) T();
			}
			m_size = newSize;
		}
		else
		{
			throw std::logic_error("the data lost is possible. operation rejected");
		}
	}

	using iterator = T*;
	using const_iterator = const T*;
	using reverse_iterator = std::reverse_iterator<iterator>;
	using const_reverse_iterator = std::reverse_iterator<const_iterator>;

	iterator begin() { return m_data; }
	const_iterator begin() const { return m_data; }
	const_iterator cbegin() const { return m_data; }

	iterator end() { return m_data + m_size; }
	const_iterator end() const { return m_data + m_size; }
	const_iterator cend() const { return m_data + m_size; }

	reverse_iterator rbegin() { return reverse_iterator(end()); }
	const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); }
	const_reverse_iterator crbegin() const { return const_reverse_iterator(cend()); }

	reverse_iterator rend() { return reverse_iterator(begin()); }
	const_reverse_iterator rend() const { return const_reverse_iterator(begin()); }
	const_reverse_iterator crend() const { return const_reverse_iterator(cbegin()); }

private:

	void Reserve(size_t newCapacity) 
	{
		T* newData = new T[newCapacity];
		for (size_t i = 0; i < m_size; i++)
		{
			newData[i] = std::move(m_data[i]);
		}
		delete[] m_data;
		m_data = newData;
		m_capacity = newCapacity;
	}

	void Swap(MyArray& other) noexcept
	{
		std::swap(m_data, other.m_data);
		std::swap(m_size, other.m_size);
		std::swap(m_capacity, other.m_capacity);
	}

	T* m_data;
	size_t m_size;
	size_t m_capacity;
};

