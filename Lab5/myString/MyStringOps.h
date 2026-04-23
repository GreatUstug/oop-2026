#pragma once

#include <iostream>
#include "MyString.h"

bool operator==(const MyString& left, const MyString& right);
bool operator!=(const MyString& left, const MyString& right);
bool operator>(const MyString& left, const MyString& right);
bool operator<(const MyString& left, const MyString& right);
bool operator>=(const MyString& left, const MyString& right);
bool operator<=(const MyString& left, const MyString& right);

std::ostream& operator<<(std::ostream& output, const MyString& str);
std::istream& operator>>(std::istream& input, MyString& str);