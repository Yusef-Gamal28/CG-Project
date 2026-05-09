#pragma once
#include <random>
using namespace std;

class Random
{
public:
	static float GenerateRandomNum(float from, float to)
	{
		random_device rd;
		mt19937 gen(rd());
		uniform_real_distribution<> dist(from, to);

		return dist(gen);
	}
};

