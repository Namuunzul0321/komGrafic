#include <GLUT/glut.h>
#include <cmath>

int angleStep = 180;     // ehendee untsuggui 180 gradus
float centerX = 0.0f;
float centerY = 0.0f;
float radius = 0.5f;

bool shrinking = true;   // untsuguu dugui boltol olon bolgoj bga eseh

void display() {
    glClear(GL_COLOR_BUFFER_BIT); //delgetsiin ungu arilgaj shineer zurah beltgel

    // Davhar toirog
    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_LINE_LOOP);//hoorondoo holbogdson shugamiin huree zurna
    for (int i = 0; i < 100; i++) {
        float theta = 2.0f * M_PI * float(i) / 100.0f;
        float x = radius * cosf(theta) + centerX; //toirgiin tseguudiin coordinat olno
        float y = radius * sinf(theta) + centerY;
        glVertex2f(x, y);
    }
    glEnd(); //0 => 2f hurtel 100 tseg tootsoolj tugs buurunhii zurna

    // olon untsugt
    glColor3f(0.0, 0.5, 1.0);
    glBegin(GL_POLYGON); //ugsun buh tsegiig holboj bituu durs uusgene
    for (int theta = 0; theta < 360; theta += angleStep) { //angleStep-heden gradus tutamd neg tseg tavihiig zaana
        float rad = theta * M_PI / 180.0f;
        float x = radius * cosf(rad) + centerX;
        float y = radius * sinf(rad) + centerY;
        glVertex2f(x, y); //tseguudee ugj olon untsugt gargah
    }
    glEnd();
    //angleStep = 90 bol theta = 0°, 90°, 180°, 270°. => 4 tseg => durvuljin
    //angleStep = 60 bol theta = 0°, 60°, 120°, 180°, 240°, 300°. => 6 цэг => zurgaan untsugt

    glFlush(); //delgetsruu durs ilgeeh
}

void update(int value) {
    if (shrinking) {
        // Dugui boltol untsugiin alham bagasna(untsug ihesne)
        if (angleStep > 5) {
            angleStep -= 5;
        } else {
            shrinking = false; // hamgiin jijig alhamd hursen bol butsaana
        }
    } else { //false uyd untsug bagasaj butsaad olon untsugt bolno
        // butsaad tom alham ruu
        if (angleStep < 180) {
            angleStep += 5;
        } else {
            shrinking = true; // hamgiin tom alhamd hursen bol dahin butsna
        }
    }

    glutPostRedisplay();                     // dahin zurna
    glutTimerFunc(200, update, 0);           // 0.2 sek tutamd update function duudagdana
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutCreateWindow("Auto Morphing Polygon");
    glutDisplayFunc(display);

    // Ehleed 0.2 sek daraa ehelne
    glutTimerFunc(200, update, 0);

    glutMainLoop(); //program tasraltgui event loop-d orj ajillana
    return 0;
}
