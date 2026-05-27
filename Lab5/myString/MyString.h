#pragma once
#include <string>
#include <iterator>
#include <cassert>

// header file зачем нужны, вспомнить и освежить память
class MyString
{
public:
    // конструктор по умолчанию
    MyString();

    // конструктор, инициализирующий строку данными строки
    // с завершающим нулевым символом
    MyString(const char* pString);

    //// конструктор, инициализирующий строку данными из 
    //// символьного массива заданной длины
    MyString(const char* pString, size_t length);

    //// конструктор копирования
    MyString(MyString const& other);

    //// перемещающий конструктор
    ////  реализуется совместно с перемещающим оператором присваивания 
    MyString(MyString&& other) noexcept;

    //// конструктор, инициализирующий строку данными из 
    //// строки стандартной библиотеки C++
    MyString(std::string const& stlString);

    // деструктор класса - освобождает память, занимаемую символами строки
    ~MyString();

    // возвращает длину строки (без учета завершающего нулевого символа)
    size_t GetLength()const;

    // возвращает указатель на массив символов строки.
    // В конце массива обязательно должен быть завершающий нулевой символ
    // даже если строка пустая 
    const char* GetStringData()const;

    // возвращает подстроку с заданной позиции длиной не больше length символов
    MyString SubString(size_t start, size_t length = SIZE_MAX) const;

    // очистка строки (строка становится снова нулевой длины)
    void Clear();

    // Возвращает вместимость строки
    size_t GetCapacity() const;

    MyString& operator=(const MyString& other);
	MyString& operator=(MyString&& other) noexcept;

	// Операторы +=
	MyString& operator+=(const MyString& other);
	MyString& operator+=(char ch);

    /*char& operator[](size_t index);
	const char& operator[](size_t index) const;*/

    using iterator = char*;
    using const_iterator = const char*;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    iterator begin() { return m_chars; }
	const_iterator begin() const { return m_chars; }
	const_iterator cbegin() const { return m_chars; }

	iterator end() { return m_chars + m_length; }
	const_iterator end() const { return m_chars + m_length; }
	const_iterator cend() const { return m_chars + m_length; }

    reverse_iterator rbegin() { return reverse_iterator(end()); }
	const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); }
	const_reverse_iterator crbegin() const { return const_reverse_iterator(cend()); }

	reverse_iterator rend() { return reverse_iterator(begin()); }
	const_reverse_iterator rend() const { return const_reverse_iterator(begin()); }
	const_reverse_iterator crend() const { return const_reverse_iterator(cbegin()); }
	char& operator[](size_t index)
	{
		assert(index < m_length && "MyString::operator[]: index out of range");
		return m_chars[index];
	}

	const char& operator[](size_t index) const
	{
		assert(index < m_length && "MyString::operator[] const: index out of range");
		return m_chars[index];
	}

private:
	void Swap(MyString& other) noexcept;
    size_t m_length;
    size_t m_capacity;
    char* m_chars;
};