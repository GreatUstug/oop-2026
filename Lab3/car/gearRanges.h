#pragma once
#include <unordered_map>

struct SpeedRange
{
	int min;
	int max;
};

const int MIN_GEAR = -1;
const int MAX_GEAR = 5;

const std::unordered_map<int, SpeedRange> GEAR_RANGES{
	{ -1, { 0, 20 } },
	{ 0, { 0, 150} },
	{ 1, { 0, 30 } },
	{ 2, { 20, 50 } },
	{ 3, { 30, 60 } },
	{ 4, { 40, 90 } },
	{ 5, { 50, 150 } }
};