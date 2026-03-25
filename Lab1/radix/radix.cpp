#include <iostream>
#include <string>
#include <cctype>
#include <climits>
#include <cstdlib>

int char2Digit(const char& c);
char digit2Char(const int& d);
int StringToInt(const std::string& str, int radix, bool& wasError);
std::string IntToString(int n, int radix, bool& wasError);

const int minNotate = 2;
const int maxNotate = 36;

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: radix.exe <source notation> <destination notation> <value>\n";
        return 1;
    }

    char* end;
    long srcRadix = std::strtol(argv[1], &end, 10);
    if (*end != '\0' || srcRadix < minNotate || srcRadix > maxNotate) {
        std::cerr << "Error: invalid source notation\n";
        return 1;
    }

    long dstRadix = std::strtol(argv[2], &end, 10);
    if (*end != '\0' || dstRadix < minNotate || dstRadix > maxNotate) {
        std::cerr << "Error: invalid destination notation\n";
        return 1;
    }

    std::string valueStr = argv[3];
    bool wasError = false;

    int number = StringToInt(valueStr, static_cast<int>(srcRadix), wasError);
    if (wasError) {
        std::cerr << "Error: invalid input value or overflow\n";
        return 1;
    }

    std::string result = IntToString(number, static_cast<int>(dstRadix), wasError);
    if (wasError) {
        std::cerr << "Error: conversion to destination notation failed\n";
        return 1;
    }

    std::cout << result << '\n';
    return 0;
}

int StringToInt(const std::string& str, int radix, bool& wasError) {
    wasError = false;

    if (radix < minNotate || radix > maxNotate) {
        wasError = true;
        return 0;
    }

    if (str.empty()) {
        wasError = true;
        return 0;
    }

    size_t start = 0;
    bool isNegative = false;

    if (str[0] == '-') {
        isNegative = true;
        start = 1;
    }
    else if (str[0] == '+') {
        start = 1;
    }

    if (start >= str.length()) {
        wasError = true;
        return 0;
    }

    long long result = 0;
    //TODO: INT use
    for (size_t i = start; i < str.length(); ++i) {
        int digit = char2Digit(str[i]);
        if (digit == -1 || digit >= radix) {
            wasError = true;
            return 0;
        }

        if (result > (LLONG_MAX - digit) / radix) {
            wasError = true;
            return 0;
        }

        result = result * radix + digit;
    }

    if (isNegative) {
        if (result > static_cast<unsigned long long>(INT_MIN)) {
            wasError = true;
            return 0;
        }
        return static_cast<int>(-result);
    }
    else {
        if (result > INT_MAX) {
            wasError = true;
            return 0;
        }
        return static_cast<int>(result);
    }
}

std::string IntToString(int n, int radix, bool& wasError) {
    wasError = false;

    if (radix < minNotate || radix > maxNotate) {
        wasError = true;
        return "";
    }

    if (n == 0) {
        return "0";
    }

    bool isNegative = false;
    unsigned int value;

    if (n == INT_MIN) {
        isNegative = true;
        value = static_cast<unsigned int>(-(static_cast<long long>(n)));
    }
    else if (n < 0) {
        isNegative = true;
        value = static_cast<unsigned int>(-n);
    }
    else {
        value = static_cast<unsigned int>(n);
    }

    std::string result = "";
    while (value != 0) {
        result = digit2Char(value % radix) + result;
        value /= radix;
    }

    if (isNegative) {
        result = "-" + result;
    }

    return result;
}

int char2Digit(const char& c) {
    if (std::isdigit(static_cast<unsigned char>(c))) {
        return c - '0';
    }
    char upC = std::toupper(static_cast<unsigned char>(c));
    int digit = upC - 'A' + 10;

    if (digit < 10 || digit > 35) {
        return -1;
    }
    return digit;
}

char digit2Char(const int& d) {
    if (d < 10) {
        return static_cast<char>('0' + d);
    }
    return static_cast<char>('A' + (d - 10));
}