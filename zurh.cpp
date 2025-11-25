#include <GLUT/glut.h>
#include <cmath>
#include <string>
#include <cstdlib>

float heartX = -0.7f, heartY = 0.5f;   // Зүрхний байрлал
bool movingRight = true;

float bulletX = 0.0f, bulletY = -0.8f;  // Бөмбөгний байрлал
bool bulletFired = false;

int score = 0;
bool hitEffect = false;
float hitTimer = 0.0f;

// --- Текст бичих функц ---
void drawText(float x, float y, std::string text) {
    glRasterPos2f(x, y);
    for (char c : text) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

// --- Зүрх зурах функц ---
void drawHeart(float x, float y, float size, bool highlight) {
    if (highlight) glColor3f(1.0, 0.6, 0.9);
    else glColor3f(1.0, 0.2, 0.6);

    glBegin(GL_POLYGON);
    for (float t = 0; t < 2 * M_PI; t += 0.01f) {
        float a = size * 16 * pow(sin(t), 3);
        float b = size * (13 * cos(t) - 5 * cos(2*t) - 2 * cos(3*t) - cos(4*t));
        glVertex2f(x + a / 70.0f, y + b / 70.0f); 
    }
    glEnd();
}

// --- Бөмбөг ---
void drawBullet(float x, float y) {
    glColor3f(1, 1, 1);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i += 30) {
        float rad = i * M_PI / 180;
        glVertex2f(x + 0.02f * cos(rad), y + 0.02f * sin(rad));
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Оноо
    glColor3f(1, 1, 1);
    drawText(-0.95f, 0.9f, "Score: " + std::to_string(score));

    // Зүрх (хөдөлгөөнтэй)
    drawHeart(heartX, heartY, 1.0f, hitEffect);

    // Бөмбөг — үргэлж доор голд
    drawBullet(bulletX, bulletY);

    glutSwapBuffers();
}

void update(int value) {
    // Зүрхний хөдөлгөөн
    if (movingRight) heartX += 0.015f;
    else heartX -= 0.015f;

    if (heartX > 0.8f) movingRight = false;
    if (heartX < -0.8f) movingRight = true;

    // Бөмбөг дээш хөдлөх
    if (bulletFired) {
        bulletY += 0.05f;
        if (bulletY > 1.0f) {
            bulletFired = false;
            bulletY = -0.8f;
        }

        // Онох шалгалт
        float dx = bulletX - heartX;
        float dy = bulletY - heartY;
        float dist = sqrt(dx * dx + dy * dy);

        if (dist < 0.15f) {
            score++;
            bulletFired = false;
            bulletY = -0.8f;
            hitEffect = true;
            hitTimer = 0.3f;
        }
    }

    // Онох үед гэрэлтэх
    if (hitEffect) {
        hitTimer -= 0.05f;
        if (hitTimer <= 0.0f) hitEffect = false;
    }

    glutPostRedisplay();
    glutTimerFunc(50, update, 0);
}

// --- Space → буудах ---
void keyboard(unsigned char key, int x, int y) {
    if (key == 32 && !bulletFired) { // SPACE
        bulletFired = true;
        bulletX = 0.0f;
        bulletY = -0.8f;
    }
    if (key == 27) exit(0); // ESC → гарах
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("💖 Shooting Heart Game 💖");

    glClearColor(0.0, 0.0, 0.0, 1.0);

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(50, update, 0);

    glutMainLoop();
    return 0;
}
