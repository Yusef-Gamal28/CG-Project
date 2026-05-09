#pragma once
#include <chrono>
using namespace std;

class Time
{
	static chrono::high_resolution_clock::time_point lastFrame;
public:
	static float timeOfDay;
	

	static float GetDeltaTime()
	{
		chrono::high_resolution_clock::time_point currentFrame = chrono::high_resolution_clock::now();
		chrono::duration<float> delta = currentFrame - lastFrame;
		lastFrame = currentFrame;

		return delta.count();
	}

	static void Update(float dt)
	{
		timeOfDay += .1 * dt;

		if (timeOfDay > 2)
			timeOfDay = 0;
	}
};

