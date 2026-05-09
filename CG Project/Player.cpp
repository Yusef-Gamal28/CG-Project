#include "Player.h"
#include "Input.h"
#include "GL/glut.h"
#include "Time.h"
using namespace std;

Player::Player()
{
    position = Vector3f(0, 0, -12);
    velocity = Vector3f();
    color = Color(1, 0, 0);
    w = 1.1;
    d = 2;
    rotationY = 0;

    GLfloat lightColor[] = { 1.0f, 1.0f, .5, 1.0f };
    glLightfv(GL_LIGHT1, GL_DIFFUSE, lightColor);
    glLightfv(GL_LIGHT1, GL_SPECULAR, lightColor);
}

void Player::Update(float dt)
{
    if (Input::GetInstance().IsKeyboardKeyDown('A'))
        velocity.x -= speedX * dt;
    if (Input::GetInstance().IsKeyboardKeyDown('D'))
        velocity.x += speedX * dt;
    if ((!Input::GetInstance().IsKeyboardKeyDown('A') && !Input::GetInstance().IsKeyboardKeyDown('D'))
        || (Input::GetInstance().IsKeyboardKeyDown('A') && Input::GetInstance().IsKeyboardKeyDown('D')))
    {
        if (velocity.x > 0) 
        {
            velocity.x -= friction * dt;
            if (velocity.x < 0) velocity.x = 0;
        }
        else if (velocity.x < 0) 
        {
            velocity.x += friction * dt;
            if (velocity.x > 0) velocity.x = 0;
        }
    }

    velocity.x = min(max(velocity.x, -maxSpeedX), maxSpeedX);
    position.x += velocity.x * dt;

    if (position.x < -8.0f) 
    {
        position.x = -8.0f;
        velocity.x = 0;
    }
    if (position.x > 8.0f) 
    {
        position.x = 8.0f;
        velocity.x = 0;
    }

    float targetRotation = velocity.x * 2;
    rotationY += (targetRotation - rotationY) * 5 * dt;
}

void Player::Draw()
{
    glPushMatrix();
    glTranslatef(position.x, .5, position.z);
    glRotatef(-rotationY, 0, 1, 0);
    drawCar(color);
    
    if (Time::timeOfDay <= 1)
    {
        glPopMatrix();
        glDisable(GL_LIGHT1);
        return;
    }
        
    glEnable(GL_LIGHT1);
    GLfloat pos[] = { 0, 0, -d, 1 };
    glLightfv(GL_LIGHT1, GL_POSITION, pos);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glColor4f(1, 1, .3,.2);
    glBegin(GL_TRIANGLES);
    glVertex3f(0, 0, -3);
    glVertex3f(-15, -1.0, -20.0);
    glVertex3f(15, -1.0, -20.0);
    glEnd();
    glDisable(GL_BLEND);


    glPopMatrix();
}
void Player::DrawShadow()
{
    glPushMatrix();
    glTranslatef(position.x, .5, position.z);
    glRotatef(-rotationY, 0, 1, 0);
    drawCar(Color(.2,.2,.2), true);
    glPopMatrix();
}