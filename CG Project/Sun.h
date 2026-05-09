#pragma once
#include "Vector3f.h"
#include "GL/glut.h"

class Sun
{
public:
	Vector3f position;
	GLfloat positionArr[4];
	float angle;
	bool isDay;

	Sun();
	void Update(float dt);
	void Draw();
	float* getPosArray();
};

