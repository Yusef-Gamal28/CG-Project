#pragma once
#include "Car.h"

class Enemy : public Car
{
public:
	float speedZ;

	Enemy();
	Enemy(Vector3f position, float score);
	virtual void Update(float dt) override;
	virtual void Draw() override;
	virtual void DrawShadow();
};

