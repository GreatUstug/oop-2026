#include <cstdlib>
#include <iostream>
#include <set>
#include <string>
#include <vector>
#include "./primeNums.h"
#include "./args.h"

// קול h פאיכû מעכטקאועסÿ מע cpp. main גûםוסעט ג מעהוכüםûי פאיכ
std::set<int> GeneratePrimeNumbersSet(int upperBound);
void PrintPrimeNumbers(const std::set<int>& primes);

void ProcessEratosphenSieve(int upperbound)
{
	try
	{
		std::set<int> primes = GeneratePrimeNumbersSet(upperbound);
		PrintPrimeNumbers(primes);
	}
	catch (const std::string& error)
	{
		throw error;
	}

}

std::set<int> GeneratePrimeNumbersSet(int upperBound)
{
	std::set<int> primeNumbers;

	if (upperBound < 2)
	{
		return primeNumbers;
	}

	//ראד ג 2
	std::vector<bool> isPrime(upperBound + 1, true);
	for (int i = 2; i * i <= upperBound; ++i)
	{
		if (isPrime[i])
		{
			for (int j = i * i; j <= upperBound; j += i)
			{
				isPrime[j] = false;
			}
		}
	}
	for (int i = 2; i <= upperBound; ++i)
	{
		if (isPrime[i])
		{
			primeNumbers.insert(i);
		}
	}

	return primeNumbers;
}

void PrintPrimeNumbers(const std::set<int>& primes)
{
	for (int prime : primes)
	{
		std::cout << prime << " ";
	}
	std::cout << std::endl;
}