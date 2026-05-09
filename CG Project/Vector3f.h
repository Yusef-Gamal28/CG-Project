#pragma once
#include <iostream>
using namespace std;

struct Vector3f
{
public:
	float x, y, z;

	Vector3f();
	Vector3f(float x, float y, float z);
	std::string To_String();

	Vector3f operator+(const Vector3f& other) const
	{
		return Vector3f(this->x + other.x, this->y + other.y, this->z + other.z);
	};
	Vector3f operator+(const float literal) const
	{
		return Vector3f(this->x + literal, this->y + literal, this->z + literal);
	};

	Vector3f operator-(const Vector3f& other) const
	{
		return Vector3f(this->x - other.x, this->y - other.y, this->z - other.z);
	};
	Vector3f operator-(const float literal) const
	{
		return Vector3f(this->x - literal, this->y - literal, this->z - literal);
	};


	Vector3f operator*(const Vector3f& other) const
	{
		return Vector3f(this->x * other.x, this->y * other.y, this->z * other.z);
	};
	Vector3f operator*(const float literal) const
	{
		return Vector3f(this->x * literal, this->y * literal, this->z * literal);
	};
};

