#include "Sun.h"
#include "GL/glut.h"
#include "Time.h"

Sun::Sun()
{
	position = Vector3f();
	angle = 0;
    isDay = true;
}

void Sun::Update(float dt)
{
	angle = Time::timeOfDay * 3.14;
	position = Vector3f(cos(angle), sin(angle), -sin(angle));

    float intensity = sin(angle);
    if (intensity < 0) intensity = 0; 

    GLfloat diffuse[] = { 1, .5 + (intensity * .5), .2 + (intensity * .8), 1 };

    float amb = intensity * .3;
    GLfloat ambient[] = { amb, amb, amb + 0.1, 1 };
    GLfloat sunSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };

    if (position.z >= 0)
    {
        for (int i = 0; i < 4;i++)
            diffuse[i] = 0;
        isDay = false;
    }
    else
        isDay = true;

    glLightfv(GL_LIGHT0, GL_POSITION, getPosArray());
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_SPECULAR, sunSpecular);
}

GLfloat* Sun::getPosArray()
{
    positionArr[0] = position.x;
    positionArr[1] = position.y;
    positionArr[2] = position.z;
    positionArr[3] = 0;
    return positionArr;
}