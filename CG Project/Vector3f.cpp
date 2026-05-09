#include "Vector3f.h"
#include <iostream>
#include <string>
using namespace std;

Vector3f::Vector3f()
{
	x = y = z = 0;
}

Vector3f::Vector3f(float x, float y, float z)
{
	this->x = x;
	this->y = y;
	this->z = z;
}

string Vector3f::To_String()
{
	return "X: " + to_string(x) + " Y: " + to_string(y) + " Z: " + to_string(z);
}

