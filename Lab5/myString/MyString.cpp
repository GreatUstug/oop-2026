#include "MyString.h"

MyString::MyString()
	: m_capacity(1)  
	, m_length(0) 
	, m_chars(new char[m_capacity]{ '\0' })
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

MyString MyString::SubString(size_t start, size_t length = SIZE_MAX) const 
{
	return MyString();
};