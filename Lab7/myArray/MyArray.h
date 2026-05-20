#pragma once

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

	~MyArray() noexcept{
		delete m_data;
	}

	T& operator[](size_t index) 
	{
		if (index > m_size)
		{
			throw std::out_of_range("the index out of range");
		}
		return m_data[index];
	}

	const T& operator[](size_t index)
	{
		if (index > m_size)
		{
			throw std::out_of_range("the index out of range");
		}
		return m_data[index];
	}

	size_t GetSize const
	{
		return m_size;
	}

	void PushBack(const T& value) 
	{
		if (m_size == m_capacity)
		{
			size_t newCapacity = m_capacity == 0 ? 8 : m_capacity * 2;
			Reserve(newCapacity);
		}
		m_data[m_size] = value;
		m_size++;
	}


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

	T* m_data;
	size_t m_size;
	size_t m_capacity;
};

