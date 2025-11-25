#include <GLUT/glut.h>
#include <cmath>
#include <string>
#include <cstdlib>

float targetX = -0.8f, targetY = 0.3f; // Байны байрлал
bool movingRight = true;               // Хөдөлгөөн чиглэл

float bulletY = -0.8f;
bool bulletFired = false;

int score = 0;
bool explosion = false;
float explosionTimer = 0.0f;
bool gameOver = false;

void drawText(float x, float y, std::string text) {
    glRasterPos2f(x, y);
    for (char c : text) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

// 💥 Тэсрэлт эффект
void drawExplosion(float x, float y) {
    glColor3f(1.0, 0.5, 0.0);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i += 20) {
        float rad = i * M_PI / 180;
        float r = 0.1f + 0.05f * sin(glutGet(GLUT_ELAPSED_TIME) * 0.01f + i);
        glVertex2f(x + r * cos(rad), y + r * sin(rad));
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    if (gameOver) {
        glColor3f(1, 0, 0);
        drawText(-0.2f, 0.0f, "🎉 YOU WIN! 🎉");
        drawText(-0.25f, -0.1f, "Press ESC to Exit");
        glutSwapBuffers();
        return;
    }

    // 🎯 Бай — хөдөлгөөнтэй
    glColor3f(0.0f, 0.5f + 0.1f * (score % 5), 1.0f);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i += 20) {
        float rad = i * M_PI / 180;
        glVertex2f(targetX + 0.08f * cos(rad), targetY + 0.08f * sin(rad));
    }
    glEnd();

    // 💣 Буудалт
    if (bulletFired) {
        glColor3f(1.0f, 1.0f, 0.0f);
        glBegin(GL_POLYGON);
        for (int i = 0; i < 360; i += 30) {
            float rad = i * M_PI / 180;
            glVertex2f(0.0f + 0.02f * cos(rad), bulletY + 0.02f * sin(rad));
        }
        glEnd();
    }

    // 💥 Тэсрэлт үзүүлэх үед
    if (explosion) {
        drawExplosion(targetX, targetY);
    }

    // 🧮 Оноо бичих
    glColor3f(1, 1, 1);
    drawText(-0.95f, 0.9f, "Score: " + std::to_string(score));

    glutSwapBuffers();
}

void update(int value) {
    // 🎯 Бай хоёр тийш хөдөлнө
    if (movingRight)
        targetX += 0.02f;
    else
        targetX -= 0.02f;

    if (targetX > 0.8f) movingRight = false;
    if (targetX < -0.8f) movingRight = true;

    // 💣 Сум дээш хөдлөх
    if (bulletFired) {
        bulletY += 0.07f;
        if (bulletY > 1.0f) {
            bulletFired = false;
            bulletY = -0.8f;
        }

        // 💥 Мөргөлдөх шалгалт
        float dx = 0.0f - targetX;
        float dy = bulletY - targetY;
        float dist = sqrt(dx * dx + dy * dy);
        if (dist < 0.1f) {
            score++;
            bulletFired = false;
            bulletY = -0.8f;
            explosion = true;
            explosionTimer = 0.3f; // 0.3 сек гэрэлтэх
        }
    }

    // ✨ Тэсрэлт богино хугацаанд л харагдана
    if (explosion) {
        explosionTimer -= 0.05f;
        if (explosionTimer <= 0.0f) explosion = false;
    }

    // 🏁 Тоглоом дуусах нөхцөл
    if (score >= 5) {
        gameOver = true;
    }

    glutPostRedisplay();
    glutTimerFunc(50, update, 0);
}

void keyboard(unsigned char key, int x, int y) {
    if (key == 32 && !bulletFired && !gameOver) { // Spacebar
        bulletFired = true;
    }
    if (key == 27) { // ESC → гарах
        exit(0);
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Moving Target Shooting Game");

    glClearColor(0.0, 0.0, 0.0, 1.0);

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(50, update, 0);

    glutMainLoop();
    return 0;
}
