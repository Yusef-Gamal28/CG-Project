#include "Enemy.h"
#include "GL/glut.h"
#include "Random.h"

Enemy::Enemy(Vector3f position, float score)
{
    this->position = position;
    color = Color(Random::GenerateRandomNum(0, 1), Random::GenerateRandomNum(0, 1), Random::GenerateRandomNum(0, 1));
    w = 1.1;
    d = 2;
    rotationY = 180;

    speedZ = 60 + score;
}

void Enemy::Update(float dt)
{
    position.z += speedZ * dt;
}

void Enemy::Draw()
{
    glPushMatrix();
    glTranslatef(position.x, .4, position.z);
    glRotatef(rotationY, 0, 1, 0);
    drawCar(color);
    glPopMatrix();
}

void Enemy::DrawShadow()
{
    glPushMatrix();
    glTranslatef(position.x, .4, position.z);
    glRotatef(rotationY, 0, 1, 0);
    drawCar(Color(.2, .2, .2), true);
    glPopMatrix();
}