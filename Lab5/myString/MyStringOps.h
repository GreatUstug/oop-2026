#pragma once

#include <iostream>
#include "MyString.h"

MyString operator+(const MyString& left, const MyString& right);
MyString operator+(const MyString& left, const char* right);
MyString operator+(const char* left, const MyString& right);
MyString operator+(const MyString& left, const std::string& right);
MyString operator+(const std::string& left, const MyString& right);

bool operator==(const MyString& left, const MyString& right);
bool operator!=(const MyString& left, const MyString& right);
bool operator>(const MyString& left, const MyString& right);
bool operator<(const MyString& left, const MyString& right);
bool operator>=(const MyString& left, const MyString& right);
bool operator<=(const MyString& left, const MyString& right);

std::ostream& operator<<(std::ostream& output, const MyString& str);
std::istream& operator>>(std::istream& input, MyString& str);