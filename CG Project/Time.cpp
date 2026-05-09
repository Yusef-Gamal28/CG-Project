#include "Time.h"

chrono::steady_clock::time_point Time::lastFrame = chrono::steady_clock::now();
float Time::timeOfDay = 0;