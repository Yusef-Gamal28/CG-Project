#include "Car.h"
#include "GL/glut.h"
#include "Input.h"

void Car::drawBottomCabin()
{
    glBegin(GL_QUADS);
    // Top Face
    glNormal3f(0, 1, 0);
    glVertex3f(-1.1, .4, 2);
    glVertex3f(1.1, .4, 2);
    glVertex3f(1.1, .4, -2);
    glVertex3f(-1.1, .4, -2);
    // Left Face
    glNormal3f(-1, 0, 0);
    glVertex3f(-1.1, .4, 2);
    glVertex3f(-1.1, .4, -2);
    glVertex3f(-1.1, -.4, -2);
    glVertex3f(-1.1, -.4, 2);
    // Right Face
    glNormal3f(1, 0, 0);
    glVertex3f(1.1, .4, 2);
    glVertex3f(1.1, .4, -2);
    glVertex3f(1.1, -.4, -2);
    glVertex3f(1.1, -.4, 2);
    // Fromt Face
    glNormal3f(0, 0, 1);
    glVertex3f(-1.1, .4, 2);
    glVertex3f(1.1, .4, 2);
    glVertex3f(1.1, -.4, 2);
    glVertex3f(-1.1, -.4, 2);
    // Back Face
    glNormal3f(0, 0, -1);
    glVertex3f(-1.1, .4, -2);
    glVertex3f(1.1, .4, -2);
    glVertex3f(1.1, -.4, -2);
    glVertex3f(-1.1, -.4, -2);

    glEnd();
}
void Car::drawTopCabin()
{
    glBegin(GL_QUADS);
    // Top face
    glNormal3f(0, 1, 0);
    glVertex3f(-1.1, 1.1, .8);
    glVertex3f(1.1, 1.1, .8);
    glVertex3f(1.1, 1.1, -.8);
    glVertex3f(-1.1, 1.1, -.8);
    // Left Face
    glNormal3f(-1, 0, 0);
    glVertex3f(-1.1, 1.1, .8);
    glVertex3f(-1.1, 1.1, -.8);
    glVertex3f(-1.1, .4, -.8);
    glVertex3f(-1.1, .4, .8);
    // Right Face
    glNormal3f(1, 0, 0);
    glVertex3f(1.1, 1.1, .8);
    glVertex3f(1.1, 1.1, -.8);
    glVertex3f(1.1, .4, -.8);
    glVertex3f(1.1, .4, .8);
    // Front Face
    glNormal3f(0, 0, 1);
    glVertex3f(-1.1, 1.1, .8);
    glVertex3f(1.1, 1.1, .8);
    glVertex3f(1.1, .4, 1.16);
    glVertex3f(-1.1, .4, 1.16);
    // Back Face
    glNormal3f(0, 0, -1);
    glVertex3f(-1.1, 1.1, -.8);
    glVertex3f(1.1, 1.1, -.8);
    glVertex3f(1.1, .4, -1.16);
    glVertex3f(-1.1, .4, -1.16);
    
    glEnd();
}
void Car::drawGlass()
{
    glBegin(GL_QUADS);
    glColor3f(.7,.7,.7);
    // Front Face
    glNormal3f(0, 0, 1);
    glVertex3f(-1, 1, .87);
    glVertex3f(1, 1, .87);
    glVertex3f(1, .5, 1.165);
    glVertex3f(-1, .5, 1.165);
    // Back Face
    glNormal3f(0, 0, -1);
    glVertex3f(-1, 1, -.87);
    glVertex3f(1, 1, -.87);
    glVertex3f(1, .5, -1.165);
    glVertex3f(-1, .5, -1.165);

    // Right Windows
    // front
    glNormal3f(1, 0, 0);
    glVertex3f(1.11, 1.1, -.05);
    glVertex3f(1.11, 1.1, -.8);
    glVertex3f(1.11, .4, -1.165);
    glVertex3f(1.11, .4, -.05);
    // back
    glNormal3f(1, 0, 0);
    glVertex3f(1.11, 1.1, .05);
    glVertex3f(1.11, 1.1, .8);
    glVertex3f(1.11, .4, 1.165);
    glVertex3f(1.11, .4, .05);

    // Left Windows
    // front
    glNormal3f(-1, 0, 0);
    glVertex3f(-1.11, 1.1, -.05);
    glVertex3f(-1.11, 1.1, -.8);
    glVertex3f(-1.11, .4, -1.165);
    glVertex3f(-1.11, .4, -.05);
    // back
    glNormal3f(-1, 0, 0);
    glVertex3f(-1.11, 1.1, .05);
    glVertex3f(-1.11, 1.1, .8);
    glVertex3f(-1.11, .4, 1.165);
    glVertex3f(-1.11, .4, .05);

    glEnd();
}
void Car::drawCar(Color color, bool isShadow)
{
    glColor3f(color.r, color.g, color.b);

    drawBottomCabin();
    drawTopCabin();
    glColor3f(1, 1, 1);
    if (isShadow)
        return;

    drawGlass();
    glBegin(GL_QUADS);
    glColor3f(0,0,0);
    // Handles
    // Left Handles
    // front
    glNormal3f(-1, 0, 0);
    glVertex3f(-1.11, .25, -.2);
    glVertex3f(-1.11, .25, -.4);
    glVertex3f(-1.11, .15, -.4);
    glVertex3f(-1.11, .15, -.2);
    // back
    glNormal3f(-1, 0, 0);
    glVertex3f(-1.11, .25, .8);
    glVertex3f(-1.11, .25, 1);
    glVertex3f(-1.11, .15, 1);
    glVertex3f(-1.11, .15, .8);
    // Right Handles
    // front
    glNormal3f(1, 0, 0);
    glVertex3f(1.11, .25, -.2);
    glVertex3f(1.11, .25, -.4);
    glVertex3f(1.11, .15, -.4);
    glVertex3f(1.11, .15, -.2);
    // back
    glNormal3f(1, 0, 0);
    glVertex3f(1.11, .25, .8);
    glVertex3f(1.11, .25, 1);
    glVertex3f(1.11, .15, 1);
    glVertex3f(1.11, .15, .8);

    // Leds
    // Back Leds
    // left led
    glNormal3f(0, 0, 1);
    glColor3f(189.0 / 255, 7.0 / 255, 21.0 / 255);
    glVertex3f(-1, .15, 2.01);
    glVertex3f(-.6, .15, 2.01);
    glVertex3f(-.6, -.15, 2.01);
    glVertex3f(-1, -.15, 2.01);
    // right led
    glNormal3f(0, 0, 1);
    glVertex3f(.6, .15, 2.01);
    glVertex3f(1, .15, 2.01);
    glVertex3f(1, -.15, 2.01);
    glVertex3f(.6, -.15, 2.01);

    // Front Leds
    // left led
    glNormal3f(0, 0, -1);
    glColor3f(237.0 / 255, 234.0 / 255, 13.0 / 255);
    glVertex3f(-.95, .15, -2.01);
    glVertex3f(-.55, .15, -2.01);
    glVertex3f(-.55, -.15, -2.01);
    glVertex3f(-.95, -.15, -2.01);
    // right led
    glNormal3f(0, 0, -1);
    glVertex3f(.55, .15, -2.01);
    glVertex3f(.95, .15, -2.01);
    glVertex3f(.95, -.15, -2.01);
    glVertex3f(.55, -.15, -2.01);

    // Panel
    glNormal3f(0, 0, 1);
    glColor3f(1, 1, 1);
    glVertex3f(-.3, .05, 2.01);
    glVertex3f(.3, .05, 2.01);
    glVertex3f(.3, -.25, 2.01);
    glVertex3f(-.3, -.25, 2.01);

    // Board
    // back
    glNormal3f(0, 0, 1);
    glVertex3f(-1.1, -.35, 2.01);
    glVertex3f(1.1, -.35, 2.01);
    glVertex3f(1.1, -.45, 2.01);
    glVertex3f(-1.1, -.45, 2.01);
    // front
    glNormal3f(0, 0, -1);
    glVertex3f(-1.1, -.3, -2.01);
    glVertex3f(1.1, -.3, -2.01);
    glVertex3f(1.1, -.4, -2.01);
    glVertex3f(-1.1, -.4, -2.01);

    glEnd();
}