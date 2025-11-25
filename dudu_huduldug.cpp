#include <GLUT/glut.h>
#include <OpenGL/glu.h>

float carPosX = 0.0f;
float wheelRotation = 0.0f;

GLUquadric *quad;

void DrawWheel()
{
    glPushMatrix();
    glRotatef(90, 0, 1, 0);
    glRotatef(wheelRotation, 0, 0, 1);
    gluCylinder(quad, 0.28f, 0.28f, 0.25f, 24, 8);
    gluDisk(quad, 0.0, 0.28f, 24, 8);
    glTranslatef(0, 0, 0.25f);
    gluDisk(quad, 0.0, 0.28f, 24, 8);
    glPopMatrix();
}

void DrawCar()
{
    glPushMatrix();
    glTranslatef(carPosX, -0.3f, -6.0f);

    glColor3f(0.9f, 0.1f, 0.1f);
    glPushMatrix();
    glScalef(2.0f, 0.5f, 1.0f);
    glutSolidCube(1.0);
    glPopMatrix();

    glPushMatrix();
    glColor3f(0.85f, 0.2f, 0.2f);
    glTranslatef(0.3f, 0.35f, 0.0f);
    glScalef(1.2f, 0.6f, 0.8f);
    glutSolidCube(0.8);
    glPopMatrix();

    glColor3f(1.0f, 1.0f, 0.6f);
    glPushMatrix();
    glTranslatef(1.05f, -0.1f, 0.35f);
    glutSolidSphere(0.1f, 12, 12);
    glTranslatef(0.0f, 0.0f, -0.7f);
    glutSolidSphere(0.1f, 12, 12);
    glPopMatrix();

    glColor3f(0.2f, 0.2f, 0.2f);
    glPushMatrix();
    glTranslatef(-1.1f, -0.1f, -0.25f);
    glRotatef(90, 0, 1, 0);
    gluCylinder(quad, 0.05f, 0.05f, 0.3f, 12, 6);
    glPopMatrix();

    glColor3f(0.1f, 0.1f, 0.1f);
    float wheelX[4] = {1.0f, -1.0f, 1.0f, -1.0f};
    float wheelZ[4] = {0.6f, 0.6f, -0.6f, -0.6f};

    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(wheelX[i], -0.45f, wheelZ[i]);
        DrawWheel();
        glPopMatrix();
    }

    glPopMatrix();
}

void RenderScene()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(0, 1.5, 5,
              0, 0, -6,
              0, 1, 0);

    DrawCar();

    glutSwapBuffers();
}

void SpecialKeys(int key, int x, int y)
{
    switch (key)
    {
        case GLUT_KEY_RIGHT:   // ➡ баруун
            carPosX += 0.1f;
            wheelRotation -= 10.0f;
            break;

        case GLUT_KEY_LEFT:    // ⬅ зүүн
            carPosX -= 0.1f;
            wheelRotation += 10.0f;
            break;
    }

    glutPostRedisplay();
}

void ChangeSize(int w, int h)
{
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w / h, 1.0, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void SetupRC()
{
    glEnable(GL_DEPTH_TEST);
    quad = gluNewQuadric();
    glClearColor(0.4f, 0.7f, 1.0f, 1.0f);
}

int main(int argc, char* argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900, 600);
    glutCreateWindow("Dudu Car Left-Right Control");

    SetupRC();

    glutDisplayFunc(RenderScene);
    glutReshapeFunc(ChangeSize);
    glutSpecialFunc(SpecialKeys);

    glutMainLoop();
    return 0;
}
