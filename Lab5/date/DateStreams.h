#pragma once
#include <iostream>
#include "./Date.h"

std::ostream& operator<<(std::ostream& os, Date& date);
std::istream& operator>>(std::istream& is, Date& date);
