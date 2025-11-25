#include <GLUT/glut.h>
#include <cmath>

int angleStep = 90;       // untsug ehendee 90 gradus
float centerX = 0.0f;     // x cordinat
float centerY = 0.0f;     // y cordinat
float radius = 0.5f;      // radius

void display() {
    glClear(GL_COLOR_BUFFER_BIT); //shine zurag zurah beltgel

    // davhar toirog
    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_LINE_LOOP); //hoorondoo holbogdson shugamiin huree zurna
    for (int i = 0; i < 100; i++) {
        float theta = 2.0f * M_PI * float(i) / 100.0f;
        float x = radius * cosf(theta) + centerX;
        float y = radius * sinf(theta) + centerY;
        glVertex2f(x, y);
    }
    glEnd();

    // olon untsugt
    glColor3f(0.0, 0.5, 1.0);
    glBegin(GL_POLYGON);
    for (int theta = 0; theta < 360; theta += angleStep) { //angleStep-heden gradus tutamd neg tseg tavihiig zaana
        float rad = theta * M_PI / 180.0f;
        float x = radius * cosf(rad) + centerX;
        float y = radius * sinf(rad) + centerY;
        glVertex2f(x, y); //tseguudee ugj olon untsugt gargah
    }
    glEnd();

    glFlush(); //delgetsruu durs ilgeeh
}

// Keyboard arrow keys
void specialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_UP:    // untsgiin alham bagasna (too ihsene) 90->60->45
            if (angleStep > 10) angleStep -= 5; 
            break;
        case GLUT_KEY_DOWN:  // untsgiin alham ihesne (too bagasna) 60->90->120
            if (angleStep < 180) angleStep += 5;
            break;
        case GLUT_KEY_LEFT:  // tuv zuun tiish
            centerX -= 0.1f;
            break;
        case GLUT_KEY_RIGHT: // tuv baruun tiish
            centerX += 0.1f;
            break;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutCreateWindow("Polygon by Angle Step");
    glutDisplayFunc(display);
    glutSpecialFunc(specialKeys);
    glutMainLoop();
    return 0;
}
