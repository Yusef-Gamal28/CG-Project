#define STB_IMAGE_IMPLEMENTATION
#include <iostream>
#include <string>
#include <vector>
#include "GL/glut.h"
#include "stb_image.h"

#include "Player.h"
#include "Enemy.h"
#include "Camera.h"
#include "TextureLoader.h"
#include "Input.h"
#include "Time.h"
#include "Random.h"
#include "Sun.h"
using namespace std;


Player* player;
vector<Enemy*> enemies;
Sun* sun;

float spawnTimer = 0;

Camera camera;
float windowWidth = 1500, windowHeight = 900;

float score;
bool pause = true, fullScreen = false, gameOver = false;

void applyShadowMatrix(float lightPos[4]) 
{
    float shadowMat[16];
    for (int i = 0; i < 16; i++) shadowMat[i] = 0;

    shadowMat[0] = lightPos[1];
    shadowMat[4] = -lightPos[0];

    shadowMat[6] = -lightPos[2];
    shadowMat[10] = lightPos[1];

    shadowMat[7] = -lightPos[3];
    shadowMat[15] = lightPos[1];

    glMultMatrixf(shadowMat);
}

void drawGameOverScreen()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-10, 10, -10, 10);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    string message = "Game Over!";
    string scoreMessage = "Score: " + to_string(int(score));
    string restartMessage = "Press \"R\" To Restart ...";

    glColor3f(1, 0, 0);
    glRasterPos2f(-0.8, 0);
    for (char c : message)
    {
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, c);
    }
    glColor3f(1, 1, 1);
    glRasterPos2f(-0.45, -.7);
    for (char c : scoreMessage)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    glRasterPos2f(-1.4, -1.5);
    for (char c : restartMessage)
    {
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, c);
    }
}

float roadOffset = 0;
void drawRoad() 
{
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, TextureLoader::getTextureId("road"));

    glBegin(GL_QUADS);
    glNormal3f(0, 1, 0);
    glTexCoord2f(0.0f, 1.0f + roadOffset + .1); glVertex3f(-10.0f, 0.0f, -10000.0f);
    glTexCoord2f(1.0f, 1.0f + roadOffset + .1); glVertex3f(10.0f, 0.0f, -10000.0f);
    glTexCoord2f(1.0f, 0.0f + roadOffset + .1); glVertex3f(10.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f + roadOffset + .1); glVertex3f(-10.0f, 0.0f, 0.0f);
    glEnd();
}
void drawGrass()
{
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, TextureLoader::getTextureId("grass"));

    glBegin(GL_QUADS);
    glNormal3f(0, 1, 0);
    glTexCoord2f(0.0f, 10.0f + roadOffset); glVertex3f(-1000.0f, 0.0f, -1000.0f);
    glTexCoord2f(10.0f, 10.0f + roadOffset); glVertex3f(-10, 0.0f, -1000.0f);
    glTexCoord2f(10.0f, 0.0f + roadOffset); glVertex3f(-10, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f + roadOffset); glVertex3f(-1000.0f, 0.0f, 0.0f);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(0, 1, 0);
    glTexCoord2f(0.0f, 10.0f + roadOffset); glVertex3f(10.0f, 0.0f, -1000.0f);
    glTexCoord2f(10.0f, 10.0f + roadOffset); glVertex3f(1000, 0.0f, -1000.0f);
    glTexCoord2f(10.0f, 0.0f + roadOffset); glVertex3f(1000, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f + roadOffset); glVertex3f(10.0f, 0.0f, 0.0f);
    glEnd();
}
void drawSky()
{
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, TextureLoader::getTextureId("sky"));

    glBegin(GL_QUADS);

    glNormal3f(0, 0, -1);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-5000.0f, 0.0f, -1000.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(5000, 0.0f, -1000.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(5000, 500.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-5000.0f, 500.0f, 0.0f);
    glEnd();
}
void drawEnvironment()
{
    glColor3f(1, 1, 1);
    drawRoad();
    drawGrass();
    drawSky();
}

void draw()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(camera.position.x, camera.position.y, camera.position.z, camera.rotation.x, camera.rotation.y, camera.rotation.z, 0, 1, 0);

    if (gameOver)
    {
        drawGameOverScreen();
        glutSwapBuffers();
        return;
    }
    
    if (sun->isDay)
    {
        glPushMatrix();
        glDisable(GL_LIGHTING);

        applyShadowMatrix(sun->getPosArray());

        player->DrawShadow();
        for (Enemy* enemy : enemies)
            enemy->DrawShadow();
        glPopMatrix();
        glEnable(GL_LIGHTING);
    }

    drawEnvironment();
    player->Draw();
    for (Enemy* enemy : enemies)
        enemy->Draw();
    glutSwapBuffers();
}


bool checkCollision(Car* a, Car* b) 
{
    return  (abs(a->position.x - b->position.x) < (a->w + b->w)) &&
            (abs(a->position.z - b->position.z) < (a->d + b->d));
}

void timer(int value)
{
    glutPostRedisplay();
    glutTimerFunc(1000 / 144, timer, 0);
    float dt = Time::GetDeltaTime();
    Time::Update(dt);

    if (pause || gameOver)
        return;

    roadOffset > 1 ? roadOffset = 0 : roadOffset += .5 * dt;
    score += dt;
    spawnTimer += dt;
    
    if (spawnTimer >= 1)
    {
        enemies.push_back(new Enemy(Vector3f(Random::GenerateRandomNum(-.8,.8) * 10, 1, -500), score));
        spawnTimer = 0;
    }
    
    sun->Update(dt);
    player->Update(dt);
    for (auto it = enemies.begin(); it != enemies.end();)
    {
        Enemy* enemy = *it;
        if (enemy->position.z >= 0)
        {
            delete enemy;
            it = enemies.erase(it);
            continue;
        }

        ++it;
        enemy->Update(dt);

        if (checkCollision(player, enemy))
            gameOver = true;    
    }
}


void reshape(int w, int h)
{
    if (h == 0)
        h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, (float)w / h, 0.01, 10000);
    glMatrixMode(GL_MODELVIEW);
}

void init()
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    TextureLoader::Init();
    player = new Player();
    sun = new Sun();
    enemies.clear();
}
void restart()
{
    delete player;
    for (Enemy* enemy : enemies)
        delete enemy;
    score = 0;
    gameOver = false;
    pause = true;
    Time::timeOfDay = 0;
    reshape(windowWidth, windowHeight);
    init();
}

void specialKeyDown(int key, int x, int y)
{
    switch (key)
    {
    case GLUT_KEY_F1:
        fullScreen = !fullScreen;
        if (fullScreen)
        {
            windowWidth = glutGet(GLUT_WINDOW_WIDTH);
            windowHeight = glutGet(GLUT_WINDOW_HEIGHT);
            glutFullScreen();
        }
        else
            glutReshapeWindow(windowWidth, windowHeight);
        break;
    }
}
void keyboardKeyDown(unsigned char key, int x, int y)
{
    if (key == 27) exit(0);
    if (toupper(key) == 'R' && gameOver)
        restart();
    Input::GetInstance().KeyboardKeyDown(key);
}
void keyboardKeyUp(unsigned char key, int x, int y)
{
    Input::GetInstance().KeyboardKeyUp(key);
}
void mouse(int button, int state, int x, int y)
{
    if (!gameOver)
    {
        if ((button == GLUT_LEFT_BUTTON || button == GLUT_RIGHT_BUTTON) && state == GLUT_DOWN)
            pause = !pause;
    }
}

void initLighting() 
{
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_COLOR_MATERIAL);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Car Game");
    initLighting();
    init();
    glutDisplayFunc(draw);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);

    glutKeyboardFunc(keyboardKeyDown);
    glutKeyboardUpFunc(keyboardKeyUp);
    glutSpecialFunc(specialKeyDown);
    glutMouseFunc(mouse);

    glutMainLoop();
}