#pragma once
#include "Car.h"

class Player : public Car
{
public:
	Vector3f velocity;
	const float speedX = 30;
	const float friction = 8;
	const float maxSpeedX = 15;

	Player();
	virtual void Update(float dt) override;
	virtual void Draw() override;
	virtual void DrawShadow();
};

