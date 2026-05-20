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

	size_t GetSize const
	{
		return m_size;
	}

private:
	T* m_data;
	size_t m_size;
	size_t m_capacity;
};

