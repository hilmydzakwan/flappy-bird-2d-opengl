#include <GL/glut.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <cmath>
#include <time.h>
#include <windows.h>
#include <mmsystem.h>
#include <thread>
#pragma comment(lib, "winmm.lib")

// ------------------------- Bird -------------------------
float birdY = 0.0f, velocity = 0.0f;
float gravity = 0.001f;
float jump = 0.018f;
float angle = 0.0f;

// ------------------------- Pipes -------------------------
// Sebelumnya cuma ada 1 pipa di layar sekaligus, sekarang beberapa pipa
// berjalan kontinu (mirip Flappy Bird asli) dan jaraknya beneran mengecil
// seiring skor bertambah.
const int NUM_PIPES = 3;

struct Pipe {
    float x;
    float gapY;
    bool passed;
};
Pipe pipes[NUM_PIPES];

float pipeSpeed = 0.01f;
const float pipeSpeedMax = 0.02f;

float pipeSpacing = 0.9f;        // jarak horizontal antar pipa (mengecil seiring skor)
const float minPipeSpacing = 0.55f;

float gapHeight = 0.4f;          // tinggi celah pipa (mengecil seiring skor)
const float minGapHeight = 0.22f;

// ------------------------- Clouds -------------------------
struct Cloud {
    float x, y, size, speed;
};
const int NUM_CLOUDS = 5;
Cloud clouds[NUM_CLOUDS];

// ------------------------- Score & State -------------------------
int score = 0;
int highScore = 0;
bool gameOver = false;
bool gameStarted = false;

void playBackgroundMusic() {
    mciSendString("open \"assets/musik.wav\" type mpegvideo alias bgm", NULL, 0, NULL);
    mciSendString("play bgm repeat", NULL, 0, NULL);
}

void stopBackgroundMusic() {
    mciSendString("stop bgm", NULL, 0, NULL);
    mciSendString("close bgm", NULL, 0, NULL);
}

void drawCenteredText(float y, const char* text, void* font, float r, float g, float b) {
    float textWidth = 0;
    for (const char* c = text; *c; c++)
        textWidth += glutBitmapWidth(font, *c);
    float x = -textWidth / 800.0f;
    glColor3f(r, g, b);
    glRasterPos2f(x, y);
    for (const char* c = text; *c; c++)
        glutBitmapCharacter(font, *c);
}

// ------------------------- Clouds (redesigned) -------------------------
// Setiap "lobus" awan digambar sebagai elips (bukan lingkaran penuh),
// lalu beberapa lobus dengan ukuran & posisi berbeda ditumpuk supaya
// bentuknya menyerupai awan kumulus, bukan sekadar 4 lingkaran sejajar.
void drawCloudLobe(float cx, float cy, float rx, float ry, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 360; i += 15) {
        float rad = i * 3.14159f / 180.0f;
        glVertex2f(cx + cos(rad) * rx, cy + sin(rad) * ry);
    }
    glEnd();
}

void drawCloud(float x, float y, float size) {
    float shadowOffset = size * 0.12f;

    // Lapisan bayangan tipis (abu-kebiruan) di bagian bawah -> kesan volume
    drawCloudLobe(x, y - shadowOffset, size * 0.55f, size * 0.32f, 0.80f, 0.85f, 0.93f);
    drawCloudLobe(x - size * 0.55f, y - shadowOffset * 0.7f, size * 0.35f, size * 0.22f, 0.80f, 0.85f, 0.93f);
    drawCloudLobe(x + size * 0.55f, y - shadowOffset * 0.7f, size * 0.40f, size * 0.24f, 0.80f, 0.85f, 0.93f);

    // Lobus utama berwarna putih, ukuran & posisi bervariasi
    drawCloudLobe(x, y, size * 0.55f, size * 0.34f, 1.0f, 1.0f, 1.0f);
    drawCloudLobe(x - size * 0.55f, y - size * 0.05f, size * 0.36f, size * 0.24f, 1.0f, 1.0f, 1.0f);
    drawCloudLobe(x + size * 0.55f, y - size * 0.05f, size * 0.40f, size * 0.26f, 1.0f, 1.0f, 1.0f);
    drawCloudLobe(x - size * 0.15f, y + size * 0.18f, size * 0.32f, size * 0.22f, 1.0f, 1.0f, 1.0f);
    drawCloudLobe(x + size * 0.20f, y + size * 0.20f, size * 0.30f, size * 0.20f, 1.0f, 1.0f, 1.0f);
}

void initClouds() {
    for (int i = 0; i < NUM_CLOUDS; i++) {
        clouds[i].x = -1.3f + i * 0.65f + (rand() % 40) / 100.0f;
        clouds[i].y = 0.55f + (rand() % 40) / 100.0f;      // 0.55 - 0.95
        clouds[i].size = 0.14f + (rand() % 10) / 100.0f;   // 0.14 - 0.24
        // awan lebih besar terasa "lebih dekat" -> gerak sedikit lebih cepat (parallax)
        clouds[i].speed = 0.0005f + clouds[i].size * 0.0015f;
    }
}

void updateClouds() {
    for (int i = 0; i < NUM_CLOUDS; i++) {
        clouds[i].x -= clouds[i].speed;
        if (clouds[i].x < -1.35f) {
            clouds[i].x = 1.35f;
            clouds[i].y = 0.55f + (rand() % 40) / 100.0f;
            clouds[i].size = 0.14f + (rand() % 10) / 100.0f;
            clouds[i].speed = 0.0005f + clouds[i].size * 0.0015f;
        }
    }
}

// ------------------------- Bird -------------------------
void drawBird() {
    float bodyRadius = 0.05f;
    float wingRadius = 0.02f;
    float beakLength = 0.02f;

    glPushMatrix();
    glTranslatef(-0.08f, birdY, 0.0f);
    glRotatef(angle, 0.0f, 0.0f, 1.0f);

    glColor3f(1.0f, 0.85f, 0.1f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f);
    for (int i = 0; i <= 360; i++) {
        float angleDeg = i * 3.14159f / 180;
        glVertex2f(cos(angleDeg) * bodyRadius, sin(angleDeg) * bodyRadius);
    }
    glEnd();

    glColor3f(0.6f, 0.3f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(-0.02f, 0.0f);
    for (int i = 0; i <= 360; i++) {
        float angleDeg = i * 3.14159f / 180;
        glVertex2f(-0.02f + cos(angleDeg) * wingRadius, sin(angleDeg) * wingRadius);
    }
    glEnd();

    glColor3f(1.0f, 0.5f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.05f, 0.0f);
    glVertex2f(0.05f + beakLength, 0.01f);
    glVertex2f(0.05f + beakLength, -0.01f);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.02f, 0.02f);
    for (int i = 0; i <= 360; i++) {
        float angleDeg = i * 3.14159f / 180;
        glVertex2f(0.02f + cos(angleDeg) * 0.01f, 0.02f + sin(angleDeg) * 0.01f);
    }
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.02f, 0.02f);
    for (int i = 0; i <= 360; i++) {
        float angleDeg = i * 3.14159f / 180;
        glVertex2f(0.02f + cos(angleDeg) * 0.004f, 0.02f + sin(angleDeg) * 0.004f);
    }
    glEnd();

    glPopMatrix();
}

// ------------------------- Pipes (redesigned) -------------------------
void drawPipe(float pipeX, float gapY) {
    glColor3f(0.1f, 0.6f, 0.2f);
    glBegin(GL_POLYGON);
    glVertex2f(pipeX, 1.0f);
    glVertex2f(pipeX + 0.12f, 1.0f);
    glVertex2f(pipeX + 0.12f, gapY + gapHeight / 2);
    glVertex2f(pipeX + 0.08f, gapY + gapHeight / 2 - 0.02f);
    glVertex2f(pipeX + 0.04f, gapY + gapHeight / 2 - 0.01f);
    glVertex2f(pipeX, gapY + gapHeight / 2);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(pipeX, -1.0f);
    glVertex2f(pipeX + 0.12f, -1.0f);
    glVertex2f(pipeX + 0.12f, gapY - gapHeight / 2);
    glVertex2f(pipeX + 0.08f, gapY - gapHeight / 2 + 0.02f);
    glVertex2f(pipeX + 0.04f, gapY - gapHeight / 2 + 0.01f);
    glVertex2f(pipeX, gapY - gapHeight / 2);
    glEnd();
}

void initPipes() {
    for (int i = 0; i < NUM_PIPES; i++) {
        pipes[i].x = 1.0f + i * pipeSpacing;
        pipes[i].gapY = (rand() % 100 - 50) / 100.0f;
        pipes[i].passed = false;
    }
}

// Clipping (deteksi tabrakan) berbasis bounding box burung vs pipa.
// Tetap dinonaktifkan di timer() seperti versi kalian sebelumnya --
// tinggal aktifkan lagi kalau mau dipakai.
bool checkCollision(float pipeX, float gapY) {
    if (pipeX <= -0.05f && pipeX + 0.12f >= -0.11f) {
        if (birdY + 0.05f >= gapY + gapHeight / 2 || birdY - 0.05f <= gapY - gapHeight / 2)
            return true;
    }
    return false;
}

void drawScoreAndMessage() {
    char scoreText[64];
    sprintf(scoreText, "SCORE: %d  BEST: %d", score, highScore);

    glColor3f(1.0f, 1.0f, 0.0f);
    glRasterPos2f(-0.95f, 0.9f);
    for (const char* c = scoreText; *c; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }

    if (!gameStarted && !gameOver) {
        drawCenteredText(-0.3f, "PRESS SPACE TO START", GLUT_BITMAP_HELVETICA_18, 1.0f, 0.5f, 0.0f);
    }

    if (gameOver) {
        drawCenteredText(0.3f, "Game Over", GLUT_BITMAP_TIMES_ROMAN_24, 1.0f, 0.5f, 0.0f);
        drawCenteredText(0.15f, scoreText, GLUT_BITMAP_HELVETICA_18, 1.0f, 1.0f, 0.0f);
        drawCenteredText(-0.3f, "PRESS R TO RESTART", GLUT_BITMAP_HELVETICA_18, 1.0f, 0.5f, 0.0f);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glClearColor(0.5f, 0.8f, 1.0f, 1.0f);

    for (int i = 0; i < NUM_CLOUDS; i++)
        drawCloud(clouds[i].x, clouds[i].y, clouds[i].size);

    drawBird();
    for (int i = 0; i < NUM_PIPES; i++)
        drawPipe(pipes[i].x, pipes[i].gapY);
    drawScoreAndMessage();

    glutSwapBuffers();
}

void timer(int value) {
    if (!gameOver && gameStarted) {
        velocity -= gravity;
        birdY += velocity;

        if (velocity > 0)
            angle = 20.0f;
        else if (velocity < 0)
            angle = -20.0f;

        for (int i = 0; i < NUM_PIPES; i++) {
            pipes[i].x -= pipeSpeed;

            if (!pipes[i].passed && (pipes[i].x + 0.06f) < -0.08f) {
                pipes[i].passed = true;
                score++;
                PlaySound("assets/sound.wav", NULL, SND_FILENAME | SND_ASYNC | SND_NOSTOP);
                if (score > highScore) highScore = score;

                // Kesulitan naik bertahap: celah menyempit, pipa saling
                // mendekat, kecepatan sedikit bertambah -- masing-masing
                // dengan batas minimum/maksimum supaya tetap fair.
                if (gapHeight > minGapHeight) gapHeight -= 0.006f;
                if (pipeSpacing > minPipeSpacing) pipeSpacing -= 0.012f;
                if (pipeSpeed < pipeSpeedMax) pipeSpeed += 0.0004f;
            }

            if (pipes[i].x < -1.2f) {
                // Cari pipa paling kanan saat ini, lalu taruh pipa ini
                // setelahnya dengan jarak pipeSpacing (yang terus mengecil).
                float maxX = pipes[0].x;
                for (int j = 1; j < NUM_PIPES; j++)
                    if (pipes[j].x > maxX) maxX = pipes[j].x;

                pipes[i].x = maxX + pipeSpacing;
                pipes[i].gapY = (rand() % 100 - 50) / 100.0f;
                pipes[i].passed = false;
            }

            if (checkCollision(pipes[i].x, pipes[i].gapY) || birdY < -1.0f || birdY > 1.0f) {
                gameOver = true;
                gameStarted = false;
            }
        }
    }

    // Awan tetap bergerak walau game belum mulai / sudah game over,
    // biar layar nggak terasa "beku".
    updateClouds();

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void resetGame() {
    birdY = 0.0f;
    velocity = 0.0f;
    angle = 0.0f;
    gameOver = false;

    gapHeight = 0.4f;
    pipeSpacing = 0.9f;
    pipeSpeed = 0.01f;
    score = 0;

    initPipes();
}

void keyboard(unsigned char key, int x, int y) {
    if (key == ' ' && !gameOver) {
        gameStarted = true;
        velocity = jump;
    } else if (key == 'r' || key == 'R') {
        resetGame();
    }
}

void init() {
    glClearColor(0.5f, 0.8f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
    srand(time(NULL));

    initPipes();
    initClouds();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
}

int main(int argc, char** argv) {
    playBackgroundMusic();
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Flappy Bird - Improved Version");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, timer, 0);
    glutMainLoop();
    stopBackgroundMusic();
    return 0;
}
