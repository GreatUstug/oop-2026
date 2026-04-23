#include "MyString.h"
#include <cstddef>
#include <cstring>

// конструкторы/а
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
	: m_length(length)
	, m_capacity(length + 1)
	, m_chars(new char[m_capacity])
{
	if (pString && length > 0)
	{
		memcpy(m_chars, pString, length);
	}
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

void MyString::Clear() {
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
	m_chars[m_length++] = '\0';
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


