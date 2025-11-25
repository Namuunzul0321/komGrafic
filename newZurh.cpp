#include <GLUT/glut.h>
#include <cmath>
#include <string>
#include <cstdlib>
#include <vector>

// --- Тоглоомын хувьсагчууд ---
float heartX = -0.7f, heartY = 0.5f;
bool movingRight = true;

float bulletX = 0.0f, bulletY = -0.8f;
bool bulletFired = false;

int score = 0;
bool hitEffect = false;
float hitTimer = 0.0f;
bool showWin = false;
float winTimer = 0.0f;

// --- Одны бүтэц ---
struct Star {
    float x, y, dx, dy, life;
};
std::vector<Star> stars;

// --- Текст бичих функц ---
void drawText(float x, float y, std::string text) {
    glRasterPos2f(x, y);
    for (char c : text)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

// --- Зүрх ---
void drawHeart(float x, float y, float size, bool highlight) {
    if (highlight) glColor3f(1.0, 0.6, 0.9);
    else glColor3f(1.0, 0.2, 0.6);
    glBegin(GL_POLYGON);
    for (float t = 0; t < 2 * M_PI; t += 0.01f) {
        float a = size * 16 * pow(sin(t), 3);
        float b = size * (13 * cos(t) - 5 * cos(2*t)
                         - 2 * cos(3*t) - cos(4*t));
        glVertex2f(x + a / 70.0f, y + b / 70.0f);
    }
    glEnd();
}

// ---  Бөмбөг ---
void drawBullet(float x, float y) {
    glColor3f(1, 1, 1);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i += 30) {
        float rad = i * M_PI / 180;
        glVertex2f(x + 0.02f * cos(rad), y + 0.02f * sin(rad));
    }
    glEnd();
}

// --- Од тэслэх ---
void drawStars() {
    glColor3f(1.0, 0.9, 0.3);
    for (auto &s : stars) {
        glBegin(GL_POLYGON);
        for (int i = 0; i < 360; i += 72) {
            float rad = i * M_PI / 180;
            glVertex2f(s.x + 0.02f * cos(rad), s.y + 0.02f * sin(rad));
        }
        glEnd();
    }
}

void createStars(float x, float y) {
    stars.clear();
    for (int i = 0; i < 10; i++) {
        Star s;
        s.x = x;
        s.y = y;
        s.dx = (rand() % 200 - 100) / 1000.0f;
        s.dy = (rand() % 200 - 100) / 1000.0f;
        s.life = 1.0f;
        stars.push_back(s);
    }
}

// --- Дэлгэц зурна ---
void display() {
    // background
    glClearColor(1.0, 0.8, 0.9, 1.0); // baby pink
    glClear(GL_COLOR_BUFFER_BIT);

    // Оноо
    glColor3f(0, 0, 0);
    drawText(-0.95f, 0.9f, "Score: " + std::to_string(score));

    // Зүрх
    drawHeart(heartX, heartY, 1.0f, hitEffect);

    // Бөмбөг
    drawBullet(bulletX, bulletY);

    // Од
    drawStars();

    // Ялалт
    if (showWin) {
        glColor3f(0.7, 0, 0.3);
        drawText(-0.2f, 0.0f, "🌟 YOU WIN! 🌟");
    }

    glutSwapBuffers();
}

// --- Update ---
void update(int value) {
    // --- Ялалт илрэх үед ---
    if (showWin) {
        winTimer -= 0.05f;
        if (winTimer <= 0.0f) {
            // 2 секунд өнгөрсний дараа дахин эхлэх
            score = 0;
            showWin = false;
        }
        glutPostRedisplay();
        glutTimerFunc(50, update, 0);
        return;
    }


    // Зүрхний хөдөлгөөн
    if (movingRight) heartX += 0.025f;
    else heartX -= 0.025f;
    if (heartX > 0.8f) movingRight = false;
    if (heartX < -0.8f) movingRight = true;

    // Бөмбөг
    if (bulletFired) {
        bulletY += 0.05f;
        if (bulletY > 1.0f) {
            bulletFired = false;
            bulletY = -0.8f;
        }

        float dx = bulletX - heartX;
        float dy = bulletY - heartY;
        float dist = sqrt(dx * dx + dy * dy);
        if (dist < 0.15f) {
            score++;
            bulletFired = false;
            bulletY = -0.8f;
            hitEffect = true;
            hitTimer = 0.3f;
            createStars(heartX, heartY);
            if (score >= 5) {
                showWin = true;
                winTimer = 1.5f;
            }
        }
    }

    // Онох үед гэрэлтэх
    if (hitEffect) {
        hitTimer -= 0.05f;
        if (hitTimer <= 0.0f) hitEffect = false;
    }

    // Одны амьдрал багасгах
    for (auto it = stars.begin(); it != stars.end();) {
        it->x += it->dx;
        it->y += it->dy;
        it->life -= 0.05f;
        if (it->life <= 0)
            it = stars.erase(it);
        else
            ++it;
    }

    glutPostRedisplay();
    glutTimerFunc(50, update, 0);
}

// --- Keyboard ---
void keyboard(unsigned char key, int, int) {
    if (key == 32 && !bulletFired) { // SPACE
        bulletFired = true;
        bulletX = 0.0f;
        bulletY = -0.8f;
    }
    if (key == 27) exit(0); // ESC
}

// --- Main ---
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("💖 Shooting Heart Game 💖");
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(50, update, 0);
    glutMainLoop();
    return 0;
}
