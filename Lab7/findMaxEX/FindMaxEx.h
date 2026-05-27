#pragma once
#include <vector>
#include <concepts>

template <typename T, typename Less>
concept Comparator = requires(Less less, const T& a, const T& b) {
	{ less(a, b) } -> std::same_as<bool>;
};
template <typename T, typename Less>
requires Comparator<T, Less>
//TODO: что такое концепт. и проверка на то, что возвращаемый тип должен быть бул
bool FindMaxEx(std::vector<T> const& arr, T& maxValue, Less const& less)
{
	if (arr.empty())
	{
		return false;
	}

	T currMax = arr[0];

	for (size_t i = 0; i < arr.size(); i++)
	{
		if (less(currMax, arr[i]))
		{
			currMax = arr[i];
		}
	}

	maxValue = currMax;
	return true;
};