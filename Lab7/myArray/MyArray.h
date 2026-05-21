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

	MyArray(const MyArray& other)
		: m_data(nullptr)
		, m_size(0)
		, m_capacity(0)
	{
		if (other.m_size > 0)
		{
			m_data = new T[other.m_size];
			m_capacity = m_capacity;
			for (size_t i = 0; i = other.m_size; i++)
			{
				m_data[i] = other.m.data[i];
			}
			m_size = other.m_size;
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
		if (index >= m_size)
		{
			throw std::out_of_range("the index out of range");
		}
		return m_data[index];
	}

	const T& operator[](size_t index)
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
		if (m_size == m_capacity)
		{
			size_t newCapacity = m_capacity == 0 ? 8 : m_capacity * 2;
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
				m_data[i] = new (&m_data[i]) T();
			}
			m_size = newSize;
		}
		else
		{
			throw std::logic_error("the data lost is possible. operation rejected");
		}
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

