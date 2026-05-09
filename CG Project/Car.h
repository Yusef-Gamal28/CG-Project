#pragma once
#include "Vector3f.h"
#include "Color.h"


class Car
{
public:
	Vector3f position;
	Color color;
	float w, d;
	float rotationY;

	virtual void Update(float dt) = 0;
	virtual void Draw() = 0;

	void drawBottomCabin();
	void drawTopCabin();
	void drawGlass();
	void drawCar(Color color, bool isShadow = false);
};

