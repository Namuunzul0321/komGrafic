#include <GLUT/glut.h>
#include <cmath>

// Global state
int segments = 3;         // өнцгийн тоо (эхэндээ гурвалжин)
float centerX = 0.0f;     // төвийн X
float centerY = 0.0f;     // төвийн Y
float radius = 0.5f;      // радиус

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.0, 0.5, 1.0);

    glPushMatrix();
    glTranslatef(centerX, centerY, 0.0f);

    glBegin(GL_POLYGON);
    for (int i = 0; i < segments; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(segments);
        float x = radius * cosf(theta);
        float y = radius * sinf(theta);
        glVertex2f(x, y);
    }
    glEnd();

    glPopMatrix();
    glFlush();
}

// Keyboard arrow keys
void specialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_UP:    // ↑ → өнцгийн тоог нэмнэ
            if (segments < 100) segments++;
            break;
        case GLUT_KEY_DOWN:  // ↓ → өнцгийн тоог хасна
            if (segments > 3) segments--; // хамгийн багадаа гурвалжин
            break;
        case GLUT_KEY_LEFT:  // ← → төвийг зүүн тийш зөөх
            centerX -= 0.1f;
            break;
        case GLUT_KEY_RIGHT: // → → төвийг баруун тийш зөөх
            centerX += 0.1f;
            break;
    }
    glutPostRedisplay(); // дахин зурах
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutCreateWindow("Polygon with Arrow Keys");
    glutDisplayFunc(display);
    glutSpecialFunc(specialKeys);
    glutMainLoop();
    return 0;
}
