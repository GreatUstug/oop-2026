#include "MyString.h"
#include <cstddef>
#include <cstring>
#include <stdexcept>

// конструкторы/а которые именно классовые, а не абы чего. не подумайте что нейрослоп
MyString::MyString()
	: m_length(0) 
	, m_capacity(1)  
	, m_chars(new char[m_capacity])
{
};

MyString::MyString(const char* pString)
	: m_length(pString ? strlen(pString) : 0)
	, m_capacity(m_length + 1)
	, m_chars(new char[m_capacity])
{
	if (pString && m_length > 0)
	{
		memcpy(m_chars, pString, m_length);
	}
	m_chars[m_length] = '\0';
};

MyString::MyString(const char* pString, size_t length)
{
	if (length > SIZE_MAX)
	{
		throw std::invalid_argument("The length of line must be less then " + SIZE_MAX);
	}
	if (!pString)
	{
		throw std::invalid_argument("pString is null");
	}
	size_t actual_length = strlen(pString);
	if (length > actual_length)
	{
		throw std::invalid_argument(
			"Requested length (" + std::to_string(length) + ") exceeds actual string length (" + std::to_string(actual_length) + ")");
	}
	//инвариантивность строки нужно проверять
	if (pString && length > 0)
	{
		memcpy(m_chars, pString, length);
	}
	m_length = length;
	m_capacity = length + 1;
	m_chars = new char[m_capacity];
	m_chars[length] = '\0';
};

// копирование

MyString::MyString(MyString const& other) 
	: m_length(other.m_length)
	, m_capacity(other.m_capacity)
	, m_chars(new char[other.m_capacity])
{
	if (m_length > 0)
	{
		memcpy(m_chars, other.m_chars, m_length);
	}
	m_chars[m_length] = '\0';
};

MyString::MyString(std::string const& stlString) 
	: MyString(stlString.c_str(), stlString.length()) 
{
};

//перемещалка

MyString::MyString(MyString&& other) noexcept 
	: m_length(other.m_length)
	, m_capacity(other.m_capacity)
	, m_chars(other.m_chars)
{
	other.m_length = 0;
	other.m_capacity = 1;
	other.m_chars = new char [ other.m_capacity ];
	other.m_chars[0] = '\0';
};

//деструктор

MyString::~MyString()
{
	delete[] m_chars;
};

// утилитки

void MyString::Clear() {
	//стоит ли очищать остатки строки после очистки строки и уменьшать капасити
	// очистка памяти после всего этого дела очищения
	if (m_length > 0)
	{
		m_chars[0] = '\0';
		m_length = 0;
	}
};

size_t MyString::GetCapacity() const
{
	return m_capacity;
};

size_t MyString::GetLength() const
{
	return m_length;
};

const char* MyString::GetStringData() const 
{
	return m_chars;
};

MyString MyString::SubString(size_t start, size_t length) const
{
	if (start >= m_length)
	{
		return MyString();
	}

	size_t subLen = length;
	if (subLen > m_length - start)
	{
		subLen = m_length - start;
	}

	if (subLen == 0)
	{
		return MyString();
	}

	return MyString(m_chars + start, subLen);
};

void MyString::Swap(MyString& other) noexcept
{
	std::swap(m_chars, other.m_chars);
	std::swap(m_length, other.m_length);
	std::swap(m_capacity, other.m_capacity);
}

// перегруженные операторы

MyString& MyString::operator=(const MyString& other)
{
	//разобраться в корректности работы
	if (this != &other)
	{
		MyString temp(other);
		Swap(temp);
	}
	return *this;
}

MyString& MyString::operator=(MyString&& other) noexcept
{
	if (this != &other)
	{
		Swap(other);
	}
	return *this;
}

MyString& MyString::operator+=(const MyString& other)
{
	if (other.m_length == 0)
		return *this;

	size_t newLength = m_length + other.m_length;

	if (newLength + 1 > m_capacity)
	{
		size_t newCapacity = m_capacity;
		while (newCapacity < newLength + 1)
		{
			newCapacity *= 2;
		}

		char* newData = new char[newCapacity];
		memcpy(newData, m_chars, m_length);
		memcpy(newData + m_length, other.m_chars, other.m_length);

		delete[] m_chars;
		m_chars = newData;
		m_capacity = newCapacity;
	}
	else
	{
		memcpy(m_chars + m_length, other.m_chars, other.m_length);
	}

	m_length = newLength;
	m_chars[m_length] = '\0';

	return *this;
}

MyString& MyString::operator+=(char ch) 
{
	if (m_length + 1 > m_capacity)
	{
		size_t newCapacity = m_capacity * 2;
		char* newData = new char[newCapacity];
		memcpy(newData, m_chars, m_length);
		delete[] m_chars;
		m_chars = newData;
		m_capacity = newCapacity;
	}
	m_chars[m_length++] = ch;
	m_chars[m_length] = '\0';
	return *this;
};

char& MyString::operator[](size_t index) 
{
	return m_chars[index];
};

const char& MyString::operator[](size_t index) const 
{
	return m_chars[index];
};


