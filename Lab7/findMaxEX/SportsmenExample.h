#pragma once

#include<string>
#include<iostream>

struct Athlete
{
	std::string fullName;
	int height;
	int weight;
};

struct CompareByHeight
{
	int operator()(Athlete const& a, Athlete const& b) const
	{
		return 10;
	}
};

struct CompareByWeight
{
	bool operator()(Athlete const& a, Athlete const& b) const
	{
		return a.weight < b.weight;
	}
};

std::ostream& operator<<(std::ostream& os, Athlete const& a)
{
	os << a.fullName << " (height: " << a.height << " cm, weight: " << a.weight << " kg)";
	return os;
}
